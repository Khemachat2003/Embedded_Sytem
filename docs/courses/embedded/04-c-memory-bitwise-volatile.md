# บทที่ 4 · Bitwise, Pointer & volatile — เครื่องมือระดับ register

!!! abstract "A · จุดประสงค์การเรียนรู้ (Learning Objectives)"
    1. set / clear / toggle / check bit ใน register ด้วย bitwise ได้ทุกรูปแบบ
    2. ใช้ pointer ชี้ address ของหน่วยความจำ/**memory-mapped register** ได้
    3. อธิบายได้ว่า `volatile` แก้ปัญหาอะไร — และ**ไม่แก้**อะไร (atomicity)
    4. เชื่อม bitwise กลับไปที่ DDRB/PORTB ที่เจอในบท 2

**ระดับความยาก:** ★★★☆☆ (3/5) · **เวลา:** 90–120 นาที

## B · ความรู้ก่อนหน้า (Prerequisites)

- [บทที่ 1](01-c-intro-and-data.md) — byte/address, hex, overflow
- [บทที่ 2](02-first-program-wokwi.md) — เห็นแล้วว่า `pinMode` = DDRB บิต 5
- [บทที่ 3](03-buttons-nonblocking.md) — INPUT_PULLUP, millis() non-blocking, debounce
- **ต้องผ่านก่อนถึงจะเริ่มบทนี้ได้:** operators/loops → functions → arrays/strings (อยู่ใน Phase 1 บท C ที่กำลังสร้างเพิ่ม)
  - ถ้ายังไม่เข้าใจ pointer/aaray/string ให้หยุดที่บทนี้แล้วไปทำบท C เสริมให้ครบก่อน — บทนี้ชี้ pointer ไป register ซึ่งต้องเข้าใจ address + type + dereference แน่นก่อน

## C · แนวคิด: register คืออะไร

**Register** = ช่องหน่วยความจำพิเศษ 1-4 ไบต์ภายใน MCU ที่**แต่ละ bit มีความหมายรู้กัน**
เช่น บิตที่ 5 ของ `DDRB` = ทิศทางของขา PB5, บิตที่ 5 ของ `PORTB` = ค่าขาออก PB5

การ "คุม hardware" ทั้งหมด = การเขียนค่า bit ที่ถูกตำแหน่งลง register — โดยไม่แตะบิตอื่น

## D · ทำไมต้องใช้ bitwise (แทนที่จะเขียนทั้ง register)

สมมติ `reg` มี 8 บิตที่แต่ละบิตคุมขาหนึ่ง ๆ — ถ้าอยากเปิดเฉพาะบิต 3:

| วิธี | โค้ด | ปัญหา |
|---|---|---|
| เขียนทับทั้งค่า | `reg = 0x08;` | **ลบค่าบิตอื่นทิ้งหมด** — ขาอื่นพังทันที |
| อ่าน-แก้-เขียน | `reg = reg + 8;` | ถ้าบิต 3 เปิดอยู่แล้วจะกลายเป็น +8 ผิด (carry ไปบิต 4!) |
| bitwise OR | `reg |= (1 << 3);` | เปิดบิต 3 โดยบิตอื่นคงเดิม **เสมอ** ✅ |

## E · ตาราง bitwise ที่ต้องจำให้ขึ้นใจ

| การทำงาน | รูปแบบ | ตัวอย่างบน UNO (บท 2) |
|---|---|---|
| set bit n | `reg |= (1 << n)` | `DDRB |= (1 << 5)` = pinMode(13, OUTPUT) |
| clear bit n | `reg &= ~(1 << n)` | `PORTB &= ~(1 << 5)` = digitalWrite(13, LOW) |
| toggle bit n | `reg ^= (1 << n)` | สลับไฟทันที |
| check bit n | `reg & (1 << n)` | อ่านสถานะขา |

## F · Pointer: ทางเข้าสู่ register จริง

ทุก peripheral ของ MCU มี "ที่อยู่" คงที่บน memory map (datasheet กำหนด)
การเขียน driver จึงเริ่มด้วยการชี้ pointer ไปที่ address นั้น:

**ตัวอย่างบน ATmega328P (Arduino UNO) — จาก datasheet ของ ATmega328P:**
- `DDRB` = address `0x24` (Data Direction Register B)
- `PORTB` = address `0x25` (Port B Data Register)
- `PINB` = address `0x23` (Port B Input Pins)

```c
/* ตัวอย่างบน ATmega328P — address ตรงนี้เฉพาะชิปนี้เท่านั้น */
volatile uint8_t *ddrb = (volatile uint8_t *)0x24UL;
volatile uint8_t *portb = (volatile uint8_t *)0x25UL;

