/*
 * Lesson 01: GPIO Blink — Arduino UNO
 *
 * การต่อ: LED บนบอร์ด (ขา 13) ไม่ต้องต่ออะไรเพิ่ม
 * เป้าหมาย: เข้าใจว่า digitalWrite ทำอะไรกับ register ของ MCU จริง ๆ
 */

#define LED_PIN 13   /* บน UNO ขา 13 = PB5 ของ ATmega328P */

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_PIN, HIGH);   /* สั่งขาสูง -> LED ติด */
  delay(500);                     /* หน่วง 500 ms */
  digitalWrite(LED_PIN, LOW);     /* สั่งขาต่ำ -> LED ดับ */
  delay(500);
}

/* ---------------------------------------------------------
 * โบนัส: โค้ดเดิมแบบ "register-level" (ไม่ต้องอัปโหลด แค่ทำความเข้าใจ)
 *
 *   DDRB  |= (1 << 5);    // เทียบกับ pinMode(13, OUTPUT) - กำหนดขาเป็น output
 *   PORTB |= (1 << 5);    // เทียบกับ digitalWrite(13, HIGH)
 *   PORTB &= ~(1 << 5);   // เทียบกับ digitalWrite(13, LOW)
 *
 * จุดเชื่อมกับบทเรียน C เรื่อง bitwise: set/clear bit ที่เรียนไปแล้ว
 * นี่คือสิ่งเดียวกับที่ Arduino ทำให้เราโดยอัตโนมัติ
 * ---------------------------------------------------------
 */