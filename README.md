# Embedded_Class

แพลตฟอร์มเรียน Embedded Systems ตั้งแต่ศูนย์ถึงระดับมืออาชีพ อิงโครงหมวด
[Embedded Engineering Roadmap](https://m3y54m.github.io/Embedded-Engineering-Roadmap/#/) ของ m3y54m

- **ภาษา:** ไทย + ศัพท์เทคนิคอังกฤษตามต้นฉบับ
- **ไม่ต้องมีบอร์ด:** lab หลักทำบน [Wokwi](https://wokwi.com) และ PC/OnlineGDB
  ห้องแล็บฮาร์ดแวร์แยกไว้สำหรับผู้มีอุปกรณ์จริง
- **หลักสอน:** WHY ก่อน HOW · พิมพ์เอง ทำนายก่อนรัน · มี Debugging Challenge ทุกบท
- **วัดผล:** quiz (เกณฑ์ผ่าน 80%, มีเฉลย+คำอธิบาย) + practical lab + อธิบาย WHY ต่อครู

## โครงหลักสูตร (5 Phases)

| Phase | หัวข้อ | น้ำหนัก |
|---|---|---|
| 1 | C Programming Foundation | 35% |
| 2 | Electronics & MCU Architecture | 20% |
| 3 | Peripherals & Communication (UART/I2C/SPI/RS485/Modbus/CAN) | 20% |
| 4 | Advanced Firmware Engineering (bare-metal, FreeRTOS, testing, MISRA) | 15% |
| 5 | Real Projects & Integration (IoT, industrial, capstone) | 10% |

Embedded Linux = สายเฉพาะทางคู่ขนาน (ไม่ใช่ระดับถัดไปของ MCU)
รายละเอียดครบทุกบท: `docs/curriculum/MASTER_CURRICULUM.md`

## โครงสร้างโปรเจกต์

```
mkdocs.yml                     # config เว็บ + navigation
docs/
  index.md / start-here.md / roadmap.md / hardware.md
  curriculum/MASTER_CURRICULUM.md   # single source of truth ของหลักสูตร
  courses/embedded/01..04_*.md      # บทเรียน (template A-O)
  courses/embedded/hardware-labs/   # lab ที่ต้องมีของจริง
  assets/quiz.js + quiz.css         # quiz engine v2 (คะแนน/เกณฑ์ผ่าน/localStorage)
02_C_Programming/*.c           # โค้ดต้นฉบับ C (บทเรียนอ้างด้วย snippet)
03_MCU_Basics_Arduino/*.ino    # โค้ด Arduino/ESP32
05_Protocols_.../lab_*         # โค้ด lab ฮาร์ดแวร์
```

บทเรียนดึงโค้ดจากไฟล์ต้นฉบับด้วย snippet (`--8<--`) — แก้โค้ดที่เดียว เว็บอัปเดตเอง

## คำสั่งเว็บ

```powershell
& ".venv\Scripts\python.exe" -m mkdocs serve   # preview ที่ localhost:8000
& ".venv\Scripts\python.exe" -m mkdocs build   # ได้ site/ สำหรับ GitHub Pages
```

## อุปกรณ์ของผู้เรียน (hardware path)

UNO/Nano (L1) → ESP32/ESP32-S3 (L2) → S32K144EVB (L3) → STM32 Nucleo + nRF52840 (L4)
→ Pi 4 / Pi Zero 2 W / Radxa (Linux branch) — พร้อม J-Link EDU Mini, ST-Link,
logic analyzer, oscilloscope, bench PSU ดูการใช้แต่ละอย่างที่หน้าฮาร์ดแวร์ของเว็บ

## กติกาการเรียน

1. พิมพ์โค้ดเอง ห้ามก็อป — แล้ว **ทำนาย** ผลก่อนรันทุกครั้ง
2. ผ่านบท = quiz ≥ 80% + lab ทำงาน + อธิบาย WHY ได้ (ส่งครูใน chat ตรวจ)
3. ติดตรงไหน ลองแก้อีก 2-3 ครั้งก่อนถาม — นั่นคือบทเรียนที่ดีที่สุด
4. หัดอ่าน datasheet เป็นภาษาอังกฤษ
