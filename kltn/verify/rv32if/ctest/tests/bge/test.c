/* =============================================================================
 * Test C lenh : bge
 * Nhom lenh   : RV32I re nhanh co dieu kien (B-type)
 * Cu phap     : bge rs1, rs2, offset
 * Ngu nghia   : nhay neu rs1 >= rs2 (co dau)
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
    0x5FC1F884u, 0x733CF5BDu, 0xBC3AEEB2u, 0xBC3AEEB2u, 0xD44938C0u, 0xDB5611D2u,
    0x09DEC0CCu, 0x09DEC0CCu, 0xAC1F4756u, 0xA8ED81BDu, 0x38E78E1Au, 0x38E78E1Au,
    0xC3EB0181u, 0xD3A38956u, 0xAB192116u, 0xAB192116u, 0xC4A70438u, 0x6CEEAFBCu,
    0xF57AF45Du, 0xF57AF45Du, 0xB8D15156u, 0x43A97DAAu, 0x858AB3DFu, 0x858AB3DFu,
    0xB1C0542Au, 0x4618499Au, 0x37A5B154u, 0x37A5B154u, 0x7C6E3722u, 0x35A02F13u,
    0x677428FAu, 0x677428FAu, 0x6BF0FC57u, 0xD5523404u, 0x8530D6C9u, 0x8530D6C9u,
    0x6130B56Bu, 0x5854F8A1u, 0x13CF48B5u, 0x13CF48B5u, 0xEA47475Eu, 0xF068BD26u,
    0xDF6C9F26u, 0xDF6C9F26u, 0xEF9CC76Bu, 0x2BABC92Cu, 0xD7286F01u, 0xD7286F01u,
    0xF6B9AD17u, 0xDA0C84FBu, 0x9FFE0434u, 0x9FFE0434u, 0x9B8D6B9Au, 0x8507DC24u,
    0xD3205FA0u, 0xD3205FA0u, 0xF11DE1EDu, 0x0FD0C84Au, 0x96C0DCC2u, 0x96C0DCC2u,
    0x84A561E5u, 0x1DD8CBDEu, 0x40CA15D7u, 0x40CA15D7u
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
            __asm__ volatile("li %0,1\n\tbge %1,%2,1f\n\tli %0,0\n1:" : "=&r"(r0) : "r"(p[0]), "r"(p[1]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] nhay lui (offset am): kq 1 = nhay ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[65];
        for (int i = 0; i < 64; i++, p += 2, o += 1) {
            uint32_t r0;
            __asm__ volatile("li %0,0\n\tj 2f\n1:\tli %0,1\n\tj 3f\n2:\tbge %1,%2,1b\n3:" : "=&r"(r0) : "r"(p[0]), "r"(p[1]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] 32 cap ngau nhien (nua bang nhau) ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[129];
        for (int i = 0; i < 32; i++, p += 2, o += 1) {
            uint32_t r0;
            __asm__ volatile("li %0,1\n\tbge %1,%2,1f\n\tli %0,0\n1:" : "=&r"(r0) : "r"(p[0]), "r"(p[1]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] offset lon (~2.8 KB, bit 11 cua imm): 700 lenh 'li %0,0' o giua ---- */
    {
        const uint32_t *p = in2; uint32_t *o = &ct_out[161];
        for (int i = 0; i < 8; i++, p += 2, o += 1) {
            uint32_t r0;
            __asm__ volatile("li %0,1\n\tbge %1,%2,1f\n\t.fill 700,4,0x00000013\n\tli %0,0\n1:" : "=&r"(r0) : "r"(p[0]), "r"(p[1]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] rs1 = rs2 cung thanh ghi ---- */
    {
        const uint32_t *p = in3; uint32_t *o = &ct_out[169];
        for (int i = 0; i < 8; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("li %0,1\n\tbge %1,%1,1f\n\tli %0,0\n1:" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 5;
    return 0;
}
