# รายงานการตรวจสอบและยกระดับโครงการ (Project Audit Report)

วันที่: 2026-12-07 · โดย: Kilo (Senior Embedded Engineer / Curriculum Architect)

## 1 · ประเมินโครงการเดิม

จุดแข็งเดิม: โครง MkDocs Material ใช้งานได้, lab บน Wokwi แยกจาก hardware lab,
quiz มี feedback ทันที, บทเรียนดึงโค้ดจากไฟล์ต้นฉบับด้วย snippet (single source)

จุดอ่อนเดิม (จากการอ่านไฟล์จริงทุกไฟล์):

| # | ปัญหา | ตำแหน่งเดิม | ระดับ |
|---|---|---|---|
| 1 | volatile demo ตั้ง flag ใน loop ตัวเอง — สอนผิดเรื่อง asynchronous semantics, ไม่พูดถึง atomicity | `lesson_01_c_fundamentals.c` L111-119 | สูง (ความถูกต้อง) |
| 2 | บท C กระโดดสอน bitwise/pointer/volatile โดยไม่มีพื้นฐาน build process/variables/hex ก่อน | `01-c-fundamentals.md` | สูง (ลำดับการสอน) |
| 3 | สมมติ GPIO2 = onboard LED ทุกบอร์ด ESP32 (ESP32-S3 devkit ส่วนใหญ่ไม่มี LED) | `blink_esp32.ino` | กลาง |
| 4 | RS485 lab สมมติเงียบ ๆ ว่าโมดูลคุมทิศทางอัตโนมัติ; โค้ดไม่มี DE/RE handling; ไม่แยกชั้น UART vs RS485 vs Modbus; ไม่ระบุว่า MAX485 เป็นไอซี 5V | `rs485-light-sensor.md` + `.ino` | สูง (เสี่ยงต่อวงจรผิด) |
| 5 | Quiz ไม่มีคะแนน/เกณฑ์ผ่าน/retry/เก็บผล — วัดผลไม่ได้ | `quiz.js` | กลาง |
| 6 | นิยามหลักสูตรซ้ำ 3 ที่ (README/roadmap/nav) ไม่มี single source of truth; หน้า roadmap ชี้ path เก่า | `README.md`, `roadmap.md`, `mkdocs.yml` | กลาง (maintenance) |
| 7 | hardware.md ไม่ตรงอุปกรณ์จริงของผู้เรียน (ขาด Nano, S3, Nucleo, nRF52840, Pi Zero 2 W, J-Link, ST-Link, scope, PSU ฯลฯ) + typos ("ราคงถูก") | `hardware.md` | ต่ำ-กลาง |
| 8 | บทเรียนไม่มี template มาตรฐาน (ไม่มี objectives/prereqs/debugging challenge/assessment) | ทุกบท | กลาง |
| 9 | โฟลเดอร์เปล่า 01_, 04_, 06-09 เหลือจาก scaffolding เดิม ไม่มีเนื้อหา | root | ต่ำ |

## 2 · การออกแบบหลักสูตรใหม่

- สร้าง **`docs/curriculum/MASTER_CURRICULUM.md`** = single source of truth:
  5 Phases (C 35% / Electronics+MCU 20% / Peripherals 20% / Firmware 15% / Projects 10%),
  lesson IDs P1-L01…P5, prerequisite map (Mermaid), hardware levels L1-L5,
  Embedded Linux = branch คู่ขนาน, assessment framework, standard lesson template A-O
- ลำดับการสอนใหม่: build process + variables + hex + overflow **ก่อน** bitwise/pointer/volatile
  (บท 1 → 2-3 labs → บท 4) — แก้ปัญหา #2

## 3 · การแก้ความถูกต้องทางเทคนิค

| แก้ | รายละเอียด |
|---|---|
| volatile | ยกตัวอย่าง ISR เชิงแนวคิด (ระบุชัดว่า conceptual) + **volatile ≠ atomic** + ตัวอย่าง race `flag++` — แก้ปัญหา #1 |
| ESP32 LED | ระบุชัดว่า GPIO2 พบบ่อยแต่**ไม่ใช่ทุกรุ่น**, ESP32-S3 ส่วนใหญ่ไม่มี onboard LED — แก้ #3 |
| RS485 | เพิ่มส่วน "สมมติฐานของ Lab" 4 ข้อ (auto-direction / MAX485 5V / ไฟเลี้ยง / half-duplex) + ตารางแยกชั้น UART vs RS485 vs Modbus + แบบฝึกหัดเพิ่ม DE/RE + ลิงก์อ้างอิงทางการ (DFRobot wiki, modbus.org) — แก้ #4 |
| ATmega328P | เพิ่มความสัมพันธ์ D13 = PB5 กับ DDRB/PORTB/PINB (รวม toggle ผ่าน PINB) ในบท 2 |
| signed overflow | ระบุว่า signed overflow ใน C เป็น undefined behavior — โค้ดตัวอย่าง cast ชัดเจน |
| millis() | อธิบายสำนวน `millis() - last` ที่ทนต่อการวนกลับ (49.7 วัน) |

## 4 · บทเรียนตาม template มาตรฐาน

