/*
 * Lesson 02: GPIO Blink — ESP32 (Arduino framework)
 *
 * หมายเหตุสำคัญ: LED บนบอร์ด ESP32 devkit หลายรุ่นอยู่ที่ GPIO2
 * แต่ "ไม่ใช่ทุกรุ่น" — ตรวจสเปกของบอร์ดคุณก่อน
 * (เช่น ESP32-S3 devkit ส่วนใหญ่ไม่มี LED บนบอร์ด ต้องต่อ LED ภายนอก)
 *
 * ถ้าบอร์ดไม่มี LED ในตัว: ต่อ LED + ตัวต้านทาน 330R ระหว่างขาที่เลือกกับ GND
 * ระวัง: ESP32 เป็น logic 3.3V — GPIO จ่ายกระแส LED (ไม่กี่ mA) ได้สบาย
 */

#define LED_PIN 2   /* เช็คสเปกบอร์ดของคุณ: หลายรุ่นใช้ GPIO2 แต่ไม่ใช่ทุกรุ่น */

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
  Serial.println("Lesson 01: GPIO blink on ESP32");
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  Serial.printf("LED ON  (millis=%lu)\n", millis());
  delay(500);
  digitalWrite(LED_PIN, LOW);
  Serial.printf("LED OFF (millis=%lu)\n", millis());
  delay(500);
}

/* หมายเหตุ: millis() คือเวลาตั้งแต่บูต (ms) — เดี๋ยวบทต่อไปเราจะเปลี่ยน
 * จาก delay() ไปเป็นการใช้ millis() เช็กเวลา (แบบ non-blocking)
 * ซึ่งเป็นพื้นฐานก่อนเข้าสู่ FreeRTOS บน ESP32 */
