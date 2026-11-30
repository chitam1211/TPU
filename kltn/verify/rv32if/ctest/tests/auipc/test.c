/* =============================================================================
 * Test C lenh : auipc
 * Nhom lenh   : RV32I cong PC (U-type)
 * Cu phap     : auipc rd, imm20
 * Ngu nghia   : rd = pc + (imm20 << 12)
 * Danh sach case (2 case, 9 diem kiem tra):
 *   01 [normal] auipc rd, imm roi auipc t0, 0 o lenh ke tiep: rd - t0 = (imm << 12) - 4
 *   02 [edge  ] auipc 0 hai lan cach nhau 3 lenh: hieu = 12
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi trong
 * expect.json, so sanh bang verify/rv32if/ctest/tools/run_rv32if_ctests.py.
 * FILE SINH TU DONG boi verify/rv32if/ctest/tools/gen_rv32if_ctests.py - sua o generator.
 * ============================================================================= */
#include <stdint.h>

uint32_t ct_out[10] __attribute__((aligned(16)));



int main(void)
{
    /* ---- CASE 01 [normal] auipc rd, imm roi auipc t0, 0 o lenh ke tiep: rd - t0 = (imm << 12) - 4 ---- */
    { uint32_t r; __asm__ volatile("auipc %0,0x0\n\tauipc t0,0\n\tsub %0,%0,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[1] = r; }
    { uint32_t r; __asm__ volatile("auipc %0,0x1\n\tauipc t0,0\n\tsub %0,%0,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[2] = r; }
    { uint32_t r; __asm__ volatile("auipc %0,0x7ffff\n\tauipc t0,0\n\tsub %0,%0,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[3] = r; }
    { uint32_t r; __asm__ volatile("auipc %0,0x80000\n\tauipc t0,0\n\tsub %0,%0,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[4] = r; }
    { uint32_t r; __asm__ volatile("auipc %0,0xfffff\n\tauipc t0,0\n\tsub %0,%0,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[5] = r; }
    { uint32_t r; __asm__ volatile("auipc %0,0x12345\n\tauipc t0,0\n\tsub %0,%0,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[6] = r; }
    { uint32_t r; __asm__ volatile("auipc %0,0xabcde\n\tauipc t0,0\n\tsub %0,%0,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[7] = r; }
    { uint32_t r; __asm__ volatile("auipc %0,0x800\n\tauipc t0,0\n\tsub %0,%0,t0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[8] = r; }
    ct_out[0] = 1;

    /* ---- CASE 02 [edge] auipc 0 hai lan cach nhau 3 lenh: hieu = 12 ---- */
    { uint32_t r; __asm__ volatile("auipc %0,0\n\tnop\n\tnop\n\tauipc t0,0\n\tsub %0,t0,%0" : "=&r"(r) :  : "t0", "t1", "memory"); ct_out[9] = r; }
    ct_out[0] = 2;
    return 0;
}
