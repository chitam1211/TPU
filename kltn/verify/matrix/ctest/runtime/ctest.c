/* ctest.c - runtime dung chung cho test C. FILE SINH TU DONG boi tools/gen_ctests.py. */
#include "ctest.h"

void ct_tile444(void)
{
    __asm__ volatile(".word 0x2002002b\n\t.word 0x3002002b\n\t.word 0x1002002b" ::: "memory");  /* msettilemi 4, msettileni 4, msettileki 4 */
}

void ct_set(int reg, const uint32_t *src)
{
    ct_tile444();                       /* goi ham truoc khi gan t0/t1 (ham co the ghi de) */
    register uint32_t a_ asm("t0") = (uint32_t)src;
    register uint32_t b_ asm("t1") = 16;
    switch (reg) {
    case 0: __asm__ volatile(".word 0x0462882b" :: "r"(a_), "r"(b_) : "memory"); break;  /* mlae32 tr0, (t0), t1 */
    case 1: __asm__ volatile(".word 0x046288ab" :: "r"(a_), "r"(b_) : "memory"); break;  /* mlae32 tr1, (t0), t1 */
    case 2: __asm__ volatile(".word 0x0462892b" :: "r"(a_), "r"(b_) : "memory"); break;  /* mlae32 tr2, (t0), t1 */
    case 3: __asm__ volatile(".word 0x046289ab" :: "r"(a_), "r"(b_) : "memory"); break;  /* mlae32 tr3, (t0), t1 */
    case 4: __asm__ volatile(".word 0x24628a2b" :: "r"(a_), "r"(b_) : "memory"); break;  /* mlce32 acc0, (t0), t1 */
    case 5: __asm__ volatile(".word 0x24628aab" :: "r"(a_), "r"(b_) : "memory"); break;  /* mlce32 acc1, (t0), t1 */
    case 6: __asm__ volatile(".word 0x24628b2b" :: "r"(a_), "r"(b_) : "memory"); break;  /* mlce32 acc2, (t0), t1 */
    case 7: __asm__ volatile(".word 0x24628bab" :: "r"(a_), "r"(b_) : "memory"); break;  /* mlce32 acc3, (t0), t1 */
    default: break;
    }
}

void ct_dump(uint32_t *dst)
{
    ct_tile444();
    register uint32_t b_ asm("t1") = 16;
    { register uint32_t a_ asm("t0") = (uint32_t)(dst + 0);
      __asm__ volatile(".word 0x0662882b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae32 tr0, (t0), t1 */
    { register uint32_t a_ asm("t0") = (uint32_t)(dst + 16);
      __asm__ volatile(".word 0x066288ab" :: "r"(a_), "r"(b_) : "memory"); }  /* msae32 tr1, (t0), t1 */
    { register uint32_t a_ asm("t0") = (uint32_t)(dst + 32);
      __asm__ volatile(".word 0x0662892b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae32 tr2, (t0), t1 */
    { register uint32_t a_ asm("t0") = (uint32_t)(dst + 48);
      __asm__ volatile(".word 0x066289ab" :: "r"(a_), "r"(b_) : "memory"); }  /* msae32 tr3, (t0), t1 */
    { register uint32_t a_ asm("t0") = (uint32_t)(dst + 64);
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 */
    { register uint32_t a_ asm("t0") = (uint32_t)(dst + 80);
      __asm__ volatile(".word 0x26628aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc1, (t0), t1 */
    { register uint32_t a_ asm("t0") = (uint32_t)(dst + 96);
      __asm__ volatile(".word 0x26628b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc2, (t0), t1 */
    { register uint32_t a_ asm("t0") = (uint32_t)(dst + 112);
      __asm__ volatile(".word 0x26628bab" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc3, (t0), t1 */
}

void ct_fill(uint32_t *dst, uint32_t v, int n)
{
    for (int i = 0; i < n; i++)
        ((volatile uint32_t *)dst)[i] = v;
}