*ddrb  |= (1 << 5);   /* ตั้ง PB5 เป็น output (เทียบเท่า pinMode(13, OUTPUT)) */
*portb |= (1 << 5);   /* ตั้ง PB5 ออก high (เทียบเท่า digitalWrite(13, HIGH)) */
```

**ข้อควรระวังสำคัญ:** address `0x24` / `0x25` ข้างต้นใช้ได้เฉพาะ **ATmega328P** เท่านั้น (อ้างอิงจาก ATmega328P datasheet)

Memory map แยกตามระดับ:
| ระดับ | ตัวอย่าง address | หมายเหตุ |
|-------|------------------|----------|
| Generic ARM Cortex-M | ไม่มี address คงที่สากล | แต่ละ vendor (STM32, NXP, Nordic ฯลฯ) กำหนด memory map เอง |
| Vendor-specific peripheral | ต้องดู reference manual | เช่น STM32 GPIOA อาจอยู่ที่ 0x40020000 บนบางรุ่น แต่ต้องดู reference manual ของรุ่นนั้น |
| ATmega328P register | DDRB = 0x24, PORTB = 0x25 | จาก ATmega328P datasheet เท่านั้น |
| S32K144 register | ต้องดู S32K144 Reference Manual | NXP กำหนด memory map เอง ต้องอ้างอิงเอกสารของ NXP |

**ห้ามเดาสุ่ม address** — การใช้ address ผิดจะทำให้ hardware พังหรือทำงานผิดได้ ต้องเปิด **datasheet / reference manual ของชิปที่คุณใช้** เสมอ

บรรทัดเดียวนี้คือสิ่งที่ vendor HAL ทั้งโลก (STM32 HAL, NXP SDK, ESP-IDF, Arduino core) ทำเบื้องหลัง

## G · volatile — เมื่อโลกภายนอกแก้ตัวแปรเรา

ปัญหา: **interrupt** (hardware เรียกโค้ดเราเอง) เขียนค่า flag ระหว่างที่ main loop กำลังรอ

```c
volatile uint8_t flag = 0;     /* conceptual — รันได้เฉพาะบน MCU */

ISR(TIMER1_COMPA_vect) {       /* Interrupt Service Routine */
    flag = 1;                   /* เขียนเบื้องหลังโปรแกรมหลัก */
}

