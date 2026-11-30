/* =============================================================================
 * Test C lenh : fsw
 * Nhom lenh   : RV32F ghi so thuc
 * Cu phap     : fsw fs2, imm(rs1)
 * Ngu nghia   : mem[rs1 + sext(imm)] = fs2 (32 bit, giu NaN payload)
 * Danh sach case (2 case, 25 diem kiem tra):
 *   01 [normal] 6 gia tri (NaN payload, sNaN, -0, subnormal) vao 4 vi tri, nen 0xA5: chi word dich doi
 *   02 [edge  ] fsw roi lw ngay (cung dia chi)
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi trong
 * expect.json, so sanh bang verify/rv32if/ctest/tools/run_rv32if_ctests.py.
 * FILE SINH TU DONG boi verify/rv32if/ctest/tools/gen_rv32if_ctests.py - sua o generator.
 * ============================================================================= */
#include <stdint.h>

uint32_t ct_out[26] __attribute__((aligned(16)));
static volatile uint32_t st_buf[4] __attribute__((aligned(16)));


int main(void)
{
    /* ---- CASE 01 [normal] 6 gia tri (NaN payload, sNaN, -0, subnormal) vao 4 vi tri, nen 0xA5: chi word dich doi ---- */
    for (int i = 0; i < 4; i++) st_buf[i] = 0xA5A5A5A5u;
    __asm__ volatile("fmv.w.x ft0,%0\n\tfsw ft0,0(%1)" :: "r"(0x7FC00000u), "r"((uint32_t)(uintptr_t)st_buf + 0 - (0)) : "ft0", "memory");
    for (int i = 0; i < 4; i++) ct_out[1 + i] = st_buf[i];
    for (int i = 0; i < 4; i++) st_buf[i] = 0xA5A5A5A5u;
    __asm__ volatile("fmv.w.x ft0,%0\n\tfsw ft0,4(%1)" :: "r"(0x7F800001u), "r"((uint32_t)(uintptr_t)st_buf + 4 - (4)) : "ft0", "memory");
    for (int i = 0; i < 4; i++) ct_out[5 + i] = st_buf[i];
    for (int i = 0; i < 4; i++) st_buf[i] = 0xA5A5A5A5u;
    __asm__ volatile("fmv.w.x ft0,%0\n\tfsw ft0,-4(%1)" :: "r"(0xFFC12345u), "r"((uint32_t)(uintptr_t)st_buf + 8 - (-4)) : "ft0", "memory");
    for (int i = 0; i < 4; i++) ct_out[9 + i] = st_buf[i];
    for (int i = 0; i < 4; i++) st_buf[i] = 0xA5A5A5A5u;
    __asm__ volatile("fmv.w.x ft0,%0\n\tfsw ft0,2044(%1)" :: "r"(0x80000000u), "r"((uint32_t)(uintptr_t)st_buf + 12 - (2044)) : "ft0", "memory");
    for (int i = 0; i < 4; i++) ct_out[13 + i] = st_buf[i];
    for (int i = 0; i < 4; i++) st_buf[i] = 0xA5A5A5A5u;
    __asm__ volatile("fmv.w.x ft0,%0\n\tfsw ft0,-2048(%1)" :: "r"(0x00000001u), "r"((uint32_t)(uintptr_t)st_buf + 0 - (-2048)) : "ft0", "memory");
    for (int i = 0; i < 4; i++) ct_out[17 + i] = st_buf[i];
    for (int i = 0; i < 4; i++) st_buf[i] = 0xA5A5A5A5u;
    __asm__ volatile("fmv.w.x ft0,%0\n\tfsw ft0,12(%1)" :: "r"(0x3F800000u), "r"((uint32_t)(uintptr_t)st_buf + 4 - (12)) : "ft0", "memory");
    for (int i = 0; i < 4; i++) ct_out[21 + i] = st_buf[i];
    ct_out[0] = 1;

    /* ---- CASE 02 [edge] fsw roi lw ngay (cung dia chi) ---- */
    { uint32_t r; __asm__ volatile("fmv.w.x ft0,%1\n\tfsw ft0,0(%2)\n\tlw %0,0(%2)" : "=&r"(r) : "r"(0x7F800001u), "r"((uint32_t)(uintptr_t)st_buf) : "ft0", "memory"); ct_out[25] = r; }
    ct_out[0] = 2;
    return 0;
}
