/* =============================================================================
 * Test C lenh : srli
 * Nhom lenh   : RV32I tinh toan voi hang so (I-type)
 * Cu phap     : srli rd, rs1, shamt
 * Ngu nghia   : rd = rs1 >> shamt (logic)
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
    0x12345678u, 0x0000001Fu, 0x00000020u, 0x7FFFFFFEu, 0x59D79894u, 0x56299C2Du,
    0xECED52A4u, 0x4998DA62u, 0x75C71C31u, 0x4E159EA1u, 0xB9D096FDu, 0x3979C8A9u,
    0xEFABA8A8u, 0xA58B1FA7u, 0x75E177A9u, 0x40AE0FFAu, 0x4B6E72ACu, 0xEE52B900u,
    0x6D3FBA6Eu, 0xC2B012FAu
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
            __asm__ volatile("srli %0,%1,0" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] shamt = 1, rs1 qua 32 gia tri (16 bien + 16 ngau nhien) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[33];
        for (int i = 0; i < 32; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("srli %0,%1,1" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] shamt = 2, rs1 qua 32 gia tri (16 bien + 16 ngau nhien) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[65];
        for (int i = 0; i < 32; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("srli %0,%1,2" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 3;

    /* ---- CASE 04 [normal] shamt = 15, rs1 qua 32 gia tri (16 bien + 16 ngau nhien) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[97];
        for (int i = 0; i < 32; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("srli %0,%1,15" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] shamt = 16, rs1 qua 32 gia tri (16 bien + 16 ngau nhien) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[129];
        for (int i = 0; i < 32; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("srli %0,%1,16" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] shamt = 30, rs1 qua 32 gia tri (16 bien + 16 ngau nhien) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[161];
        for (int i = 0; i < 32; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("srli %0,%1,30" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] shamt = 31, rs1 qua 32 gia tri (16 bien + 16 ngau nhien) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[193];
        for (int i = 0; i < 32; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("srli %0,%1,31" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 7;

    /* ---- CASE 08 [edge] rd = rs1 (cung t0) ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[225];
        for (int i = 0; i < 16; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("mv t0,%1\n\tsrli t0,t0,5\n\tmv %0,t0" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 8;

    /* ---- CASE 09 [edge] rd = x0 ---- */
    {
        const uint32_t *p = in2; uint32_t *o = &ct_out[241];
        for (int i = 0; i < 8; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("srli zero,%1,3\n\tmv %0,zero" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 9;
    return 0;
}
