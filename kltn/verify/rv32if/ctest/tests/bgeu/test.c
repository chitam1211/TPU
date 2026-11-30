/* =============================================================================
 * Test C lenh : bgeu
 * Nhom lenh   : RV32I re nhanh co dieu kien (B-type)
 * Cu phap     : bgeu rs1, rs2, offset
 * Ngu nghia   : nhay neu rs1 >= rs2 (khong dau)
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
    0x54ECEF5Au, 0x5643D495u, 0xCC72D307u, 0xCC72D307u, 0x46E4F915u, 0x356EE534u,
    0x6879A5B2u, 0x6879A5B2u, 0xCBA23B2Eu, 0x76530733u, 0xFCE0DD70u, 0xFCE0DD70u,
    0x5FF6CE69u, 0x6726F703u, 0x42E5E168u, 0x42E5E168u, 0xD6266157u, 0x37DCE038u,
    0x16C8E25Cu, 0x16C8E25Cu, 0x2C2A1802u, 0xE423D021u, 0x64AF5A01u, 0x64AF5A01u,
    0x564C0307u, 0xD47ACB80u, 0xFD7F65AFu, 0xFD7F65AFu, 0x43C240D1u, 0xADE87515u,
    0x97C62316u, 0x97C62316u, 0x64163921u, 0x3489CFECu, 0x420EB27Du, 0x420EB27Du,
    0x934F4917u, 0xA026E426u, 0x17E89EEEu, 0x17E89EEEu, 0xBD4D89B0u, 0x33DA7685u,
    0xFC4D1FDCu, 0xFC4D1FDCu, 0x26DCAD2Au, 0xD0FF8381u, 0xFFAEE631u, 0xFFAEE631u,
    0xAC1C4409u, 0x7ABC2EEEu, 0x30175987u, 0x30175987u, 0x838322B7u, 0x7F8682D5u,
    0x71903726u, 0x71903726u, 0xD60D3118u, 0x452AF946u, 0x0CC7D961u, 0x0CC7D961u,
    0x1D5B0C94u, 0xF8E8BE2Du, 0x63A0F13Au, 0x63A0F13Au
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
            __asm__ volatile("li %0,1\n\tbgeu %1,%2,1f\n\tli %0,0\n1:" : "=&r"(r0) : "r"(p[0]), "r"(p[1]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] nhay lui (offset am): kq 1 = nhay ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[65];
        for (int i = 0; i < 64; i++, p += 2, o += 1) {
            uint32_t r0;
            __asm__ volatile("li %0,0\n\tj 2f\n1:\tli %0,1\n\tj 3f\n2:\tbgeu %1,%2,1b\n3:" : "=&r"(r0) : "r"(p[0]), "r"(p[1]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] 32 cap ngau nhien (nua bang nhau) ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[129];
        for (int i = 0; i < 32; i++, p += 2, o += 1) {
            uint32_t r0;
            __asm__ volatile("li %0,1\n\tbgeu %1,%2,1f\n\tli %0,0\n1:" : "=&r"(r0) : "r"(p[0]), "r"(p[1]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] offset lon (~2.8 KB, bit 11 cua imm): 700 lenh 'li %0,0' o giua ---- */
    {
        const uint32_t *p = in2; uint32_t *o = &ct_out[161];
        for (int i = 0; i < 8; i++, p += 2, o += 1) {
            uint32_t r0;
            __asm__ volatile("li %0,1\n\tbgeu %1,%2,1f\n\t.fill 700,4,0x00000013\n\tli %0,0\n1:" : "=&r"(r0) : "r"(p[0]), "r"(p[1]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] rs1 = rs2 cung thanh ghi ---- */
    {
        const uint32_t *p = in3; uint32_t *o = &ct_out[169];
        for (int i = 0; i < 8; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("li %0,1\n\tbgeu %1,%1,1f\n\tli %0,0\n1:" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 5;
    return 0;
}
