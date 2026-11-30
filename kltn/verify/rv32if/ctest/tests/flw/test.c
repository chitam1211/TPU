/* =============================================================================
 * Test C lenh : flw
 * Nhom lenh   : RV32F nap so thuc
 * Cu phap     : flw fd, imm(rs1)
 * Ngu nghia   : fd = mem[rs1 + sext(imm)] (32 bit, giu NaN payload)
 * Danh sach case (2 case, 9 diem kiem tra):
 *   01 [normal] 8 word (NaN, sNaN, payload, -0, subnormal, ...) voi imm 0, +-4, 2044, -2048, ...
 *   02 [edge  ] dung ngay sau flw (fadd.s phu thuoc): 1.0 + 1.0 = 2.0
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi trong
 * expect.json, so sanh bang verify/rv32if/ctest/tools/run_rv32if_ctests.py.
 * FILE SINH TU DONG boi verify/rv32if/ctest/tools/gen_rv32if_ctests.py - sua o generator.
 * ============================================================================= */
#include <stdint.h>

uint32_t ct_out[10] __attribute__((aligned(16)));
static const uint32_t fl_buf[8] __attribute__((aligned(16))) = {0x7FC00000u, 0x7F800001u, 0xFFC12345u, 0x80000000u, 0x00000001u, 0x3F800000u, 0xFF7FFFFFu, 0x12345678u};


int main(void)
{
    /* ---- CASE 01 [normal] 8 word (NaN, sNaN, payload, -0, subnormal, ...) voi imm 0, +-4, 2044, -2048, ... ---- */
    { uint32_t r; __asm__ volatile("flw ft0,0(%1)\n\tfmv.x.w %0,ft0" : "=&r"(r) : "r"((uint32_t)(uintptr_t)fl_buf + 0 - (0)) : "ft0", "memory"); ct_out[1] = r; }
    { uint32_t r; __asm__ volatile("flw ft0,4(%1)\n\tfmv.x.w %0,ft0" : "=&r"(r) : "r"((uint32_t)(uintptr_t)fl_buf + 4 - (4)) : "ft0", "memory"); ct_out[2] = r; }
    { uint32_t r; __asm__ volatile("flw ft0,-4(%1)\n\tfmv.x.w %0,ft0" : "=&r"(r) : "r"((uint32_t)(uintptr_t)fl_buf + 8 - (-4)) : "ft0", "memory"); ct_out[3] = r; }
    { uint32_t r; __asm__ volatile("flw ft0,2044(%1)\n\tfmv.x.w %0,ft0" : "=&r"(r) : "r"((uint32_t)(uintptr_t)fl_buf + 12 - (2044)) : "ft0", "memory"); ct_out[4] = r; }
    { uint32_t r; __asm__ volatile("flw ft0,-2048(%1)\n\tfmv.x.w %0,ft0" : "=&r"(r) : "r"((uint32_t)(uintptr_t)fl_buf + 16 - (-2048)) : "ft0", "memory"); ct_out[5] = r; }
    { uint32_t r; __asm__ volatile("flw ft0,8(%1)\n\tfmv.x.w %0,ft0" : "=&r"(r) : "r"((uint32_t)(uintptr_t)fl_buf + 20 - (8)) : "ft0", "memory"); ct_out[6] = r; }
    { uint32_t r; __asm__ volatile("flw ft0,-8(%1)\n\tfmv.x.w %0,ft0" : "=&r"(r) : "r"((uint32_t)(uintptr_t)fl_buf + 24 - (-8)) : "ft0", "memory"); ct_out[7] = r; }
    { uint32_t r; __asm__ volatile("flw ft0,100(%1)\n\tfmv.x.w %0,ft0" : "=&r"(r) : "r"((uint32_t)(uintptr_t)fl_buf + 28 - (100)) : "ft0", "memory"); ct_out[8] = r; }
    ct_out[0] = 1;

    /* ---- CASE 02 [edge] dung ngay sau flw (fadd.s phu thuoc): 1.0 + 1.0 = 2.0 ---- */
    { uint32_t r; __asm__ volatile("flw ft0,20(%1)\n\tfadd.s ft1,ft0,ft0\n\tfmv.x.w %0,ft1" : "=&r"(r) : "r"((uint32_t)(uintptr_t)fl_buf) : "ft0", "ft1", "memory"); ct_out[9] = r; }
    ct_out[0] = 2;
    return 0;
}
