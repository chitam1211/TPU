/* =============================================================================
 * Test C lenh : jal
 * Nhom lenh   : RV32I nhay vo dieu kien (J-type)
 * Cu phap     : jal rd, offset
 * Ngu nghia   : rd = pc + 4; pc = pc + offset
 * Danh sach case (5 case, 5 diem kiem tra):
 *   01 [normal] jal toi: link - pc(auipc truoc do) = 8, lenh bi nhay qua khong chay
 *   02 [normal] jal lui (offset am)
 *   03 [edge  ] offset lon +4004 byte (bit 11, 12 cua imm), 1000 lenh 'li t0,0' o giua
 *   04 [edge  ] jal x0 (j): khong ghi link
 *   05 [edge  ] dung link ngay sau jal (phu thuoc WB->EX)
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi trong
 * expect.json, so sanh bang verify/rv32if/ctest/tools/run_rv32if_ctests.py.
 * FILE SINH TU DONG boi verify/rv32if/ctest/tools/gen_rv32if_ctests.py - sua o generator.
 * ============================================================================= */
#include <stdint.h>

uint32_t ct_out[6] __attribute__((aligned(16)));



int main(void)
{
    /* ---- CASE 01 [normal] jal toi: link - pc(auipc truoc do) = 8, lenh bi nhay qua khong chay ---- */
    { uint32_t r; __asm__ volatile("auipc t0,0\n\tjal %0,1f\n\tli t0,0\n1:\tsub %0,%0,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[1] = r; }
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] jal lui (offset am) ---- */
    { uint32_t r; __asm__ volatile("auipc t0,0\n\tj 2f\n1:\tsub %0,%0,t0\n\tj 3f\n2:\tjal %0,1b\n3:" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[2] = r; }
    ct_out[0] = 2;

    /* ---- CASE 03 [edge] offset lon +4004 byte (bit 11, 12 cua imm), 1000 lenh 'li t0,0' o giua ---- */
    { uint32_t r; __asm__ volatile("auipc t0,0\n\tjal %0,1f\n\t.fill 1000,4,0x00000293\n1:\tsub %0,%0,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[3] = r; }
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] jal x0 (j): khong ghi link ---- */
    { uint32_t r; __asm__ volatile("li %0,7\n\tjal zero,1f\n\tli %0,0\n1:" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[4] = r; }
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] dung link ngay sau jal (phu thuoc WB->EX) ---- */
    { uint32_t r; __asm__ volatile("auipc t0,0\n\tjal t1,1f\n1:\tsub %0,t1,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[5] = r; }
    ct_out[0] = 5;
    return 0;
}
