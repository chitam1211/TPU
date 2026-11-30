/* =============================================================================
 * Test C lenh : sb
 * Nhom lenh   : RV32I ghi bo nho
 * Cu phap     : sb rs2, imm(rs1)
 * Ngu nghia   : mem[rs1 + sext(imm)] = rs2[7:0]; cac byte khac khong doi
 * Danh sach case (2 case, 67 diem kiem tra):
 *   01 [normal] ghi vao moi vi tri trong 16 byte (nen 0xA5), kiem tra ca 16 byte: dung byte, khong lan sang byte khac
 *   02 [edge  ] ghi roi doc ngay (lw sau store cung dia chi), 2 store lien tiep chong nhau, ghi x0
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi trong
 * expect.json, so sanh bang verify/rv32if/ctest/tools/run_rv32if_ctests.py.
 * FILE SINH TU DONG boi verify/rv32if/ctest/tools/gen_rv32if_ctests.py - sua o generator.
 * ============================================================================= */
#include <stdint.h>

uint32_t ct_out[68] __attribute__((aligned(16)));
static volatile uint32_t st_buf[4] __attribute__((aligned(16)));

static void __attribute__((noinline)) st_fill(void)
{
    for (int i = 0; i < 4; i++) st_buf[i] = 0xA5A5A5A5u;
}
static void __attribute__((noinline)) st_dump(uint32_t *o)
{
    for (int i = 0; i < 4; i++) o[i] = st_buf[i];
}

int main(void)
{
    /* ---- CASE 01 [normal] ghi vao moi vi tri trong 16 byte (nen 0xA5), kiem tra ca 16 byte: dung byte, khong lan sang byte khac ---- */
    st_fill();
    __asm__ volatile("sb %0,0(%1)" :: "r"(0x8C7B6A59u), "r"((uint32_t)(uintptr_t)st_buf + 0 - (0)) : "memory");
    st_dump(&ct_out[1]);
    st_fill();
    __asm__ volatile("sb %0,1(%1)" :: "r"(0x01234567u), "r"((uint32_t)(uintptr_t)st_buf + 1 - (1)) : "memory");
    st_dump(&ct_out[5]);
    st_fill();
    __asm__ volatile("sb %0,-1(%1)" :: "r"(0xFFFFFFFFu), "r"((uint32_t)(uintptr_t)st_buf + 2 - (-1)) : "memory");
    st_dump(&ct_out[9]);
    st_fill();
    __asm__ volatile("sb %0,2(%1)" :: "r"(0x00000000u), "r"((uint32_t)(uintptr_t)st_buf + 3 - (2)) : "memory");
    st_dump(&ct_out[13]);
    st_fill();
    __asm__ volatile("sb %0,-3(%1)" :: "r"(0x7FFF8001u), "r"((uint32_t)(uintptr_t)st_buf + 4 - (-3)) : "memory");
    st_dump(&ct_out[17]);
    st_fill();
    __asm__ volatile("sb %0,2047(%1)" :: "r"(0xDEADBEEFu), "r"((uint32_t)(uintptr_t)st_buf + 5 - (2047)) : "memory");
    st_dump(&ct_out[21]);
    st_fill();
    __asm__ volatile("sb %0,-2048(%1)" :: "r"(0x00000080u), "r"((uint32_t)(uintptr_t)st_buf + 6 - (-2048)) : "memory");
    st_dump(&ct_out[25]);
    st_fill();
    __asm__ volatile("sb %0,7(%1)" :: "r"(0xA55A5AA5u), "r"((uint32_t)(uintptr_t)st_buf + 7 - (7)) : "memory");
    st_dump(&ct_out[29]);
    st_fill();
    __asm__ volatile("sb %0,0(%1)" :: "r"(0x8C7B6A59u), "r"((uint32_t)(uintptr_t)st_buf + 8 - (0)) : "memory");
    st_dump(&ct_out[33]);
    st_fill();
    __asm__ volatile("sb %0,1(%1)" :: "r"(0x01234567u), "r"((uint32_t)(uintptr_t)st_buf + 9 - (1)) : "memory");
    st_dump(&ct_out[37]);
    st_fill();
    __asm__ volatile("sb %0,-1(%1)" :: "r"(0xFFFFFFFFu), "r"((uint32_t)(uintptr_t)st_buf + 10 - (-1)) : "memory");
    st_dump(&ct_out[41]);
    st_fill();
    __asm__ volatile("sb %0,2(%1)" :: "r"(0x00000000u), "r"((uint32_t)(uintptr_t)st_buf + 11 - (2)) : "memory");
    st_dump(&ct_out[45]);
    st_fill();
    __asm__ volatile("sb %0,-3(%1)" :: "r"(0x7FFF8001u), "r"((uint32_t)(uintptr_t)st_buf + 12 - (-3)) : "memory");
    st_dump(&ct_out[49]);
    st_fill();
    __asm__ volatile("sb %0,2047(%1)" :: "r"(0xDEADBEEFu), "r"((uint32_t)(uintptr_t)st_buf + 13 - (2047)) : "memory");
    st_dump(&ct_out[53]);
    st_fill();
    __asm__ volatile("sb %0,-2048(%1)" :: "r"(0x00000080u), "r"((uint32_t)(uintptr_t)st_buf + 14 - (-2048)) : "memory");
    st_dump(&ct_out[57]);
    st_fill();
    __asm__ volatile("sb %0,7(%1)" :: "r"(0xA55A5AA5u), "r"((uint32_t)(uintptr_t)st_buf + 15 - (7)) : "memory");
    st_dump(&ct_out[61]);
    ct_out[0] = 1;

    /* ---- CASE 02 [edge] ghi roi doc ngay (lw sau store cung dia chi), 2 store lien tiep chong nhau, ghi x0 ---- */
    st_fill();
    { uint32_t r; __asm__ volatile("sb %1,0(%2)\n\tlw %0,0(%2)" : "=&r"(r) : "r"(0x8C7B6A59u), "r"((uint32_t)(uintptr_t)st_buf) : "memory"); ct_out[65] = r; }
    { uint32_t r; __asm__ volatile("sb %1,4(%2)\n\tsb %1,5(%2)\n\tlw %0,4(%2)" : "=&r"(r) : "r"(0x00000011u), "r"((uint32_t)(uintptr_t)st_buf) : "memory"); ct_out[66] = r; }
    { uint32_t r; __asm__ volatile("sb zero,8(%1)\n\tlw %0,8(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)st_buf) : "memory"); ct_out[67] = r; }
    ct_out[0] = 2;
    return 0;
}
