/*
 * Lesson 01: โปรแกรมทำงานยังไง + ข้อมูลในหน่วยความจำ
 *
 * รันบน PC:   gcc lesson_01_intro.c -o intro && ./intro
 * หรือออนไลน์: https://www.onlinegdb.com (เลือกภาษา C)
 *
 * กฎของหลักสูตร: พิมพ์เองทีละส่วน อย่าก็อปทั้งก้อน
 * ก่อนรันแต่ละส่วน ให้ "ทำนาย" ผลลัพธ์ก่อนเสมอ (ดูคำว่า ทำนาย)
 */

#include <stdio.h>
#include <stdint.h>

/* พิมพ์เลขฐานสอง 8 หลัก โดยใช้เศษจากการหาร (ยังไม่ใช้ bitwise) */
void print_binary8(uint8_t v) {
    char buf[9];
    uint8_t t = v;
    int i;
    for (i = 7; i >= 0; i--) {
        buf[i] = (char)('0' + (t % 2));
        t = (uint8_t)(t / 2);
    }
    buf[8] = '\0';
    printf("%s", buf);
}

/* ส่วนที่ 1: ตัวแปรคือ "ช่องในหน่วยความจำที่มีป้ายชื่อ"
 * ทำนายก่อนรัน: address ของ a b c จะห่างกันกี่ byte? */
void section_1_variables(void) {
    uint8_t  a = 0x2A;        /* ช่องเดียว = 1 byte */
    uint16_t b = 0x1234;      /* 2 ช่อง */
    uint32_t c = 0xDEADBEEF;  /* 4 ช่อง */

    printf("== Section 1: ตัวแปร ขนาด และที่อยู่ ==\n");
    printf("a = %-6u  ขนาด %zu byte  อยู่ที่ %p\n", (unsigned int)a, sizeof a, (void *)&a);
    printf("b = %-6u  ขนาด %zu byte  อยู่ที่ %p\n", (unsigned int)b, sizeof b, (void *)&b);
    printf("c = %-6u  ขนาด %zu byte  อยู่ที่ %p\n", (unsigned int)c, sizeof c, (void *)&c);
}

/* ส่วนที่ 2: ฐานสิบ / ฐานสิบหก / ฐานสอง เป็นเลขชุดเดียวกัน
 * สังเกตว่า 1 หลัก hex ตรงกับ binary 4 หลักพอดี */
void section_2_bases(void) {
    uint8_t v;
    printf("\n== Section 2: dec / hex / bin (0-15) ==\n");
    for (v = 0; v <= 15; v++) {
        printf("%3u  =  0x%01X  =  0b", (unsigned int)v, (unsigned int)v);
        print_binary8(v);
        printf("\n");
    }
}

/* ส่วนที่ 3: integer overflow — ทำนายตารางนี้ก่อนรันทั้ง 10 บรรทัด! */
void section_3_overflow(void) {
    uint8_t x = 250;
    int i;
    printf("\n== Section 3: overflow (ทำนายก่อนรัน!) ==\n");
    for (i = 1; i <= 10; i++) {
        x = (uint8_t)(x + 1);
        printf("บวกครบ %2d ครั้ง  ->  x = %3u\n", i, (unsigned int)x);
    }
}

/* ส่วนที่ 4: signed vs unsigned overflow — แยกให้ชัด (C11)
 * ทำนายก่อนรัน: unsigned วนกลับได้แน่นอน สigned overflow คือ undefined behavior
 * การแปลงค่าเกินช่วงกลับเป็น signed เป็น implementation-defined ใน C11 (§6.3.1.3)
 */
void section_4_signed(void) {
    int8_t s = 127;
    uint8_t u = 255;
    printf("\n== Section 4: signed vs unsigned overflow ==\n");
    printf("s = %d (int8_t, เริ่มต้น 127 = 0x7F)\n", s);

    /* Unsigned wraparound: well-defined in C (mod 2^n) */
    u = (uint8_t)(u + 1);
    printf("uint8_t u = 255; u + 1 = %u\n", (unsigned int)u);
    printf("   → unsigned wraparound well-defined: 255+1 mod 256 = 0\n");

    /* Signed: s+1 promotes to int (128), converting 128 → int8_t is implementation-defined (C11) */
    s = (int8_t)(s + 1);
    printf("int8_t s = 127; s = (int8_t)(s + 1) = %d\n", (int)s);
    printf("   → การแปลงค่าเกินช่วง (128 → int8_t) implementation-defined ใน C11\n");
    printf("   → ส่วนใหญ่ใช้ two's complement ได้ -128 แต่ C11 ไม่รับประกัน (C23 กำหนด two's complement แล้ว)\n");
    printf("   → signed overflow ระหว่างคำนวณโดยไม่ cast (เช่น s = s + 1 โดยตรง) เป็น undefined behavior ใน C11\n");
}

int main(void) {
    section_1_variables();
    section_2_bases();
    section_3_overflow();
    section_4_signed();
    return 0;
}

/* แบบฝึกหัดท้ายไฟล์
 * 1. (Easy)    เพิ่มส่วนที่ 5: พิมพ์ตาราง hex ของเลข 200-215 แบบเดียวกับ section 2
 * 2. (Intermediate) แก้ section 3 ให้ x นับจาก 250 ถึง 260 ได้ค่าถูกต้อง
 *    (เปลี่ยนชนิดข้อมูลเป็น uint16_t แล้วเทียบผลกับของเดิม)
 * 3. (Advanced) เขียนฟังก์ชัน print_binary16(uint16_t v) เองโดยไม่ก็อปจาก print_binary8
 */