int main(void) {
    while (flag == 0) { }       /* รอจนกว่า interrupt เขียน flag */
}
```

ถ้า**ไม่มี** `volatile`: compiler เห็นว่า `main` ไม่เคยแก้ `flag` เลย
จึงอ่านค่า**ครั้งเดียว**แล้วตัดการอ่านซ้ำทิ้ง (optimization) → ลูปค้างตลอดกาล
มี `volatile`: compiler ต้องอ่านค่าจากหน่วยความจำใหม่ทุกรอบ → ทำงานถูก

!!! warning "เข้าใจผิดอันตราย: volatile ≠ atomic"
    `volatile` แปลว่า "อ่านค่าใหม่ทุกครั้ง" **เท่านั้น** — มันไม่ได้ป้องกันการแย่งกันแตะตัวแปร
    ถ้า ISR กับ main ทำ **read-modify-write** พร้อมกัน เช่น `flag++` — ค่าอาจหาย (race condition)
    วิธีแก้จริง: ปิด interrupt ชั่วคราวรอบจุดวิกฤต หรือใช้ atomic operation
    (เจาะลึกใน Phase 4 — ตอนนี้จำแค่หลักนี้ให้แม่น)

`volatile` ยัง **ไม่ใช่ memory barrier** — มันบังคับให้อ่าน/เขียนหน่วยความจำจริงทุกครั้ง แต่ไม่รับประกันว่าการเรียงลำดับการเข้าถึงหลาย address จะถูกมองเห็นเหมือนกันโดยทุก core หรือ peripheral (สำคัญใน multi-core / DMA — เจาะลึก Phase 4)

## โค้ดเต็ม (พิมพ์เอง + รันบน PC/OnlineGDB)

ไฟล์: `02_C_Programming/lesson_04_memory_bitwise.c`

```c
--8<-- "02_C_Programming/lesson_04_memory_bitwise.c"
```

ทำนายก่อนรัน: `reg` หลัง set bit 3 และ 5 = ? หลัง clear bit 3 = ? หลัง toggle bit 5 = ?

## H · Hardware Lab

**บน PC:** รันไฟล์ .c ข้างบน แล้วเทียบคำทำนายทั้งสามข้อ
**บนบอร์ดจริง/Wokwi (ถ้าพร้อม):** ลองเขียน blink แบบ register ตรง ๆ:

```c
void setup() {
  DDRB |= (1 << 5);              /* แทน pinMode(13, OUTPUT) */
}
void loop() {
  PORTB ^= (1 << 5);             /* toggle ขา 13 — แทน digitalWrite 2 ครั้ง */
  delay(500);
}
```

ถ้าไฟกระพริบเหมือนบท 2 เป๊ะ — แสดงว่าคุณเขียน "หน้ากาก Arduino" ขึ้นมาเองได้แล้ว

## I · Debugging Challenge

Firmware นี้ค้างไม่ยอมออกจากลูปรอ — ทั้งที่ hardware ยืนยันว่า interrupt ทำงานถูกต้อง:

```c
uint8_t ready = 0;        /* ISR จะตั้งเป็น 1 เมื่อข้อมูลพร้อม */
/* ... ISR ตั้ง ready = 1 ... */
while (!ready) { }        /* ค้างที่นี่ตลอดในเวอร์ชัน release (optimized) */
```

??? note "คำใบ้"
    เวอร์ชัน debug ทำงานปกติ แต่เวอร์ชัน release (เปิด optimization) ค้าง — ใครเป็นคนตัดอะไรทิ้ง?

??? success "เฉลย"
    ตัวแปร `ready` **ไม่มี volatile** — compiler เห็นว่า `main` ไม่แก้ค่าเลย จึง optimize
    การอ่านซ้ำออก กลายเป็น `if (!ready) while(1);` — บั๊กคลาสสิกที่ "หายตอนส่งงานจริง"
    แก้ด้วย `volatile uint8_t ready = 0;` — บั๊กประเภทนี้**หายากที่สุด**เพราะทำงานต่างกันระหว่าง debug/release

## J · แบบฝึกหัด 3 ระดับ

- [ ] **Easy** — เขียน `set_bit()`, `clear_bit()`, `toggle_bit()`, `is_bit_set()` ทั้งสี่ฟังก์ชัน
- [ ] **Intermediate** — เขียน blink บน UNO/Wokwi ด้วย register ล้วน (section H) แล้วอธิบายทุกบรรทัด
- [ ] **Advanced** — ออกแบบฟังก์ชัน `uint8_t apply_mask(uint8_t reg, uint8_t mask, uint8_t mode)`
      โดย mode ให้เลือก set/clear/toggle — แล้วอธิบายว่าทำไม `flag++` บน volatile ยัง race ได้

## K · Mini Quiz

<div class="quiz" data-pass="80" data-title="บทที่ 4 · Bitwise, Pointer & volatile">
[{"q":"reg |= (1 << 3) ทำอะไร?","options":["ลบค่า register","set bit 3 เป็น 1 โดยบิตอื่นไม่เปลี่ยน","เลื่อน register ไป 3 บิต","เทียบว่าบิต 3 เป็น 1 หรือไม่"],"answer":1,"explain":"OR กับ mask ที่มีแค่บิต 3 — บิต 3 = 1 และบิตอื่นคงเดิม นี่คือ pinMode ที่คุณใช้ในบท 2 แบบไม่มีหน้ากาก"},
{"q":"reg &= ~(1 << 3) ทำอะไร?","options":["set บิต 3","toggle บิต 3","clear บิต 3 เป็น 0 โดยบิตอื่นไม่เปลี่ยน","เช็คค่าบิต 3"],"answer":2,"explain":"AND กับ mask ที่เป็น 1 ทุกบิตยกเว้นบิต 3 — เท่ากับล้างเฉพาะบิตนั้น และไม่มีปัญหา carry แบบการลบ"},
{"q":"ตัวแปรแบบไหนต้องประกาศ volatile?","options":["ตัวแปรที่ใช้บ่อย","ตัวแปรที่ถูกแก้ค่าจาก interrupt หรือ hardware นอก flow ปกติ","ตัวแปรค่าคงที่","ตัวแปร float"],"answer":1,"explain":"volatile บอก compiler ว่าค่าเปลี่ยนนอก flow ปกติ — ห้ามตัดการอ่านค่าทิ้ง ไม่งั้นลูปรอ interrupt จะกลายเป็นลูปไม่รู้จบ"},
{"q":"volatile ช่วยแก้ race condition ของ flag++ ใน ISR กับ main ไหม?","options":["ช่วยได้เต็มที่","ไม่ช่วย — volatile เกี่ยวกับการอ่านค่าใหม่เท่านั้น ไม่ใช่การ lock","ช่วยถ้าใส่ static ด้วย","MCU ไม่มีปัญหานี้"],"answer":1,"explain":"flag++ เป็น read-modify-write — ถูกขัดจังหวะกลางทางได้แม้คอมไพล์ถูก วิธีแก้คือ critical section หรือ atomic operation ไม่ใช่ volatile"},
{"q":"เหตุใดแต่ละ MCU จึงมี Memory Map ต่างกัน?","options":["ทุก MCU ใช้ address เดียวกัน","แต่ละ vendor ออกแบบ memory map เองตามสถาปัตยกรรม","Address ไม่สำคัญกับการเขียน driver","ใช้ address เดียวกันทุกชิปเพื่อความง่าย"],"answer":1,"explain":"แต่ละ MCU vendor (STM32, NXP, Nordic, Atmel ฯลฯ) ออกแบบ memory map ของตัวเอง ตาม datasheet / reference manual ของชิปนั้น ๆ ต้องเปิดเอกสารของผู้ผลิตเพื่อดู address ของ peripheral จริง ไม่ควรเดาสุ่ม address"},
{"q":"จะหา address ของ GPIO Register เช่น DDRB บน ATmega328P ได้จากไหน?","options":["เดาจากประสบการณ์","ดูใน ATmega328P Datasheet ของ Microchip/Atmel","ใช้ address เดียวกับ STM32","ไม่จำเป็นต้องรู้ address"],"answer":1,"explain":"DDRB = 0x24, PORTB = 0x25, PINB = 0x23 บน ATmega328P มาจาก datasheet ของชิปนั้นโดยตรง แต่ละ MCU รุ่นมี address คนละอย่าง ต้องอ้างอิง datasheet ของรุ่นที่ใช้จริง"},
{"q":"ทำไมจึงไม่ควรเดา address ของ register เองเมื่อเขียน driver?","options":["address ทุกชิปเท่ากันหมด","การใช้ address ผิดอาจทำให้ hardware พังหรือทำงานผิด","address ไม่ส่งผลต่อการทำงาน","เดาได้ถูกเสมอ"],"answer":1,"explain":"การชี้ pointer ไปที่ address ผิดอาจเขียนทับ register อื่น ทำให้ peripheral ทำงานผิด หรือ hardware เสียหาย ต้องเปิด datasheet / reference manual เสมอก่อนเขียน driver"},{"q":"*(uint32_t *)address คือรูปแบบอะไร?","options":["pointer ผิดกฎหมาย","รูปแบบ memory-mapped I/O — อ่าน/เขียนค่า 32 บิตที่ address นั้น","ค่าคงที่ของ linker","ฟังก์ชันพิเศษของ CPU"],"answer":1,"explain":"รูปแบบ (uint32_t *)address คือวิธีอ่าน/เขียน memory-mapped I/O แต่ต้องรู้ address จริงของ peripheral จาก datasheet ของ MCU ที่ใช้ ไม่ใช่ address คงที่สากล"},{"q":"ถ้าเขียนค่าลง address ที่ผิดบน MCU จะเกิดอะไรขึ้น?","options":["ไม่เกิดอะไรขึ้น","อาจเขียนทับ register อื่น ทำให้ peripheral ทำงานผิด หรือ hardware เสียหาย","CPU จะรีสตาร์ทอัตโนมัติ","ระบบจะแจ้งเตือนข้อผิดพลาด"],"answer":1,"explain":"MCU ไม่มีระบบป้องกันการเขียน address ผิด — การชี้ pointer ไป address ผิดอาจทำลายการตั้งค่าอื่น หรือทำให้ hardware เสียหายถาวร"}
{"q":"ทำไมบั๊ก volatile มักหายตอนเปิด optimization แล้วโผล่อีกทีตอน release?","options":["บังเอิญ","เพราะ optimizer เป็นคนตัดการอ่านค่าซ้ำทิ้ง — พฤติกรรมต่างกันระหว่าง debug/release","optimization แก้บั๊กให้","ตัวประมวลผลเสีย"],"answer":1,"explain":"compiler มีสิทธิ์ตัดการอ่านค่าที่มันเห็นว่าซ้ำได้ผลเดิม — เมื่อไม่มี volatile มันเห็นว่าโปรแกรมหลักไม่แตะตัวแปรเลย จึงตัดทิ้ง"}]
</div>

## L · ประเมินภาคปฏิบัติ (Practical Assessment)

ส่งให้ครู: (1) โค้ดฟังก์ชัน bitwise ทั้งสี่ที่เขียนเอง (2) โค้ด blink แบบ register (ถ้าทำ) +
อธิบายว่า `PORTB ^= (1<<5)` ต่างจาก `digitalWrite` สองครั้งยังไง
(3) ตอบด้วยคำพูดตัวเอง: **volatile แก้อะไร และไม่แก้อะไร**

## M · ใช้จริงในงานไหนบ้าง

- **ทุก HAL/driver ในโลก** คือ pointer ไป memory-mapped register + bitwise mask — ตั้งแต่ LED ไปจนถึง FlexCAN ของรถยนต์
- **volatile อยู่ในทุก vendor header:** ลองเปิดไฟล์ CMSIS ของ STM32 หรือ HAL ของ NXP — ทุก register ประกาศ `volatile`
- **บั๊ก optimizer-vs-debug** คือประสบการณ์เลือดเนื้อของ engineer สาย firmware ทุกคน

## N · สรุป

- Register = ช่องที่แต่ละ bit มีความหมาย — แตะด้วย **`|=` `&=` `^=`** เท่านั้น อย่าเขียนทับทั้งค่า
- Pointer + fixed address = **memory-mapped I/O** พื้นฐานของ driver ทุกตัว
- `volatile` บังคับให้อ่านค่าใหม่ — จำเป็นกับตัวแปรที่ ISR/hardware แก้
- **volatile ≠ atomic** — `flag++` ยัง race ได้ (แก้จริงใน Phase 4)

## O · Knowledge Checkpoint

ผ่านเมื่อ: **quiz ≥ 80%** + เขียนฟังก์ชัน bitwise ทั้งสี่ได้โดยไม่เปิดเฉลย +
อธิบาย volatile กับ atomicity แยกกันได้
ถ้าไม่ผ่าน: ทบทวนตาราง bitwise (E) และส่วน volatile (G) — บทนี้คือเสาหลักของ Phase 3-4 ทั้งหมด

กลับไปดูหลักสูตรทั้งหมด: [แผนการเรียน 0→100](../../roadmap.md)
