/* =============================================================================
 * Test C lenh : lbu
 * Nhom lenh   : RV32I nap tu bo nho
 * Cu phap     : lbu rd, imm(rs1)
 * Ngu nghia   : rd = zext(mem[rs1 + sext(imm)], 1 byte)
 * Danh sach case (4 case, 36 diem kiem tra):
 *   01 [normal] moi vi tri 1 byte trong 32 byte mau (bit dau 0/1 o moi byte), imm thay doi (ca 2047, -2048)
 *   02 [edge  ] rd = x0: khong ghi
 *   03 [edge  ] dung ket qua ngay lenh sau (load-use: stall + forwarding)
 *   04 [edge  ] rs1 = rd (ghi de chinh thanh ghi dia chi)
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi trong
 * expect.json, so sanh bang verify/rv32if/ctest/tools/run_rv32if_ctests.py.
 * FILE SINH TU DONG boi verify/rv32if/ctest/tools/gen_rv32if_ctests.py - sua o generator.
 * ============================================================================= */
#include <stdint.h>

uint32_t ct_out[37] __attribute__((aligned(16)));
static const uint32_t ld_buf[8] __attribute__((aligned(16))) = {0x80FF7F01u, 0x7FFF8000u, 0x12345678u, 0xFEDCBA98u, 0x00000000u, 0xFFFFFFFFu, 0x8000007Fu, 0x01800180u};


int main(void)
{
    /* ---- CASE 01 [normal] moi vi tri 1 byte trong 32 byte mau (bit dau 0/1 o moi byte), imm thay doi (ca 2047, -2048) ---- */
    { uint32_t r; __asm__ volatile("lbu %0,0(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 0 - (0)) : "t0", "t1", "memory"); ct_out[1] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,1(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 1 - (1)) : "t0", "t1", "memory"); ct_out[2] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,-1(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 2 - (-1)) : "t0", "t1", "memory"); ct_out[3] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,2(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 3 - (2)) : "t0", "t1", "memory"); ct_out[4] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,-2(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 4 - (-2)) : "t0", "t1", "memory"); ct_out[5] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,3(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 5 - (3)) : "t0", "t1", "memory"); ct_out[6] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,5(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 6 - (5)) : "t0", "t1", "memory"); ct_out[7] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,-6(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 7 - (-6)) : "t0", "t1", "memory"); ct_out[8] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,2047(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 8 - (2047)) : "t0", "t1", "memory"); ct_out[9] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,-2048(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 9 - (-2048)) : "t0", "t1", "memory"); ct_out[10] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,100(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 10 - (100)) : "t0", "t1", "memory"); ct_out[11] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,-100(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 11 - (-100)) : "t0", "t1", "memory"); ct_out[12] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,0(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 12 - (0)) : "t0", "t1", "memory"); ct_out[13] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,1(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 13 - (1)) : "t0", "t1", "memory"); ct_out[14] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,-1(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 14 - (-1)) : "t0", "t1", "memory"); ct_out[15] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,2(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 15 - (2)) : "t0", "t1", "memory"); ct_out[16] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,-2(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 16 - (-2)) : "t0", "t1", "memory"); ct_out[17] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,3(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 17 - (3)) : "t0", "t1", "memory"); ct_out[18] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,5(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 18 - (5)) : "t0", "t1", "memory"); ct_out[19] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,-6(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 19 - (-6)) : "t0", "t1", "memory"); ct_out[20] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,2047(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 20 - (2047)) : "t0", "t1", "memory"); ct_out[21] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,-2048(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 21 - (-2048)) : "t0", "t1", "memory"); ct_out[22] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,100(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 22 - (100)) : "t0", "t1", "memory"); ct_out[23] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,-100(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 23 - (-100)) : "t0", "t1", "memory"); ct_out[24] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,0(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 24 - (0)) : "t0", "t1", "memory"); ct_out[25] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,1(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 25 - (1)) : "t0", "t1", "memory"); ct_out[26] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,-1(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 26 - (-1)) : "t0", "t1", "memory"); ct_out[27] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,2(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 27 - (2)) : "t0", "t1", "memory"); ct_out[28] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,-2(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 28 - (-2)) : "t0", "t1", "memory"); ct_out[29] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,3(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 29 - (3)) : "t0", "t1", "memory"); ct_out[30] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,5(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 30 - (5)) : "t0", "t1", "memory"); ct_out[31] = r; }
    { uint32_t r; __asm__ volatile("lbu %0,-6(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 31 - (-6)) : "t0", "t1", "memory"); ct_out[32] = r; }
    ct_out[0] = 1;

    /* ---- CASE 02 [edge] rd = x0: khong ghi ---- */
    { uint32_t r; __asm__ volatile("lbu zero,0(%1)\n\tmv %0,zero" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf) : "t0", "t1", "memory"); ct_out[33] = r; }
    ct_out[0] = 2;

    /* ---- CASE 03 [edge] dung ket qua ngay lenh sau (load-use: stall + forwarding) ---- */
    { uint32_t r; __asm__ volatile("lbu t0,0(%1)\n\taddi %0,t0,1" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf) : "t0", "t1", "memory"); ct_out[34] = r; }
    { uint32_t r; __asm__ volatile("lbu t0,1(%1)\n\tadd %0,t0,t0" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf) : "t0", "t1", "memory"); ct_out[35] = r; }
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] rs1 = rd (ghi de chinh thanh ghi dia chi) ---- */
    { uint32_t r; __asm__ volatile("mv t0,%1\n\tlbu t0,4(t0)\n\tmv %0,t0" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf) : "t0", "t1", "memory"); ct_out[36] = r; }
    ct_out[0] = 4;
    return 0;
}
