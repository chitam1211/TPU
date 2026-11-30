/* =============================================================================
 * Test C lenh : beq
 * Nhom lenh   : RV32I re nhanh co dieu kien (B-type)
 * Cu phap     : beq rs1, rs2, offset
 * Ngu nghia   : nhay neu rs1 == rs2
 * Danh sach case (5 case, 176 diem kiem tra):
 *   01 [normal] nhay toi (+8): 64 cap gia tri bien (co dau / khong dau khac nhau), kq 1 = nhay
 *   02 [normal] nhay lui (offset am): kq 1 = nhay
 *   03 [normal] 32 cap ngau nhien (nua bang nhau)
 *   04 [edge  ] offset lon (~2.8 KB, bit 11 cua imm): 700 lenh 'li %0,0' o giua
 *   05 [edge  ] rs1 = rs2 cung thanh ghi
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi trong
 * expect.json, so sanh bang verify/rv32if/ctest/tools/run_rv32if_ctests.py.
 * FILE SINH TU DONG boi verify/rv32if/ctest/tools/gen_rv32if_ctests.py - sua o generator.
 * ============================================================================= */
#include <stdint.h>

uint32_t ct_out[177] __attribute__((aligned(16)));
static const uint32_t in0[128] __attribute__((aligned(4))) = {
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000001u, 0x00000000u, 0xFFFFFFFFu,
    0x00000000u, 0x7FFFFFFFu, 0x00000000u, 0x80000000u, 0x00000000u, 0x80000001u,
    0x00000000u, 0x12345678u, 0x00000000u, 0xFFFFFFFEu, 0x00000001u, 0x00000000u,
    0x00000001u, 0x00000001u, 0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0x7FFFFFFFu,
    0x00000001u, 0x80000000u, 0x00000001u, 0x80000001u, 0x00000001u, 0x12345678u,
    0x00000001u, 0xFFFFFFFEu, 0xFFFFFFFFu, 0x00000000u, 0xFFFFFFFFu, 0x00000001u,
    0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u,
    0xFFFFFFFFu, 0x80000001u, 0xFFFFFFFFu, 0x12345678u, 0xFFFFFFFFu, 0xFFFFFFFEu,
    0x7FFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x00000001u, 0x7FFFFFFFu, 0xFFFFFFFFu,
    0x7FFFFFFFu, 0x7FFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0x80000001u,
    0x7FFFFFFFu, 0x12345678u, 0x7FFFFFFFu, 0xFFFFFFFEu, 0x80000000u, 0x00000000u,
    0x80000000u, 0x00000001u, 0x80000000u, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFFFu,
    0x80000000u, 0x80000000u, 0x80000000u, 0x80000001u, 0x80000000u, 0x12345678u,
    0x80000000u, 0xFFFFFFFEu, 0x80000001u, 0x00000000u, 0x80000001u, 0x00000001u,
    0x80000001u, 0xFFFFFFFFu, 0x80000001u, 0x7FFFFFFFu, 0x80000001u, 0x80000000u,
    0x80000001u, 0x80000001u, 0x80000001u, 0x12345678u, 0x80000001u, 0xFFFFFFFEu,
    0x12345678u, 0x00000000u, 0x12345678u, 0x00000001u, 0x12345678u, 0xFFFFFFFFu,
    0x12345678u, 0x7FFFFFFFu, 0x12345678u, 0x80000000u, 0x12345678u, 0x80000001u,
    0x12345678u, 0x12345678u, 0x12345678u, 0xFFFFFFFEu, 0xFFFFFFFEu, 0x00000000u,
    0xFFFFFFFEu, 0x00000001u, 0xFFFFFFFEu, 0xFFFFFFFFu, 0xFFFFFFFEu, 0x7FFFFFFFu,
    0xFFFFFFFEu, 0x80000000u, 0xFFFFFFFEu, 0x80000001u, 0xFFFFFFFEu, 0x12345678u,
    0xFFFFFFFEu, 0xFFFFFFFEu
};
static const uint32_t in1[64] __attribute__((aligned(4))) = {
    0xB8789A8Du, 0x276DA2BBu, 0xFD581905u, 0xFD581905u, 0x06150DAFu, 0xBD893303u,
    0xF00FA23Eu, 0xF00FA23Eu, 0x45B826E1u, 0xFEB5AEA0u, 0xF0EF0434u, 0xF0EF0434u,
    0x2FC4E5CEu, 0x6DEC9612u, 0x05C91E67u, 0x05C91E67u, 0x0F48A824u, 0x2A5B9CC4u,
    0x340A421Fu, 0x340A421Fu, 0xF39CCDD1u, 0xA503E45Eu, 0x17B902A9u, 0x17B902A9u,
    0x4F836AA2u, 0x643277AFu, 0x439F460Fu, 0x439F460Fu, 0x5488504Eu, 0x34368E2Au,
    0xB43D27DCu, 0xB43D27DCu, 0xA4A96943u, 0x11D07862u, 0x2C05EA23u, 0x2C05EA23u,
    0x05D6360Au, 0x8B626C23u, 0x43C15EEFu, 0x43C15EEFu, 0x8C837A46u, 0x7D5DFFCEu,
    0x28654B35u, 0x28654B35u, 0xCB0AB6F4u, 0xC70711B1u, 0x677DBC3Eu, 0x677DBC3Eu,
    0x01B36398u, 0x24C8F22Au, 0xCBA64C85u, 0xCBA64C85u, 0xD19DBAE2u, 0xF33866ABu,
    0xFDEBF665u, 0xFDEBF665u, 0x9A666836u, 0xF5328FF6u, 0x7B1CC5E1u, 0x7B1CC5E1u,
    0x7EE469D2u, 0x9271C33Cu, 0xCA3C6C18u, 0xCA3C6C18u
};
static const uint32_t in2[16] __attribute__((aligned(4))) = {
    0x00000000u, 0x00000000u, 0x00000001u, 0x00000001u, 0xFFFFFFFFu, 0xFFFFFFFFu,
    0x7FFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x80000001u, 0x80000001u,
    0x12345678u, 0x12345678u, 0xFFFFFFFEu, 0xFFFFFFFEu
};
static const uint32_t in3[8] __attribute__((aligned(4))) = {
    0x00000000u, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000001u,
    0x12345678u, 0xFFFFFFFEu
};


