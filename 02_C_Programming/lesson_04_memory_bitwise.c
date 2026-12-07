/*
 * Lesson 04: Bitwise, Pointer & volatile — เครื่องมือระดับ register
 *
 * Prerequisites: บท 1 (byte/address/ชนิดข้อมูล/overflow) และบท 2-3 (เห็น GPIO แล้ว)
 * รันบน PC:   gcc lesson_04_memory_bitwise.c -o lesson04 && ./lesson04
 * หรือออนไลน์: https://www.onlinegdb.com (เลือกภาษา C)
 */

#include <stdio.h>
#include <stdint.h>

/* ----------------------------------------------------------
 * ส่วนที่ 1: ชนิดข้อมูลแบบ embedded (ทบทวนจากบท 1)
 * ---------------------------------------------------------- */
void section_1_types(void) {
    printf("== Section 1: types ==\n");
    printf("sizeof(uint8_t)  = %zu byte\n", sizeof(uint8_t));
    printf("sizeof(uint16_t) = %zu byte\n", sizeof(uint16_t));
    printf("sizeof(uint32_t) = %zu byte\n", sizeof(uint32_t));
    printf("sizeof(float)    = %zu byte\n", sizeof(float));
}

/* ----------------------------------------------------------
 * ส่วนที่ 2: Bitwise — ภาษาของ register
 * การ set/clear/toggle/check bit คือการทำงานกับ register ของ MCU จริง
 * (เทียบกับ DDRB/PORTB ที่เจอในบท 2)
 * ---------------------------------------------------------- */
void section_2_bitwise(void) {
    printf("\n== Section 2: bitwise ==\n");
    uint8_t reg = 0x00;

    reg |= (1 << 3);        /* set bit 3  -> 0b00001000 */
    reg |= (1 << 5);        /* set bit 5  -> 0b00101000 */
    printf("reg after set   = 0x%02X\n", (unsigned int)reg);

    reg &= ~(1 << 3);       /* clear bit 3 — ล้างเฉพาะ bit ที่ต้องการ */
    printf("reg after clear  = 0x%02X\n", (unsigned int)reg);

    reg ^= (1 << 5);        /* toggle bit 5 — XOR กับ 1 ที่ตำแหน่งนั้น */
    printf("reg after toggle = 0x%02X\n", (unsigned int)reg);

    if (reg & (1 << 3)) {   /* check bit 3 */
        printf("bit 3 = 1\n");
    } else {
        printf("bit 3 = 0\n");
    }
    /* แบบฝึกหัด 2.1: เขียน uint8_t set_bit(uint8_t r, uint8_t n) */
    /* แบบฝึกหัด 2.2: เขียน clear_bit() */
    /* แบบฝึกหัด 2.3: เขียน toggle_bit() และ is_bit_set() */
}

/* ----------------------------------------------------------
 * ส่วนที่ 3: Pointer — ทางเข้าสู่ address ของ register
 * driver บน MCU เริ่มจากการชี้ pointer ไปที่ address ของ peripheral
 * ----------------------------------------------------------
 * บน PC: ใช้ตัวแปรธรรมดาเป็น "register เสมือน" เพื่อสำรองการชี้ pointer
 * บน MCU จริง: ต้องเปิด datasheet ดู address ของ peripheral แล้วชี้ไปที่ address นั้น
 * (ตัวอย่าง ATmega328P จาก datasheet: DDRB=0x24, PORTB=0x25, PINB=0x23)
 * ---------------------------------------------------------- */
void section_3_pointers(void) {
    printf("\n== Section 3: pointers ==\n");
    uint32_t value = 0xDEADBEEF;
    uint32_t *ptr = &value;

    printf("value          = 0x%08X\n", (unsigned int)value);
    printf("address        = %p\n", (void *)ptr);
    printf("*ptr           = 0x%08X\n", (unsigned int)*ptr);

    /* Register เสมือนบน PC (สำหรับเรียน pointer ก่อนลงบอร์ดจริง)
     * บน PC ห้ามชี้ไปที่ address จริงของ hardware เพราะไม่ใช่ address ของเรา
     * ดังนั้นใช้ตัวแปรธรรมดาแทน register เพื่อฝึก concept ก่อน */
    volatile uint32_t simulated_register = 0x00000000;
    volatile uint32_t *reg_ptr = &simulated_register;
    *reg_ptr |= (1 << 5);   /* ตั้งบิต 5 ของ register เสมือน — เหมือนเขียน DDRB ของ AVR */
    printf("simulated_register = 0x%08X (หลัง set บิต 5)\n", (unsigned int)simulated_register);

    /* บน MCU จริง (ตัวอย่าง ATmega328P จาก datasheet):
     *   volatile uint8_t *ddrb = (volatile uint8_t *)0x24UL;  /* DDRB address */
     *   volatile uint8_t *portb = (volatile uint8_t *)0x25UL; /* PORTB address */
     *   *ddrb |= (1 << 5);   /* ตั้ง PB5 เป็น output — ต้องดู datasheet ของชิปที่ใช้จริง */
     * (ไม่ได้รันบน PC เพราะ 0x24/0x25 คือ address ของ AVR ไม่ใช่ PC) */
    (void)reg_ptr;

    /* แบบฝึกหัด 3.1: เขียน swap() ที่รับ pointer สองตัวแล้วสลับค่า */
}

