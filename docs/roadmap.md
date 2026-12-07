# แผนการเรียน 0→100

โครงหลักสูตรฉบับเต็มอยู่ที่ [Master Curriculum](curriculum/MASTER_CURRICULUM.md)
— หน้านี้คือมุมมองผู้เรียน: สถานะ + ความคืบหนันของคุณ

สถานะ: ✅ พร้อมเรียน · 🚧 กำลังสร้างเนื้อหา · 📋 วางแผนแล้ว

## ภาพรวม 5 Phases

| Phase | หัวข้อ | น้ำหนัก | สถานะ |
|---|---|---|---|
| 1 | C Programming Foundation | 35% | 🚧 (พื้นฐาน+bitwise/pointer/volatile พร้อม) |
| 2 | Electronics & MCU Architecture | 20% | 🚧 (labs UNO บท 2-3 พร้อม) |
| 3 | Peripherals & Communication | 20% | 📋 (Lab A RS485 พร้อม) |
| 4 | Advanced Firmware Engineering | 15% | 📋 |
| 5 | Real Projects & Integration | 10% | 📋 |

**Embedded Linux = สายเฉพาะทางคู่ขนาน** หลังจบ Phase 2 — ไม่ใช่ระดับถัดไปของ MCU

## บทเรียนที่พร้อมเรียนตอนนี้

**Phase 1 · C Foundation (35%) — เรียนลำดับ 01 → 02 → 03 → (บท C เสริม) → 04**

- [ ] [บทที่ 1 · โปรแกรมทำงานยังไง + ข้อมูล (build process, hex, overflow)](courses/embedded/01-c-intro-and-data.md) ✅
- [ ] [บทที่ 2 · โปรแกรมแรกบน Wokwi (blink + DDRB/PORTB mapping)](courses/embedded/02-first-program-wokwi.md) ✅
- [ ] [บทที่ 3 · ปุ่มกด & non-blocking (pull-up, millis, debounce)](courses/embedded/03-buttons-nonblocking.md) ✅
- [ ] [บทที่ 4 · Bitwise, Pointer & volatile (เครื่องมือระดับ register)](courses/embedded/04-c-memory-bitwise-volatile.md) 🚧
  - ⚠️ **สถานะ: Optional / Prerequisites Incomplete** — ต้องผ่าน operators/loops/functions/arrays/strings (บท C เสริมด้านล่าง) ก่อนจึงเริ่มบทที่ 4 ได้เต็มรูปแบบ
  - บทนี้อ้างอิง pointer และ memory-mapped register ซึ่งต้องพื้นฐานจากบท C เสริมก่อน
- 🚧 บท C เสริมที่ต้องทำก่อนบทที่ 4:
  - [ ] Operators, conditional, loops (P1-L03)
  - [ ] Functions, scope & lifetime (P1-L04)
  - [ ] Arrays & strings (P1-L05)

**Phase 2 · MCU Labs (20%) — บนบอร์ดจริง / Wokwi**

- 🚧 บทถัดไป: PWM → ADC → interrupt/timer จริง

**ห้องแล็บฮาร์ดแวร์ (เมื่อมีบอร์ด/เซ็นเซอร์จริง)**

- [ ] [Lab A · เซ็นเซอร์วัดแสง RS485/Modbus](courses/embedded/hardware-labs/rs485-light-sensor.md) ✅

## ความคืบหน้าของคุณ (เครื่องนี้)

<div class="ec-progress-list"></div>

!!! info "ความคืบหน้าเก็บที่ไหน"
    คะแนน quiz เก็บใน **browser localStorage ของเครื่องนี้เท่านั้น** —
    เปลี่ยนเบราว์เซอร์/เครื่องแล้วคะแนนไม่ย้ายตาม (สถาปัตยกรรม static site ไม่มี backend)
    สถานะ "ผ่าน" ที่แท้จริงคือ lab + งานที่ส่งให้ครูตรวจ ไม่ใช่แค่คะแนน quiz

## เกณฑ์ผ่าน 1 บท

1. **Quiz ≥ 80%** (ทำใหม่ได้จนกว่าจะผ่าน)
2. **Lab:** ทำจนได้พฤติกรรมที่กำหนดด้วยตัวเอง
3. **อธิบาย WHY** ได้ด้วยคำของตัวเอง (ส่งให้ครูใน chat ตรวจ)

ผ่านครบ 3 ข้อจึงไปบทถัดไป — **quiz อย่างเดียวไม่ถือว่าเข้าใจแล้ว**
