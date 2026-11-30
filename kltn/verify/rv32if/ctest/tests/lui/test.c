/* =============================================================================
 * Test C lenh : lui
 * Nhom lenh   : RV32I hang so lon (U-type)
 * Cu phap     : lui rd, imm20
 * Ngu nghia   : rd = imm20 << 12
 * Danh sach case (3 case, 11 diem kiem tra):
 *   01 [normal] 8 gia tri imm20 (0, 1, bien dau 0x7FFFF/0x80000, 0xFFFFF, mau bit)
 *   02 [edge  ] lui roi addi am (cap lui/addi cua li): 0x12345FFF = lui 0x12346 + addi -1
 *   03 [edge  ] rd = x0
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi trong
 * expect.json, so sanh bang verify/rv32if/ctest/tools/run_rv32if_ctests.py.
 * FILE SINH TU DONG boi verify/rv32if/ctest/tools/gen_rv32if_ctests.py - sua o generator.
 * ============================================================================= */
#include <stdint.h>

uint32_t ct_out[12] __attribute__((aligned(16)));



int main(void)
{
    /* ---- CASE 01 [normal] 8 gia tri imm20 (0, 1, bien dau 0x7FFFF/0x80000, 0xFFFFF, mau bit) ---- */
    { uint32_t r; __asm__ volatile("lui %0,0x0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[1] = r; }
    { uint32_t r; __asm__ volatile("lui %0,0x1" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[2] = r; }
    { uint32_t r; __asm__ volatile("lui %0,0x7ffff" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[3] = r; }
    { uint32_t r; __asm__ volatile("lui %0,0x80000" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[4] = r; }
    { uint32_t r; __asm__ volatile("lui %0,0xfffff" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[5] = r; }
    { uint32_t r; __asm__ volatile("lui %0,0x12345" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[6] = r; }
    { uint32_t r; __asm__ volatile("lui %0,0xabcde" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[7] = r; }
    { uint32_t r; __asm__ volatile("lui %0,0x800" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[8] = r; }
    ct_out[0] = 1;

    /* ---- CASE 02 [edge] lui roi addi am (cap lui/addi cua li): 0x12345FFF = lui 0x12346 + addi -1 ---- */
    { uint32_t r; __asm__ volatile("lui %0,0x12346\n\taddi %0,%0,-1" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[9] = r; }
    { uint32_t r; __asm__ volatile("lui %0,0x80000\n\taddi %0,%0,-2048" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[10] = r; }
    ct_out[0] = 2;

    /* ---- CASE 03 [edge] rd = x0 ---- */
    { uint32_t r; __asm__ volatile("lui zero,0x12345\n\tmv %0,zero" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[11] = r; }
    ct_out[0] = 3;
    return 0;
}
