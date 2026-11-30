/* =============================================================================
 * Test C lenh : bltu
 * Nhom lenh   : RV32I re nhanh co dieu kien (B-type)
 * Cu phap     : bltu rs1, rs2, offset
 * Ngu nghia   : nhay neu rs1 < rs2 (khong dau)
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
    0xF5522F5Eu, 0x3EEAA636u, 0x7CC861F3u, 0x7CC861F3u, 0x9D14939Cu, 0xFEB43D92u,
    0xFA945E4Au, 0xFA945E4Au, 0xDFD532ACu, 0x9F8658E4u, 0x135705C8u, 0x135705C8u,
    0xFFD196A2u, 0xE8A8AF6Fu, 0x706B89BAu, 0x706B89BAu, 0xCC622592u, 0xF3675588u,
    0xF651E627u, 0xF651E627u, 0xA4031F7Du, 0x00492309u, 0x2292E54Eu, 0x2292E54Eu,
    0x6B4F7E98u, 0xF544695Fu, 0x1169B9B2u, 0x1169B9B2u, 0x2E750526u, 0x93C578A1u,
    0xE40F4DD7u, 0xE40F4DD7u, 0x27A5EEB9u, 0xEE01F849u, 0x881F1F22u, 0x881F1F22u,
    0x83CAEBB9u, 0xEB78620Cu, 0xFF8B690Bu, 0xFF8B690Bu, 0xB9834B6Cu, 0x718344FBu,
    0x27CE7BDCu, 0x27CE7BDCu, 0x1482C3DCu, 0x497132C3u, 0x1E75865Du, 0x1E75865Du,
    0x1A2EB4CBu, 0xA43CE6F4u, 0x23744C04u, 0x23744C04u, 0x8DD4E637u, 0x33EE7D02u,
    0xB5FDA00Eu, 0xB5FDA00Eu, 0x5885C0F7u, 0x756D6B53u, 0x908FDB85u, 0x908FDB85u,
    0x155C5C31u, 0xDA4CCFCCu, 0xBDA26F99u, 0xBDA26F99u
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
            __asm__ volatile("li %0,1\n\tbltu %1,%2,1f\n\tli %0,0\n1:" : "=&r"(r0) : "r"(p[0]), "r"(p[1]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] nhay lui (offset am): kq 1 = nhay ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[65];
        for (int i = 0; i < 64; i++, p += 2, o += 1) {
            uint32_t r0;
            __asm__ volatile("li %0,0\n\tj 2f\n1:\tli %0,1\n\tj 3f\n2:\tbltu %1,%2,1b\n3:" : "=&r"(r0) : "r"(p[0]), "r"(p[1]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] 32 cap ngau nhien (nua bang nhau) ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[129];
        for (int i = 0; i < 32; i++, p += 2, o += 1) {
            uint32_t r0;
            __asm__ volatile("li %0,1\n\tbltu %1,%2,1f\n\tli %0,0\n1:" : "=&r"(r0) : "r"(p[0]), "r"(p[1]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] offset lon (~2.8 KB, bit 11 cua imm): 700 lenh 'li %0,0' o giua ---- */
    {
        const uint32_t *p = in2; uint32_t *o = &ct_out[161];
        for (int i = 0; i < 8; i++, p += 2, o += 1) {
            uint32_t r0;
            __asm__ volatile("li %0,1\n\tbltu %1,%2,1f\n\t.fill 700,4,0x00000013\n\tli %0,0\n1:" : "=&r"(r0) : "r"(p[0]), "r"(p[1]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] rs1 = rs2 cung thanh ghi ---- */
    {
        const uint32_t *p = in3; uint32_t *o = &ct_out[169];
        for (int i = 0; i < 8; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("li %0,1\n\tbltu %1,%1,1f\n\tli %0,0\n1:" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 5;
    return 0;
}
