# โครงหลักสูตรฉบับหลัก (Master Curriculum)

> เอกสารนี้คือ **single source of truth** ของหลักสูตร Embedded_Class
> ทุกหน้าเว็บ (หน้าแรก, แผนการเรียน, navigation) ต้องสอดคล้องกับเอกสารนี้
> เมื่อเพิ่ม/แก้บทเรียน ให้มาอัปเดตตารางสถานะในนี้ก่อน แล้วค่อยแก้ nav

## หลักการสอน (Teaching Methodology)

- ภาษาไทยเป็นหลัก คงศัพท์เทคนิค **ภาษาอังกฤษตามต้นฉบับ** (register, datasheet, ISR, pull-up ฯลฯ)
- อธิบาย **WHY ก่อน HOW** — อธิบายกลไกภายใน MCU/วงจร ไม่ใช่แค่วิธีเรียก API
- ห้ามสอน pointer / bitwise / volatile ก่อนผู้เรียนเข้าใจพื้นฐาน (ที่อยู่หน่วยความจำ, ชนิดข้อมูล, ฐานสอง)
- วงจรการสอนทุกบท: **CONCEPT → EXPLANATION → EXAMPLE → PREDICTION → PRACTICE → DEBUGGING → ASSESSMENT → REVIEW**
- เมื่อผู้เรียนตอบผิด: หา misconception → อธิบายว่าทำไมผิด → กลับไปพื้นฐาน → ตั้งคำถามยืนยันซ้ำ — ไม่เฉลยเฉย ๆ
- ทุกบทเรียนใช้ [standard lesson template](#standard-lesson-template)
- **Lab แยกชัด**: simulation (Wokwi/PC) vs real hardware — ผลจากตัวจำลองไม่เท่ากับการวัดของจริง

## น้ำหนักหลักสูตร — 5 Phases

| Phase | หัวข้อ | น้ำหนัก | เป้าหมาย |
|---|---|---|---|
| 1 | C Programming Foundation | 35% | พื้นฐาน C ที่ embedded ใช้จริง ถึงระดับ register access |
| 2 | Electronics & MCU Architecture | 20% | เข้าใจไฟฟ้าและภายใน MCU ก่อนแตะ hardware ลึก |
| 3 | Peripherals & Communication | 20% | GPIO/timer/PWM/ADC/interrupt + UART/I2C/SPI/RS485/Modbus/CAN |
| 4 | Advanced Firmware Engineering | 15% | Bare-metal, RTOS, debugging, testing, MISRA, architecture |
| 5 | Real Projects & Integration | 10% | ระบบสมบูรณ์: IoT, industrial, capstone portfolio |

**Embedded Linux = สายเฉพาะทางคู่ขนาน** (ไม่ใช่ระดับถัดไปของ MCU) — แยก branch หลังจบ Phase 2

---

## Phase 1 — C Programming Foundation (35%)

### Module 1.1 · พื้นฐานโปรแกรมและข้อมูล

| ID | บทเรียน | Prerequisites | อุปกรณ์ | สถานะ |
|---|---|---|---|---|
| P1-L01 | โปรแกรมทำงานยังไง: build process (preprocessor→compiler→assembler→linker), cross-compilation | — | PC/OnlineGDB | ✅ |
| P1-L02 | ตัวแปร ชนิดข้อมูล fixed-width (`stdint.h`), byte/address, ฐานสอง/สิบหก | P1-L01 | PC/OnlineGDB | ✅ (รวมใน P1-L01) |
| P1-L03 | Operators, conditional, loops | P1-L02 | PC/OnlineGDB | 🚧 |
| P1-L04 | Functions, scope & lifetime | P1-L03 | PC/OnlineGDB | 🚧 |
| P1-L05 | Arrays & strings | P1-L04 | PC/OnlineGDB | 🚧 |
| P1-L06 | Signed/unsigned, integer overflow, undefined behavior | P1-L02 | PC/OnlineGDB | ✅ (เริ่มใน P1-L01) |

### Module 1.2 · Pointer และหน่วยความจำ

| ID | บทเรียน | Prerequisites | อุปกรณ์ | สถานะ |
|---|---|---|---|---|
| P1-L07 | Pointer พื้นฐาน, memory addressing, memory-mapped I/O | P1-L05, PH2 บท 2-3 | PC | 🚧 (รอ P1-L03–P1-L05 สร้างเสร็จก่อน) |
| P1-L08 | Pointer arithmetic, stack vs heap | P1-L07 | PC | 🚧 |

### Module 1.3 · โครงสร้างข้อมูล

| ID | บทเรียน | Prerequisites | อุปกรณ์ | สถานะ |
|---|---|---|---|---|
| P1-L09 | `struct` / `union` / `enum` | P1-L07 | PC | 🚧 (รอ P1-L07 พร้อมก่อน) |
| P1-L10 | Memory alignment & padding | P1-L09 | PC | 🚧 |

### Module 1.4 · Embedded C เฉพาะทาง

| ID | บทเรียน | Prerequisites | อุปกรณ์ | สถานะ |
|---|---|---|---|---|
| P1-L11 | Bitwise operations — ภาษาของ register | P1-L02 | PC | ✅ (บท 4 บนเว็บ) |
| P1-L12 | `const` / `volatile` / `static` / `extern` | P1-L07 | PC | 🚧 (รอ P1-L07 พร้อมก่อน) |
| P1-L13 | Preprocessor, header/source, compilation & linking | P1-L01 | PC | 🚧 |
| P1-L14 | Atomicity, race conditions, reentrancy, compiler optimization | P1-L12 | PC | ✅ (แนวคิดในบท 4) |
| P1-L15 | Type casting ที่ปลอดภัย + embedded C best practices | ทุกบทก่อนหน้า | PC | 🚧 |

> บท L03-L05 เป็นเงื่อนไข **ก่อน** เรียน L07 อย่างเต็มรูปแบบ — ปัจจุบัน L03-L05 ยัง 🚧 (กำลังสร้าง) ดังนั้น L07 (บท 4 บนเว็บ) จึงยังไม่แนะนำให้เรียนจนกว่าจะผ่าน L03-L05 แล้ว
> (P1-L07/L09/L11/L12) เขียนให้เรียนได้หลังผ่านบท C เสริม P1-L03, P1-L04, P1-L05 แล้วเท่านั้น

## Phase 2 — Electronics & MCU Architecture (20%)

### Module 2.1 · ไฟฟ้าพื้นฐาน

แรงดัน/กระแส/ความต้านทาน/กำลัง · กฎของโอห์ม/เคิร์ชอฟฟ์ · วงจรอนุกรม/ขนาน ·
สัญญาณ digital vs analog · logic HIGH/LOW · pull-up/pull-down (เจอแล้วใน MCU บท 3) ·
push-pull vs open-drain · logic level 3.3V/5V · voltage divider · transistor/MOSFET/relay ·
diode/capacitor/regulator · grounding & common ground · protection circuit · noise เบื้องต้น
— สถานะ: 🚧 (แนวคิดบางส่วนฝังใน MCU บท 2-3 แล้ว)

### Module 2.2 · สถาปัตยกรรม MCU

CPU/ALU/registers · clock/reset/oscillator · Flash/SRAM/EEPROM · memory map ·
GPIO internals: AVR DDRx/PORTx/PINx (สอนแล้วใน MCU บท 2) · bus & peripheral clock · clock tree · pin multiplexing
— สถานะ: 🚧

### Module 2.3 · MCU Level 1 Labs (Arduino UNO / ATmega328P)

| ID | Lab | Prerequisites | สถานะ |
|---|---|---|---|
| M2-LAB1 | LED Blink + register mapping (DDRB/PORTB/PINB) | P1-L01-02 | ✅ (บท 2 เว็บ) |
| M2-LAB2 | ปุ่มกด, INPUT_PULLUP, non-blocking millis | บท 2 | ✅ (บท 3 เว็บ) |
| M2-LAB3 | PWM — ปรับความสว่าง | บท 3 | 🚧 |
| M2-LAB4 | ADC — อ่านค่า analog | บท 3 | 🚧 |
| M2-LAB5 | Interrupt จริง + debounce | บท 3, P1-L14 | 🚧 |
| M2-LAB6 | Timer ภายใน MCU | บท 3 | 🚧 |
| M2-LAB7-10 | UART → I2C → SPI บน UNO | บท 1-3 + P1-L07 | 📋 |

## Phase 3 — Peripherals & Communication (20%)

- GPIO register-level · Timer/prescaler/overflow/input capture/output compare · PWM (frequency/duty/resolution) · ADC (resolution/reference/sampling/quantization) · Interrupt: ISR/priority/shared variables
- **Communication — แยกชั้นให้ชัดทุกโปรโตคอล**: (1) ทำไมมีโปรโตคอลนี้ (2) physical vs logical layer (3) สาย/ขา (4) timing (5) โครงเฟรม (6) ข้อกำหนดไฟฟ้า (7) ต่อวงจร (8) โค้ด (9) debugging (10) งานจริง
- UART → RS232/RS485 (**ชั้นไฟฟ้า** แยกจาก UART **โปรโตคอล logic**) → Modbus RTU → I2C → SPI → CAN → LIN
- DMA · Watchdog · อ่าน datasheet/reference manual · logic analyzer · oscilloscope
- สถานะ: 🚧 (Lab RS485 ของจริงพร้อมแล้ว; บททฤษฎี 📋)

## Phase 4 — Advanced Firmware Engineering (15%)

Bare-metal & register-level · HAL & driver design · interrupt-driven architecture · DMA ·
FreeRTOS (task/scheduler/queue/semaphore/mutex/event groups) · race/deadlock/critical section/atomic ·
watchdog · low-power · bootloader & firmware update · flash management ·
debugging ผ่าน JTAG/SWD (J-Link, OpenSDA) · unit/integration testing · Git · build systems · MISRA-C · firmware architecture
- **Hardware Level 2 (ESP32/ESP32-S3)**: Arduino vs ESP-IDF, WiFi/BLE/MQTT, FreeRTOS
- **Hardware Level 3 (S32K144EVB)**: PCC/SIM/PORT/LPUART/LPI2C/LPSPI/FlexCAN + register-level + อ่าน reference manual
- **Hardware Level 4 (STM32 Nucleo + nRF52840)**: STM32 HAL/LL, NVIC, SWD, Nordic BLE, driver portability
- สถานะ: 📋 (คาด 8-10 บท)

## Phase 5 — Real Projects & Integration (10%)

Sensor integration · industrial communication · IoT/MQTT · system architecture ·
error handling · fault detection · reliability · power management · production · documentation · portfolio
- Capstone: สถานีวัดอากาศ+แสง (RS485 Modbus) → MQTT → dashboard (เชื่อมกับหลักสูตร full-stack ในอนาคต)
- สถานะ: 📋

## Embedded Linux Branch (คู่ขนาน — หลังจบ Phase 2)

Linux fundamentals · shell/filesystem/permissions · GPIO via libgpiod · UART/I2C/SPI ·
device tree · kernel vs user space · device driver intro · cross-compilation · systemd · SSH/networking · MQTT · Docker
- Hardware: Raspberry Pi 4, Pi Zero 2 W, Radxa Q6A (+ QEMU สำหรับผู้ไม่มีบอร์ด)
- สถานะ: 📋

---

## Hardware Learning Path

| Level | อุปกรณ์ | บทบาท | เครื่องมือประกอบ |
|---|---|---|---|
| 1 | Arduino UNO / Nano (ATmega328P) | พื้นฐาน MCU, register AVR | Breadboard, DMM |
| 2 | ESP32-WROOM / ESP32-S3 | IoT, FreeRTOS, WiFi/BLE | USB-to-UART |
| 3 | NXP S32K144EVB | Automotive bare-metal, CAN | J-Link EDU Mini / OpenSDA |
| 4 | STM32 Nucleo + Nordic nRF52840 | Cross-platform, BLE, portability | ST-Link, J-Link |
| 5 | Pi 4 / Pi Zero 2 W / Radxa Q6A | Embedded Linux branch | SSH, QEMU (ทางเลือก) |

## Prerequisite Map

```mermaid
graph LR
    P1["Phase 1<br/>C Foundation"] --> P2["Phase 2<br/>Electronics + MCU"]
    P2 --> P3["Phase 3<br/>Peripherals + Protocols"]
    P3 --> P4["Phase 4<br/>Firmware Engineering"]
    P4 --> P5["Phase 5<br/>Capstone"]
    P2 -.->|"branch คู่ขนาน"| EL["Embedded Linux"]
    EL -.-> P5
    P1 --> Q["Wokwi labs<br/>(บท 2-3 ทำได้เลย)"]
    Q --> P2
```

- **เรียนตามลำดับ:** Phase 1 → 2 → 3 → 4 → 5
- **ทำได้พร้อมกัน:** Wokwi labs (บท 2-3) เรียนควบคู่ Phase 1
- **แยกสายได้:** หลังจบ Phase 2 เลือก MCU track (Phase 3-4) หรือ/และ Embedded Linux branch

## Standard Lesson Template

ทุกบทเรียนต้องมีตามลำดับ: **A** Learning Objectives · **B** Prerequisites ·
**C** Concept Introduction · **D** Why Does It Work · **E** Visual Explanation ·
**F** Technical Deep Dive · **G** Code Walkthrough · **H** Hardware Lab ·
**I** Debugging Challenge (ไม่เฉลยทันที) · **J** Exercises 3 ระดับ (Easy/Intermediate/Advanced) ·
**K** Mini Quiz · **L** Practical Assessment · **M** Real-world Application ·
**N** Summary · **O** Knowledge Checkpoint

## Assessment Framework

ระดับคำถาม: **L1** Basic · **L2** Conceptual · **L3** Code Analysis · **L4** Circuit Analysis · **L5** Engineering Problem Solving

เกณฑ์ผ่าน 1 บท:

1. Quiz ≥ **80%**
2. Practical: ทำ lab จนได้พฤติกรรมที่กำหนดด้วยตัวเอง
3. อธิบาย **WHY** ที่โครงสร้างทำงาน ได้ด้วยคำพูด/เขียนของตัวเอง

> Quiz อย่างเดียว **ไม่ถือว่า mastery** — ผู้เรียนต้องผ่าน lab + ส่งงานอธิบายเหตุผลด้วย
> ความคืบหน้า (คะแนน quiz) เก็บใน browser localStorage ของแต่ละเครื่องเท่านั้น
> — เปลี่ยนเครื่อง/เบราว์เซอร์แล้วไม่ย้ายตาม (สถาปัตยกรรม static site ไม่มี backend)
