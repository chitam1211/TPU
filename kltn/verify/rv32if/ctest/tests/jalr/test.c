/* =============================================================================
 * Test C lenh : jalr
 * Nhom lenh   : RV32I nhay gian tiep (I-type)
 * Cu phap     : jalr rd, imm(rs1)
 * Ngu nghia   : rd = pc + 4; pc = (rs1 + sext(imm)) & ~1
 * Danh sach case (5 case, 10 diem kiem tra):
 *   01 [normal] dich = rs1 + imm voi imm 0, 12, -16, 2047, -2048; link - pc(auipc) = 8
 *   02 [edge  ] dich le (rs1 + imm co bit 0 = 1): bit 0 bi xoa
 *   03 [edge  ] rd = rs1: dich tinh tu rs1 CU
 *   04 [edge  ] jalr x0 (ret): khong ghi link
 *   05 [edge  ] rs1 vua tinh o lenh truoc (forwarding vao dich nhay)
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi trong
 * expect.json, so sanh bang verify/rv32if/ctest/tools/run_rv32if_ctests.py.
 * FILE SINH TU DONG boi verify/rv32if/ctest/tools/gen_rv32if_ctests.py - sua o generator.
 * ============================================================================= */
#include <stdint.h>

uint32_t ct_out[11] __attribute__((aligned(16)));



int main(void)
{
    /* ---- CASE 01 [normal] dich = rs1 + imm voi imm 0, 12, -16, 2047, -2048; link - pc(auipc) = 8 ---- */
    { uint32_t r; __asm__ volatile("la t1,1f+0\n\tauipc t0,0\n\tjalr %0,0(t1)\n\tli t0,0\n1:\tsub %0,%0,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[1] = r; }
    { uint32_t r; __asm__ volatile("la t1,1f-12\n\tauipc t0,0\n\tjalr %0,12(t1)\n\tli t0,0\n1:\tsub %0,%0,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[2] = r; }
    { uint32_t r; __asm__ volatile("la t1,1f+16\n\tauipc t0,0\n\tjalr %0,-16(t1)\n\tli t0,0\n1:\tsub %0,%0,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[3] = r; }
    { uint32_t r; __asm__ volatile("la t1,1f-2047\n\tauipc t0,0\n\tjalr %0,2047(t1)\n\tli t0,0\n1:\tsub %0,%0,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[4] = r; }
    { uint32_t r; __asm__ volatile("la t1,1f+2048\n\tauipc t0,0\n\tjalr %0,-2048(t1)\n\tli t0,0\n1:\tsub %0,%0,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[5] = r; }
    ct_out[0] = 1;

    /* ---- CASE 02 [edge] dich le (rs1 + imm co bit 0 = 1): bit 0 bi xoa ---- */
    { uint32_t r; __asm__ volatile("la t1,1f\n\taddi t1,t1,1\n\tauipc t0,0\n\tjalr %0,0(t1)\n\tli t0,0\n1:\tsub %0,%0,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[6] = r; }
    { uint32_t r; __asm__ volatile("la t1,1f\n\tauipc t0,0\n\tjalr %0,1(t1)\n\tli t0,0\n1:\tsub %0,%0,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[7] = r; }
    ct_out[0] = 2;

    /* ---- CASE 03 [edge] rd = rs1: dich tinh tu rs1 CU ---- */
    { uint32_t r; __asm__ volatile("la t1,1f\n\tauipc t0,0\n\tjalr t1,0(t1)\n\tli t0,0\n1:\tsub %0,t1,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[8] = r; }
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] jalr x0 (ret): khong ghi link ---- */
    { uint32_t r; __asm__ volatile("li %0,5\n\tla t1,1f\n\tjalr zero,0(t1)\n\tli %0,0\n1:" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[9] = r; }
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] rs1 vua tinh o lenh truoc (forwarding vao dich nhay) ---- */
    { uint32_t r; __asm__ volatile("auipc t0,0\n\taddi t1,t0,16\n\tjalr %0,0(t1)\n\tli t0,0\n\tsub %0,%0,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[10] = r; }
    ct_out[0] = 5;
    return 0;
}
