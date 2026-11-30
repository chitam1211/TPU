/* =============================================================================
 * Test C lenh : slti
 * Nhom lenh   : RV32I tinh toan voi hang so (I-type)
 * Cu phap     : slti rd, rs1, imm12
 * Ngu nghia   : rd = (rs1 < sext(imm12)) co dau
 * Danh sach case (10 case, 280 diem kiem tra):
 *   01 [edge  ] imm = 0, rs1 qua 32 gia tri (16 bien + 16 ngau nhien)
 *   02 [normal] imm = 1, rs1 qua 32 gia tri (16 bien + 16 ngau nhien)
 *   03 [edge  ] imm = -1, rs1 qua 32 gia tri (16 bien + 16 ngau nhien)
 *   04 [edge  ] imm = 2047, rs1 qua 32 gia tri (16 bien + 16 ngau nhien)
 *   05 [edge  ] imm = -2048, rs1 qua 32 gia tri (16 bien + 16 ngau nhien)
 *   06 [normal] imm = 1365, rs1 qua 32 gia tri (16 bien + 16 ngau nhien)
 *   07 [edge  ] imm = -1366, rs1 qua 32 gia tri (16 bien + 16 ngau nhien)
 *   08 [edge  ] imm = 127, rs1 qua 32 gia tri (16 bien + 16 ngau nhien)
 *   09 [edge  ] rd = rs1 (cung t0)
 *   10 [edge  ] rd = x0
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi trong
 * expect.json, so sanh bang verify/rv32if/ctest/tools/run_rv32if_ctests.py.
 * FILE SINH TU DONG boi verify/rv32if/ctest/tools/gen_rv32if_ctests.py - sua o generator.
 * ============================================================================= */
#include <stdint.h>

uint32_t ct_out[281] __attribute__((aligned(16)));
static const uint32_t in0[32] __attribute__((aligned(4))) = {
    0x00000000u, 0x00000001u, 0x00000002u, 0x7FFFFFFFu, 0x80000000u, 0x80000001u,
    0xFFFFFFFFu, 0xFFFFFFFEu, 0x55555555u, 0xAAAAAAAAu, 0x0000FFFFu, 0xFFFF0000u,
    0x12345678u, 0x0000001Fu, 0x00000020u, 0x7FFFFFFEu, 0xFA24EE80u, 0xCF8A9472u,
    0x53DA1AABu, 0x962DD413u, 0x39C77029u, 0x9BA1C326u, 0x7DABA8A5u, 0x836C37F7u,
    0xD57DC321u, 0x73632F97u, 0x5D889741u, 0x6D87F888u, 0x2F0A39DDu, 0x0C144FDCu,
    0x61B89778u, 0x6326E56Eu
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
    /* ---- CASE 01 [edge] imm = 0, rs1 qua 32 gia tri (16 bien + 16 ngau nhien) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[1];
        for (int i = 0; i < 32; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("slti %0,%1,0" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] imm = 1, rs1 qua 32 gia tri (16 bien + 16 ngau nhien) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[33];
        for (int i = 0; i < 32; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("slti %0,%1,1" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 2;

    /* ---- CASE 03 [edge] imm = -1, rs1 qua 32 gia tri (16 bien + 16 ngau nhien) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[65];
        for (int i = 0; i < 32; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("slti %0,%1,-1" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] imm = 2047, rs1 qua 32 gia tri (16 bien + 16 ngau nhien) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[97];
        for (int i = 0; i < 32; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("slti %0,%1,2047" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] imm = -2048, rs1 qua 32 gia tri (16 bien + 16 ngau nhien) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[129];
        for (int i = 0; i < 32; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("slti %0,%1,-2048" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 5;

    /* ---- CASE 06 [normal] imm = 1365, rs1 qua 32 gia tri (16 bien + 16 ngau nhien) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[161];
        for (int i = 0; i < 32; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("slti %0,%1,1365" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] imm = -1366, rs1 qua 32 gia tri (16 bien + 16 ngau nhien) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[193];
        for (int i = 0; i < 32; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("slti %0,%1,-1366" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 7;

    /* ---- CASE 08 [edge] imm = 127, rs1 qua 32 gia tri (16 bien + 16 ngau nhien) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[225];
        for (int i = 0; i < 32; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("slti %0,%1,127" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 8;

    /* ---- CASE 09 [edge] rd = rs1 (cung t0) ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[257];
        for (int i = 0; i < 16; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("mv t0,%1\n\tslti t0,t0,-7\n\tmv %0,t0" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 9;

    /* ---- CASE 10 [edge] rd = x0 ---- */
    {
        const uint32_t *p = in2; uint32_t *o = &ct_out[273];
        for (int i = 0; i < 8; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("slti zero,%1,3\n\tmv %0,zero" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 10;
    return 0;
}
