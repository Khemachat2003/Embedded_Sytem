/*
 * Lab: อ่านค่าแสงจาก RS485 Modbus Ambient Light Sensor (DFRobot SEN0644)
 * บอร์ด: ESP32 + โมดูลแปลง RS485 -> UART (TTL)
 *
 * การต่อสาย (เซ็นเซอร์ 4 สาย):
 *   สายแดง    VCC  -> 5V (VIN ของ ESP32)  ** เซ็นเซอร์ต้องการ 5-32V **
 *   สายน้ำเงิน GND  -> GND (ต้องร่วม GND กับ ESP32)
 *   สายเหลือง  485A -> A ของโมดูล RS485
 *   สายเขียว   485B -> B ของโมดูล RS485
 *
 * ฝั่งโมดูล RS485 -> ESP32 (ระวังแรงดัน):
 *   TX ของ ESP32 (GPIO17/TX2)  -> DI ของโมดูล (Driver Input)
 *   RO ของโมดูล (Receiver Output) -> RX ของ ESP32 (GPIO16/RX2)
 *   **ระวัง** หาก RO ออก 5V (MAX485) ต้องมี level shifter ก่อนเข้า GPIO ของ ESP32
 *   VCC/GND ของโมดูล  -> ตามสเปกโมดูล (MAX485 IC = 4.75-5.25V, MAX3485 IC = 3.0-3.6V ต่อ datasheet ของ Analog Devices)
 *   **แยกแยะ:** สเปก IC แตกต่างจากสเปกโมดูลสำเร็จรูป — โมดูลบางตัวมี onboard regulator อาจรับไฟได้กว้างกว่า IC ดิบ
 *   ตรวจ datasheet ของโมดูลที่ใช้จริงก่อนจ่ายไฟ
 *   DE/RE              -> GPIO อื่น ๆ หากโมดูลต้องคุมทิศทางเอง (เช่น MAX485/MAX3485 ดิบ)
 *
 * สมมติฐานของโค้ดนี้ (สำคัญ — อ่านก่อนใช้โมดูลอื่น):
 *   1) โมดูลแปลงเป็นแบบคุมทิศทางอัตโนมัติ (auto-direction)
 *      เช่น Gravity: Active Isolated RS485 to UART
 *      - โมดูล MAX485/MAX3485 ดิบ มีขา DE/RE ที่โค้ดนี้ยังไม่ได้คุม
 *        (ต้องเพิ่มโค้ด: DE/RE = HIGH ก่อนส่ง, รอส่งจบ, ค่อย LOW เพื่อรับ)
 *   2) MAX485 เป็นไอซี 5V — จ่าย 4.75–5.25V ให้ VCC ของโมดูล ไม่ใช่ 3.3V
 *      MAX3485 รองรับ 3.0–3.6V ต่อ datasheet ของ Analog Devices — เหมาะกับ ESP32 มากกว่า
 *      **แยกแยะ:** สเปก IC (datasheet) แตกต่างจากสเปกโมดูลสำเร็จรูป — โมดูลบางตัวมี onboard regulator อาจรับไฟได้กว้างกว่า IC ดิบ
 *   3) RO (Receive Output) ของ MAX485 ออกสัญญาณ 5V — **ห้ามต่อเข้า ESP32 GPIO โดยตรง**
 *      ต้องมี level shifter หรือ voltage divider ลดแรงดันก่อนเข้าขา RX ของ ESP32
 *   4) RS485 เป็น half-duplex: ส่งและรับสลับกันทีละทิศ
 *   5) เซ็นเซอร์ต้องการไฟ 5-32V จากขา VIN (5V จาก USB) เท่านั้น
 *      — อย่าจ่ายจากขา 3.3V ของ ESP32
 *
 * โปรโตคอล: Modbus-RTU, address 0x01, baud 9600, 8N1
 *   อ่านค่า lux: รีจิสเตอร์ 0x0002 (16 bit บน) + 0x0003 (16 bit ล่าง)
 *   ค่าจริง = (ค่า 32 bit ที่ได้) / 1000
 */

#define RS485_RX_PIN 16
#define RS485_TX_PIN 17

/* เฟรมคำสั่งอ่านค่า 2 รีจิสเตอร์เริ่มที่ 0x0002:
 * [addr][func 0x03][reg_h][reg_l][len_h][len_l][crc_l][crc_h]
 *  = 01 03 00 02 00 02 65 CB                                   */
static const uint8_t READ_LUX_FRAME[8] = {
  0x01, 0x03, 0x00, 0x02, 0x00, 0x02, 0x65, 0xCB
};

static uint8_t response[9];

uint16_t crc16_modbus(const uint8_t *buf, int len) {
  uint16_t crc = 0xFFFF;
  for (int pos = 0; pos < len; pos++) {
    crc ^= (uint16_t)buf[pos];
    for (int i = 0; i < 8; i++) {
      if (crc & 0x0001) {
        crc = (crc >> 1) ^ 0xA001;
      } else {
        crc >>= 1;
      }
    }
  }
  return crc;   /* โปรโตคอลส่ง low byte ก่อน high byte */
}

/* อ่านค่า lux; คืน true ถ้าสำเร็จ */
bool read_lux(float *lux_out) {
  Serial2.write(READ_LUX_FRAME, sizeof(READ_LUX_FRAME));

  /* รอรับ 9 ไบต์ พร้อม timeout 500 ms */
  int received = 0;
  uint32_t start = millis();
  while (received < 9 && (millis() - start) < 500) {
    if (Serial2.available()) {
      response[received++] = (uint8_t)Serial2.read();
    }
  }
  if (received < 9) return false;            /* ข้อมูลไม่ครบ */

  /* ตรวจสอบเฟรม */
  if (response[0] != 0x01) return false;     /* address ไม่ตรง */
  if (response[1] != 0x03) return false;     /* function ไม่ตรง */
  if (response[2] != 0x04) return false;     /* จำนวนไบต์ข้อมูล */

  /* ตรวจ CRC: คำนวณ 7 ไบต์แรก แล้วเทียบกับ 2 ไบต์ท้าย (low ก่อน high) */
  uint16_t crc_calc = crc16_modbus(response, 7);
  uint16_t crc_recv = (uint16_t)response[7] | ((uint16_t)response[8] << 8);
  if (crc_calc != crc_recv) return false;   /* CRC ไม่ผ่าน */

  /* รวม 4 ไบต์ข้อมูล -> ค่า raw 32 bit -> หาร 1000 ได้ lux */
  uint32_t raw = ((uint32_t)response[3] << 24)
               | ((uint32_t)response[4] << 16)
               | ((uint32_t)response[5] <<  8)
               |  (uint32_t)response[6];
  *lux_out = (float)raw / 1000.0f;
  return true;
}

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RS485_RX_PIN, RS485_TX_PIN);
  Serial.println("\nRS485 Ambient Light Sensor (SEN0644) + ESP32");
  Serial.println("------------------------------------------------");
}

void loop() {
  float lux;
  if (read_lux(&lux)) {
    Serial.printf("Lux = %.3f\n", lux);
  } else {
    Serial.println("Read failed: check wiring (A/B, GND, 5V power)");
  }
  delay(1000);
}
