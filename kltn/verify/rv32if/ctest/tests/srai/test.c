/* =============================================================================
 * Test C lenh : srai
 * Nhom lenh   : RV32I tinh toan voi hang so (I-type)
 * Cu phap     : srai rd, rs1, shamt
 * Ngu nghia   : rd = rs1 >> shamt (so hoc)
 * Danh sach case (9 case, 248 diem kiem tra):
 *   01 [edge  ] shamt = 0, rs1 qua 32 gia tri (16 bien + 16 ngau nhien)
 *   02 [normal] shamt = 1, rs1 qua 32 gia tri (16 bien + 16 ngau nhien)
 *   03 [normal] shamt = 2, rs1 qua 32 gia tri (16 bien + 16 ngau nhien)
 *   04 [normal] shamt = 15, rs1 qua 32 gia tri (16 bien + 16 ngau nhien)
 *   05 [edge  ] shamt = 16, rs1 qua 32 gia tri (16 bien + 16 ngau nhien)
 *   06 [edge  ] shamt = 30, rs1 qua 32 gia tri (16 bien + 16 ngau nhien)
 *   07 [edge  ] shamt = 31, rs1 qua 32 gia tri (16 bien + 16 ngau nhien)
 *   08 [edge  ] rd = rs1 (cung t0)
 *   09 [edge  ] rd = x0
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi trong
 * expect.json, so sanh bang verify/rv32if/ctest/tools/run_rv32if_ctests.py.
 * FILE SINH TU DONG boi verify/rv32if/ctest/tools/gen_rv32if_ctests.py - sua o generator.
 * ============================================================================= */
#include <stdint.h>

uint32_t ct_out[249] __attribute__((aligned(16)));
static const uint32_t in0[32] __attribute__((aligned(4))) = {
    0x00000000u, 0x00000001u, 0x00000002u, 0x7FFFFFFFu, 0x80000000u, 0x80000001u,
    0xFFFFFFFFu, 0xFFFFFFFEu, 0x55555555u, 0xAAAAAAAAu, 0x0000FFFFu, 0xFFFF0000u,
    0x12345678u, 0x0000001Fu, 0x00000020u, 0x7FFFFFFEu, 0x59FCEE39u, 0x24C0A05Eu,
    0x99FCF6F0u, 0xA6BB4DB7u, 0xDE2529C6u, 0x72C7F5F8u, 0xA3E8DC29u, 0xCA9CA9B7u,
    0x872C822Eu, 0xE8A32BE8u, 0xBCD34AE3u, 0xCCEA93C5u, 0x8FAD5889u, 0xB781BDEEu,
    0x1ECE53F5u, 0x02081375u
};
static const uint32_t in1[16] __attribute__((aligned(4))) = {
    0x00000000u, 0x00000001u, 0x00000002u, 0x7FFFFFFFu, 0x80000000u, 0x80000001u,
    0xFFFFFFFFu, 0xFFFFFFFEu, 0x55555555u, 0xAAAAAAAAu, 0x0000FFFFu, 0xFFFF0000u,
    0x12345678u, 0x0000001Fu, 0x00000020u, 0x7FFFFFFEu
};
static const uint32_t in2[8] __attribute__((aligned(4))) = {
    0x00000000u, 0x00000001u, 0x00000002u, 0x7FFFFFFFu, 0x80000000u, 0x80000001u,
    0xFFFFFFFFu, 0xFFFFFFFEu
};


int main(void)
{
    /* ---- CASE 01 [edge] shamt = 0, rs1 qua 32 gia tri (16 bien + 16 ngau nhien) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[1];
        for (int i = 0; i < 32; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("srai %0,%1,0" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] shamt = 1, rs1 qua 32 gia tri (16 bien + 16 ngau nhien) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[33];
        for (int i = 0; i < 32; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("srai %0,%1,1" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] shamt = 2, rs1 qua 32 gia tri (16 bien + 16 ngau nhien) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[65];
        for (int i = 0; i < 32; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("srai %0,%1,2" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 3;

    /* ---- CASE 04 [normal] shamt = 15, rs1 qua 32 gia tri (16 bien + 16 ngau nhien) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[97];
        for (int i = 0; i < 32; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("srai %0,%1,15" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] shamt = 16, rs1 qua 32 gia tri (16 bien + 16 ngau nhien) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[129];
        for (int i = 0; i < 32; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("srai %0,%1,16" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] shamt = 30, rs1 qua 32 gia tri (16 bien + 16 ngau nhien) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[161];
        for (int i = 0; i < 32; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("srai %0,%1,30" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] shamt = 31, rs1 qua 32 gia tri (16 bien + 16 ngau nhien) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[193];
        for (int i = 0; i < 32; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("srai %0,%1,31" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 7;

    /* ---- CASE 08 [edge] rd = rs1 (cung t0) ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[225];
        for (int i = 0; i < 16; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("mv t0,%1\n\tsrai t0,t0,5\n\tmv %0,t0" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 8;

    /* ---- CASE 09 [edge] rd = x0 ---- */
    {
        const uint32_t *p = in2; uint32_t *o = &ct_out[241];
        for (int i = 0; i < 8; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("srai zero,%1,3\n\tmv %0,zero" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 9;
    return 0;
}