/* ----------------------------------------------------------
 * ส่วนที่ 4: struct — โครงสร้างข้อมูล/config ที่ใช้ทั่วไปใน driver
 * ---------------------------------------------------------- */
typedef struct {
    uint8_t  id;
    uint8_t  gain;
    uint16_t raw;
} sensor_reading_t;

void section_4_struct(void) {
    printf("\n== Section 4: struct ==\n");
    sensor_reading_t readings[3];
    uint8_t i;

    for (i = 0; i < 3; i++) {
        readings[i].id   = (uint8_t)(i + 1);
        readings[i].gain = (uint8_t)2;
        readings[i].raw  = (uint16_t)(100 * (i + 1));
    }
    for (i = 0; i < 3; i++) {
        printf("sensor %u: raw=%u scaled=%u\n",
               (unsigned int)readings[i].id,
               (unsigned int)readings[i].raw,
               (unsigned int)((uint16_t)(readings[i].raw * readings[i].gain)));
    }
    /* แบบฝึกหัด 4.1: เพิ่ม field float temp_c และเขียนค่าอุณหภูมิสมมติลงไป */
}

/* ----------------------------------------------------------
 * ส่วนที่ 5: volatile — ตัวแปรที่ "โลกภายนอก" เปลี่ยนค่า
 *
 * ตัวอย่างเชิงแนวคิด (conceptual — บน MCU จริงเท่านั้น รันบน PC ไม่ได้):
 *
 *   volatile uint8_t flag = 0;
 *
 *   ISR(TIMER1_COMPA_vect) {   // Interrupt Service Routine
 *       flag = 1;              // ฮาร์ดแวร์เรียกเอง เขียนค่าเบื้องหลังโปรแกรมหลัก
 *   }
 *
 *   int main(void) {
 *       while (flag == 0) { }   // รอจนกว่า interrupt เขียน flag
 *   }
 *
 * ถ้าไม่มี volatile: compiler เห็นว่า main ไม่เคยแก้ flag เลย
 * จึงอ่านค่าครั้งเดียวแล้วตัดการอ่านซ้ำทิ้ง (optimization) -> ลูปค้างตลอดกาล
 * มี volatile: compiler ต้องอ่านค่าจากหน่วยความจำใหม่ทุกรอบ
 *
 * สำคัญ — volatile ไม่ใช่เครื่องมือกันแข่งขัน (thread synchronization):
 *   volatile แปลว่า "อ่านค่าใหม่" เท่านั้น การอ่าน-แก้-เขียน เช่น flag++
 *   ระหว่าง ISR กับ main ยังเกิด race condition ได้ (ต้องปิด interrupt
 *   ชั่วคราว หรือใช้ atomic operation แทน)
 * ---------------------------------------------------------- */
volatile uint8_t hw_flag = 0;

void section_5_volatile(void) {
    printf("\n== Section 5: volatile ==\n");
    hw_flag = 1;   /* บน PC เรา set เองเพื่อให้ตัวอย่างเดินหน้าได้
                      บน MCU จริง บรรทัดนี้คือ ISR เป็นคนเขียน */
    if (hw_flag == 1) {
        printf("อ่านค่า flag ล่าสุด = 1 (compiler อ่านใหม่ทุกครั้งเพราะ volatile)\n");
    }
    printf("จำไว้: volatile != atomic — flag++ ใน ISR ยัง race ได้\n");
}

int main(void) {
    section_1_types();
    section_2_bitwise();
    section_3_pointers();
    section_4_struct();
    section_5_volatile();
    return 0;
}
