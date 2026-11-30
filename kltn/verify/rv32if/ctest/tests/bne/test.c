/* =============================================================================
 * Test C lenh : bne
 * Nhom lenh   : RV32I re nhanh co dieu kien (B-type)
 * Cu phap     : bne rs1, rs2, offset
 * Ngu nghia   : nhay neu rs1 != rs2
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
    0x65E0FF95u, 0x80389935u, 0x815A8AFAu, 0x815A8AFAu, 0xCE17CAECu, 0x480AE321u,
    0xDB54142Fu, 0xDB54142Fu, 0xA0BE3C03u, 0xE5112CA0u, 0xCDA5F6EDu, 0xCDA5F6EDu,
    0xF1CC697Cu, 0x0220CF10u, 0x66EFFE77u, 0x66EFFE77u, 0x1D237748u, 0xF0ECC4FDu,
    0x975F6032u, 0x975F6032u, 0x94367ECAu, 0x9BAD05B0u, 0xE6002F56u, 0xE6002F56u,
    0x5A3F813Fu, 0x7429756Cu, 0xC657CEA3u, 0xC657CEA3u, 0x251C5A81u, 0x9A892D25u,
    0x701A01D6u, 0x701A01D6u, 0xAB90F566u, 0x8114A65Du, 0x7FDAEA28u, 0x7FDAEA28u,
    0x4B434436u, 0xC9420617u, 0xC90ECB88u, 0xC90ECB88u, 0xE9E23184u, 0xDBB2D8FFu,
    0x9C0A6150u, 0x9C0A6150u, 0x4B33B25Au, 0xD990BD47u, 0x38B9EDFDu, 0x38B9EDFDu,
    0x47F2C296u, 0x52985D49u, 0x2071C7FAu, 0x2071C7FAu, 0x3A645AF4u, 0xF08FEBADu,
    0x43C64E21u, 0x43C64E21u, 0x36734E9Eu, 0x278CC3C1u, 0x1722C753u, 0x1722C753u,
    0x6B985CC9u, 0x07E83D5Du, 0x8C762A43u, 0x8C762A43u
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
            __asm__ volatile("li %0,1\n\tbne %1,%2,1f\n\tli %0,0\n1:" : "=&r"(r0) : "r"(p[0]), "r"(p[1]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] nhay lui (offset am): kq 1 = nhay ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[65];
        for (int i = 0; i < 64; i++, p += 2, o += 1) {
            uint32_t r0;
            __asm__ volatile("li %0,0\n\tj 2f\n1:\tli %0,1\n\tj 3f\n2:\tbne %1,%2,1b\n3:" : "=&r"(r0) : "r"(p[0]), "r"(p[1]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] 32 cap ngau nhien (nua bang nhau) ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[129];
        for (int i = 0; i < 32; i++, p += 2, o += 1) {
            uint32_t r0;
            __asm__ volatile("li %0,1\n\tbne %1,%2,1f\n\tli %0,0\n1:" : "=&r"(r0) : "r"(p[0]), "r"(p[1]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] offset lon (~2.8 KB, bit 11 cua imm): 700 lenh 'li %0,0' o giua ---- */
    {
        const uint32_t *p = in2; uint32_t *o = &ct_out[161];
        for (int i = 0; i < 8; i++, p += 2, o += 1) {
            uint32_t r0;
            __asm__ volatile("li %0,1\n\tbne %1,%2,1f\n\t.fill 700,4,0x00000013\n\tli %0,0\n1:" : "=&r"(r0) : "r"(p[0]), "r"(p[1]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] rs1 = rs2 cung thanh ghi ---- */
    {
        const uint32_t *p = in3; uint32_t *o = &ct_out[169];
        for (int i = 0; i < 8; i++, p += 1, o += 1) {
            uint32_t r0;
            __asm__ volatile("li %0,1\n\tbne %1,%1,1f\n\tli %0,0\n1:" : "=&r"(r0) : "r"(p[0]) : "t0", "t1", "memory");
            o[0] = r0;
        }
    }
    ct_out[0] = 5;
    return 0;
}