บทที่ 1-4 เขียนใหม่/ยกระดับให้ครบ **A-O**: Learning Objectives · Prerequisites ·
Concept · Why It Works · Visual · Deep Dive · Code Walkthrough (คอลัมน์ "ถ้าลบบรรทัดนี้จะเกิดอะไร") ·
Lab (แยก simulation vs real) · **Debugging Challenge** (ซ่อนเฉลยไว้ใต้ hint) ·
Exercises 3 ระดับ · Mini Quiz · Practical Assessment · Real-world Application ·
Summary · Knowledge Checkpoint (เกณฑ์ผ่าน quiz ≥80% + lab + อธิบาย WHY)

## 5 · ระบบใหม่

- **Quiz engine v2** (`assets/quiz.js` + `quiz.css`): คะแนนรวม, เกณฑ์ผ่าน (data-pass, default 80%),
  Pass/Fail summary, ปุ่มลองใหม่, สุ่มลำดับได้ (data-random), เก็บคะแนนดีสุดใน localStorage,
  badge คะแนนเดิม, ตารางความคืบหน้ารวม (`<div class="ec-progress-list">` ใน roadmap),
  keyboard focus style, mobile responsive (button block เต็มความกว้าง)
- **จุดยึดความจริงเดียว**: nav/roadmap/README/index ชี้มาที่ MASTER_CURRICULUM.md

## 6 · ไฟล์ที่แก้/สร้าง

**สร้างใหม่:** `docs/curriculum/MASTER_CURRICULUM.md` · `courses/embedded/01-c-intro-and-data.md` ·
`courses/embedded/04-c-memory-bitwise-volatile.md` · `02_C_Programming/lesson_01_intro.c` ·
`02_C_Programming/lesson_04_memory_bitwise.c` · รายงานนี้
**เขียนใหม่:** `02-first-program-wokwi.md` · `03-buttons-nonblocking.md` ·
`hardware-labs/rs485-light-sensor.md` · `roadmap.md` · `index.md` · `hardware.md` ·
`README.md` · `mkdocs.yml` (nav ใหม่) · `assets/quiz.js` · `assets/quiz.css`
**แก้เฉพาะจุด:** `blink_esp32.ino` (คำเตือนรุ่นบอร์ด) · `rs485_light_sensor.ino` (สมมติฐาน 4 ข้อ)
**ลบ (ถูกแทนด้วยไฟล์ใหม่แล้ว):** `01-c-fundamentals.md` · `lesson_01_c_fundamentals.c`

## 7 · ผลการทดสอบ

| ทดสอบ | ผล |
|---|---|
| `mkdocs build --strict` (ตรวจ link/snippet/nav ทั้งหมด) | ✅ **ผ่านจริง** — build สำเร็จ 1.72s ไม่มี warning (strict จะ fail ทันทีถ้ามี warning) |
| รัน dev server + เปิดหน้าเว็บ | ✅ ใช้งานได้ก่อนหน้านี้ ต่อเนื่องถึงปัจจุบัน |
| คอมไพล์โค้ด C ในเครื่องนี้ | ❌ **ทำไม่ได้** — ไม่มี gcc/clang/MinGW ในเครื่อง (ตรวจ PATH + C:\ แล้ว) — โค้ดผ่านการ review ละเอียดแต่**ยังไม่ถือว่า verified** ผู้เรียนควรรันครั้งแรกบน OnlineGDB แล้วแจ้งผล |
| Quiz v2 ทำงานในเบราว์เซอร์ | ⚠️ ยังไม่ได้ทดสอบอัตโนมัติ — ตรวจด้วยการ review โค้ด; ต้องทดสอบ manual บนหน้าเว็บ (กดตอบ/ลองใหม่/ดูคะแนน) |

## 8 · ประเด็นค้าง (ความเสี่ยง/สิ่งที่ยังไม่ทำ)

1. **คอมไพล์โค้ด C ยังไม่ได้ยืนยัน** ในเครื่องนี้ — ทางแก้: รันบน OnlineGDB หรือติดตั้ง MinGW-w64
2. **Quiz v2 ยังไม่มี automated browser test** — ทดสอบ manual เมื่อเปิดหน้าบทเรียน
3. ข้อความจาก Wokwi diagram.json (บท 3) ควรทดสอบ paste จริงอีกครั้งเมื่อผู้เรียนทำ lab
4. localStorage progress ไม่ sync ข้ามเครื่อง — เป็นข้อจำกัดของ static site ที่ยอมรับโดยตั้งใจ
5. ไฟล์เดิมอีก 2 ไฟล์ใน repo (blink_uno.ino, รายงานนี้อ้าง snippet ของ .ino) ยังอ้างอิงอยู่ — ใช้งานได้ปกติ
6. โฟลเดอร์เปล่า 01_, 04_, 06-09 ยังคงอยู่ (ไม่กระทบเว็บ) — ลบได้เมื่อจัดระเบียบ repo

## 9 · เฟสพัฒนาถัดไปที่แนะนำ

1. **บท C เพิ่มเติม** (operators/loops → functions → arrays/strings) ให้ครบ Phase 1 ก่อนแตะ pointer ลึก
2. บท PWM/ADC/interrupt ของ Phase 2-3 (lab Wokwi)
3. บท "อ่าน datasheet อย่างมืออาชีพ" — ใช้ ATmega328P datasheet จริงเป็นครั้งแรก
4. ทดสอบ quiz v2 แบบ manual + รวบรวม feedback ผู้เรียน
5. Deploy GitHub Pages (mkdocs build → site/ พร้อมแล้ว ไม่ต้องแก้อะไรเพิ่ม)
6. เพิ่มหลักสูตรใหม่ใน `courses/` (เช่น full-stack) ตามโครงที่รองรับแล้วโดยไม่ต้องรื้อ
