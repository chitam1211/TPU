/* =============================================================================
 * Test C lenh : lw
 * Nhom lenh   : RV32I nap tu bo nho
 * Cu phap     : lw rd, imm(rs1)
 * Ngu nghia   : rd = sext(mem[rs1 + sext(imm)], 4 byte)
 * Danh sach case (4 case, 12 diem kiem tra):
 *   01 [normal] moi vi tri 4 byte trong 32 byte mau (bit dau 0/1 o moi byte), imm thay doi (ca 2047, -2048)
 *   02 [edge  ] rd = x0: khong ghi
 *   03 [edge  ] dung ket qua ngay lenh sau (load-use: stall + forwarding)
 *   04 [edge  ] rs1 = rd (ghi de chinh thanh ghi dia chi)
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi trong
 * expect.json, so sanh bang verify/rv32if/ctest/tools/run_rv32if_ctests.py.
 * FILE SINH TU DONG boi verify/rv32if/ctest/tools/gen_rv32if_ctests.py - sua o generator.
 * ============================================================================= */
#include <stdint.h>

uint32_t ct_out[13] __attribute__((aligned(16)));
static const uint32_t ld_buf[8] __attribute__((aligned(16))) = {0x80FF7F01u, 0x7FFF8000u, 0x12345678u, 0xFEDCBA98u, 0x00000000u, 0xFFFFFFFFu, 0x8000007Fu, 0x01800180u};


int main(void)
{
    /* ---- CASE 01 [normal] moi vi tri 4 byte trong 32 byte mau (bit dau 0/1 o moi byte), imm thay doi (ca 2047, -2048) ---- */
    { uint32_t r; __asm__ volatile("lw %0,0(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 0 - (0)) : "t0", "t1", "memory"); ct_out[1] = r; }
    { uint32_t r; __asm__ volatile("lw %0,1(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 4 - (1)) : "t0", "t1", "memory"); ct_out[2] = r; }
    { uint32_t r; __asm__ volatile("lw %0,-1(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 8 - (-1)) : "t0", "t1", "memory"); ct_out[3] = r; }
    { uint32_t r; __asm__ volatile("lw %0,2(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 12 - (2)) : "t0", "t1", "memory"); ct_out[4] = r; }
    { uint32_t r; __asm__ volatile("lw %0,-2(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 16 - (-2)) : "t0", "t1", "memory"); ct_out[5] = r; }
    { uint32_t r; __asm__ volatile("lw %0,3(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 20 - (3)) : "t0", "t1", "memory"); ct_out[6] = r; }
    { uint32_t r; __asm__ volatile("lw %0,5(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 24 - (5)) : "t0", "t1", "memory"); ct_out[7] = r; }
    { uint32_t r; __asm__ volatile("lw %0,-6(%1)" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf + 28 - (-6)) : "t0", "t1", "memory"); ct_out[8] = r; }
    ct_out[0] = 1;

    /* ---- CASE 02 [edge] rd = x0: khong ghi ---- */
    { uint32_t r; __asm__ volatile("lw zero,0(%1)\n\tmv %0,zero" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf) : "t0", "t1", "memory"); ct_out[9] = r; }
    ct_out[0] = 2;

    /* ---- CASE 03 [edge] dung ket qua ngay lenh sau (load-use: stall + forwarding) ---- */
    { uint32_t r; __asm__ volatile("lw t0,0(%1)\n\taddi %0,t0,1" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf) : "t0", "t1", "memory"); ct_out[10] = r; }
    { uint32_t r; __asm__ volatile("lw t0,4(%1)\n\tadd %0,t0,t0" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf) : "t0", "t1", "memory"); ct_out[11] = r; }
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] rs1 = rd (ghi de chinh thanh ghi dia chi) ---- */
    { uint32_t r; __asm__ volatile("mv t0,%1\n\tlw t0,4(t0)\n\tmv %0,t0" : "=&r"(r) : "r"((uint32_t)(uintptr_t)ld_buf) : "t0", "t1", "memory"); ct_out[12] = r; }
    ct_out[0] = 4;
    return 0;
}
