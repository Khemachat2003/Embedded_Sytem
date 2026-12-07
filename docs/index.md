# Embedded_Class

หลักสูตร Embedded Systems **ตั้งแต่ศูนย์ถึงระดับมืออาชีพ** อิงโครงหมวดจาก
[Embedded Engineering Roadmap](https://m3y54m.github.io/Embedded-Engineering-Roadmap/#/)
โครงหลักสูตรฉบับเต็ม: [Master Curriculum](curriculum/MASTER_CURRICULUM.md)

!!! abstract "หลักการของหลักสูตร"
    1. **เรียนได้โดยไม่มีบอร์ด** — lab หลักทำบน [Wokwi](https://wokwi.com) + PC/OnlineGDB
       ห้องแล็บฮาร์ดแวร์แยกไว้สำหรับผู้มีอุปกรณ์
    2. **WHY ก่อน HOW** — ทุกบทอธิบายกลไกภายใน (register, วงจร, timing) ไม่ใช่แค่เรียก API
    3. **อย่าก็อปโค้ดแล้วรัน** — พิมพ์เอง ทำนายก่อนรัน แก้โจทย์เอง
    4. **ตรวจวัดความเข้าใจจริง** — quiz (เกณฑ์ผ่าน 80%) + lab + อธิบาย WHY ต่อครู
    5. **แยกชั้นเสมอ** — simulation vs hardware จริง, physical layer vs protocol

## เส้นทาง 0→100 (5 Phases)

```mermaid
graph LR
    P1["Phase 1<br/>C Foundation<br/>35%"] --> P2["Phase 2<br/>Electronics+MCU<br/>20%"]
    P2 --> P3["Phase 3<br/>Peripherals+Protocols<br/>20%"]
    P3 --> P4["Phase 4<br/>Firmware Engineering<br/>15%"]
    P4 --> P5["Phase 5<br/>Real Projects<br/>10%"]
    P2 -.->|"สายคู่ขนาน"| EL["Embedded Linux<br/>branch"]
    EL -.-> P5
```

## เริ่มที่นี่

:material-play-circle: **[หน้าเริ่มต้น — เตรียมตัว 5 นาที](start-here.md)**

บทพร้อมเรียน: [บท 1 · C: โปรแกรมทำงานยังไง](courses/embedded/01-c-intro-and-data.md) →
[บท 2 · โปรแกรมแรกบน Wokwi](courses/embedded/02-first-program-wokwi.md) →
[บท 3 · ปุ่มกด & non-blocking](courses/embedded/03-buttons-nonblocking.md) →
[บท 4 · Bitwise, Pointer & volatile](courses/embedded/04-c-memory-bitwise-volatile.md)
⚠️ บทที่ 4 ต้องผ่าน operators/loops/functions/arrays/strings (บท C เสริมที่กำลังสร้าง) ก่อนจึงเริ่มได้เต็มรูปแบบ

ติดตามสถานะหลักสูตรทั้งหมด: [แผนการเรียน 0→100](roadmap.md)

## ฮาร์ดแวร์

หลักสูตรไม่บังคับซื้ออะไร — แต่ถ้ามีบอร์ด ดูการแม็ป
Arduino UNO (L1) → ESP32 (L2) → S32K144 (L3) → STM32/nRF52840 (L4) →
Pi/Radxa (Linux branch) ที่หน้า [ฮาร์ดแวร์](hardware.md)