int main(void)
{
    /* ---- CASE 01 [normal] nhay toi (+8): 64 cap gia tri bien (co dau / khong dau khac nhau), kq 1 = nhay ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[1];
        for (int i = 0; i < 64; i++, p += 2, o += 1) {
            uint32_t r0;
            __asm__ volatile("li %0,1\n\tbeq %1,%2,1f\n\tli %0,0\n1:" : "=&r"(r0) : "r"(p[0]), "r"(p[1]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] nhay lui (offset am): kq 1 = nhay ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[65];
        for (int i = 0; i < 64; i++, p += 2, o += 1) {
            uint32_t r0;
            __asm__ volatile("li %0,0\n\tj 2f\n1:\tli %0,1\n\tj 3f\n2:\tbeq %1,%2,1b\n3:" : "=&r"(r0) : "r"(p[0]), "r"(p[1]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] 32 cap ngau nhien (nua bang nhau) ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[129];
        for (int i = 0; i < 32; i++, p += 2, o += 1) {
            uint32_t r0;
            __asm__ volatile("li %0,1\n\tbeq %1,%2,1f\n\tli %0,0\n1:" : "=&r"(r0) : "r"(p[0]), "r"(p[1]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] offset lon (~2.8 KB, bit 11 cua imm): 700 lenh 'li %0,0' o giua ---- */
    {
        const uint32_t *p = in2; uint32_t *o = &ct_out[161];
        for (int i = 0; i < 8; i++, p += 2, o += 1) {
            uint32_t r0;
            __asm__ volatile("li %0,1\n\tbeq %1,%2,1f\n\t.fill 700,4,0x00000013\n\tli %0,0\n1:" : "=&r"(r0) : "r"(p[0]), "r"(p[1]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] rs1 = rs2 cung thanh ghi ---- */
    {
        const uint32_t *p = in3; uint32_t *o = &ct_out[169];
        for (int i = 0; i < 8; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("li %0,1\n\tbeq %1,%1,1f\n\tli %0,0\n1:" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 5;
    return 0;
}
