# ฮาร์ดแวร์ในหลักสูตร

!!! note "ไม่จำเป็นต้องมีอุปกรณ์เพื่อเรียน"
    บท 1-4 ทำบน PC/OnlineGDB และ Wokwi ได้ทั้งหมด — หน้านี้สำหรับผู้ที่มีบอร์ดจริง
    และต้องการเดินตาม hardware path (Level 1→5) ของ[หลักสูตร](curriculum/MASTER_CURRICULUM.md)

## บอร์ด MCU (ตามระดับในหลักสูตร)

| ระดับ | บอร์ด | บทบาท | หมายเหตุ |
|---|---|---|---|
| L1 | Arduino UNO (ATmega328P) | พื้นฐาน MCU + register AVR (DDRB/PORTB/PINB) | logic 5V |
| L1 | Arduino Nano | เท่า UNO แต่เล็ก/ breadboard-friendly | logic 5V |
| L2 | ESP32-WROOM | IoT: WiFi/BLE, FreeRTOS, ESP-IDF vs Arduino | **logic 3.3V** — ระวังต่ออุปกรณ์ 5V ตรง ๆ; LED บนบอร์ดหลายรุ่นอยู่ GPIO2 แต่**ไม่ใช่ทุกรุ่น** |
| L2 | ESP32-S3 | รุ่นใหม่: มีคำสั่งเพิ่มสำหรับ AI/audio | devkit ส่วนใหญ่**ไม่มี LED บนบอร์ด** — ต้องต่อ LED เอง |
| L3 | NXP S32K144EVB-Q100 | automotive bare-metal, CAN/LIN, อ่าน reference manual | debug ผ่าน OpenSDA หรือ **J-Link EDU Mini** |
| L4 | STM32 Nucleo (ระบุรุ่นบอร์ด เช่น F103RB) | STM32 HAL/LL, NVIC, SWD | debug ผ่าน **ST-Link** (บนบอร์ด) |
| L4 | Nordic nRF52840 | BLE + driver portability ข้ามตระกูล | debug ผ่าน **J-Link EDU Mini** |

## Embedded Linux (สายคู่ขนาน — Level 5)

| บอร์ด | บทบาท |
|---|---|
| Raspberry Pi 4 Model B | Linux หลักของสาย: shell, device tree, libgpiod, systemd, Docker |
| Raspberry Pi Zero 2 W | ประหยัดไฟ/เล็ก — โปรเจกต์ embedded พร้อม wireless |
| Radxa Q6A | edge computing / ต่อยอด |
| Arduino UNO Q | มีในมือ — ยังไม่มีบทเรียนเฉพาะ (ใช้ร่วมกับ L1 ได้) |

## เครื่องมือประกอบ (มีแล้ว — ใช้ที่ไหน)

| เครื่องมือ | ใช้ในหลักสูตรเมื่อไหร่ |
|---|---|
| SEGGER J-Link EDU Mini | debug S32K144 / nRF52840 ผ่าน SWD/JTAG (Phase 4) |
| ST-Link | debug STM32 Nucleo (Phase 4) |
| USB-to-UART adapter | flash/bootloader ESP32, ดู log, แก้ปัญหา boot |
| โมดูล RS485 adapter (auto-direction หรือ MAX485) | [Lab A · เซ็นเซอร์ RS485](courses/embedded/hardware-labs/rs485-light-sensor.md) — อ่านสมมติฐานก่อน |
| Logic analyzer | ดูสัญญาณ UART/I2C/SPI จริง — บท Debugging (Phase 3) |
| Oscilloscope | ดู waveform/analog จริง — PWM, bounce, noise |
| มัลติมิเตอร์ | เช็กแรงดัน/กระแส/ต่อ-ไม่ต่อ — ใช้ทุก lab ของจริง |
| Bench Power Supply | จ่ายไฟทดลองพร้อม limit กระแส (ป้องกันของพัง) |
| Soldering Station | ประกอบวงจรถาวร/เปลี่ยนอุปกรณ์ — โปรเจกต์ capstone |
| Breadboard + สายจัมเปอร์ + LED/R/C เบื้องต้น | lab ทุก Level 1 |

!!! tip "ลำดับการซื้อ (ถ้าเพิ่งเริ่มและงบจำกัด)"
    1. ไม่ต้องซื้อเลย — เรียนบท 1-4 บน Wokwi ก่อน
    2. มี UNO แล้ว = ทำได้ 90% ของ Level 1
    3. ESP32 คือตัวที่สองที่คุ้มที่สุด (IoT + FreeRTOS)
    ส่วน analyzer/scope ซื้อเมื่อถึง Phase 3 — ไม่ต้องรีบ
