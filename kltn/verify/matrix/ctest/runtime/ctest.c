/* ctest.c - runtime dung chung cho test C. FILE SINH TU DONG boi tools/gen_ctests.py. */
#include "ctest.h"

__asm__(".include \"matrix_insn.inc\"");          /* macro lenh ma tran (sw/matrix/asm/matrix_insn.inc) */

void ct_tile444(void)
{
    __asm__ volatile("msettilemi 4\n\tmsettileni 4\n\tmsettileki 4" ::: "memory");
}

void ct_set(int reg, const uint32_t *src)
{
    ct_tile444();                       /* goi ham truoc khi gan t0/t1 (ham co the ghi de) */
    register uint32_t a_ asm("t0") = (uint32_t)src;
    register uint32_t b_ asm("t1") = 16;
    switch (reg) {
    case 0: __asm__ volatile("mlae32 tr0, (t0), t1" :: "r"(a_), "r"(b_) : "memory"); break;
    case 1: __asm__ volatile("mlae32 tr1, (t0), t1" :: "r"(a_), "r"(b_) : "memory"); break;
    case 2: __asm__ volatile("mlae32 tr2, (t0), t1" :: "r"(a_), "r"(b_) : "memory"); break;
    case 3: __asm__ volatile("mlae32 tr3, (t0), t1" :: "r"(a_), "r"(b_) : "memory"); break;
    case 4: __asm__ volatile("mlce32 acc0, (t0), t1" :: "r"(a_), "r"(b_) : "memory"); break;
    case 5: __asm__ volatile("mlce32 acc1, (t0), t1" :: "r"(a_), "r"(b_) : "memory"); break;
    case 6: __asm__ volatile("mlce32 acc2, (t0), t1" :: "r"(a_), "r"(b_) : "memory"); break;
    case 7: __asm__ volatile("mlce32 acc3, (t0), t1" :: "r"(a_), "r"(b_) : "memory"); break;
    default: break;
    }
}

void ct_dump(uint32_t *dst)
{
    ct_tile444();
    register uint32_t b_ asm("t1") = 16;
    { register uint32_t a_ asm("t0") = (uint32_t)(dst + 0);
      __asm__ volatile("msae32 tr0, (t0), t1" :: "r"(a_), "r"(b_) : "memory"); }
    { register uint32_t a_ asm("t0") = (uint32_t)(dst + 16);
      __asm__ volatile("msae32 tr1, (t0), t1" :: "r"(a_), "r"(b_) : "memory"); }
    { register uint32_t a_ asm("t0") = (uint32_t)(dst + 32);
      __asm__ volatile("msae32 tr2, (t0), t1" :: "r"(a_), "r"(b_) : "memory"); }
    { register uint32_t a_ asm("t0") = (uint32_t)(dst + 48);
      __asm__ volatile("msae32 tr3, (t0), t1" :: "r"(a_), "r"(b_) : "memory"); }
    { register uint32_t a_ asm("t0") = (uint32_t)(dst + 64);
      __asm__ volatile("msce32 acc0, (t0), t1" :: "r"(a_), "r"(b_) : "memory"); }
    { register uint32_t a_ asm("t0") = (uint32_t)(dst + 80);
      __asm__ volatile("msce32 acc1, (t0), t1" :: "r"(a_), "r"(b_) : "memory"); }
    { register uint32_t a_ asm("t0") = (uint32_t)(dst + 96);
      __asm__ volatile("msce32 acc2, (t0), t1" :: "r"(a_), "r"(b_) : "memory"); }
    { register uint32_t a_ asm("t0") = (uint32_t)(dst + 112);
      __asm__ volatile("msce32 acc3, (t0), t1" :: "r"(a_), "r"(b_) : "memory"); }
}

void ct_fill(uint32_t *dst, uint32_t v, int n)
{
    for (int i = 0; i < n; i++)
        ((volatile uint32_t *)dst)[i] = v;
}
