/* =============================================================================
 * Test C lenh : fmv.x.w
 * Nhom lenh   : RV32F chuyen bit F -> X
 * Cu phap     : fmv.x.w rd, fs1
 * Ngu nghia   : rd = bit cua fs1 (giu nguyen ca NaN payload)
 * Danh sach case (1 case, 102 diem kiem tra):
 *   01 [normal] nap bang flw roi fmv.x.w: 19 dac biet (NaN giu payload, khong chuan hoa) + 32 ngau nhien; fflags = 0
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi trong
 * expect.json, so sanh bang verify/rv32if/ctest/tools/run_rv32if_ctests.py.
 * FILE SINH TU DONG boi verify/rv32if/ctest/tools/gen_rv32if_ctests.py - sua o generator.
 * ============================================================================= */
#include <stdint.h>

uint32_t ct_out[103] __attribute__((aligned(16)));
static const uint32_t in0[51] __attribute__((aligned(4))) = {
    0x00000000u, 0x80000000u, 0x00000001u, 0x80000001u, 0x007FFFFFu, 0x00800000u,
    0x80800000u, 0x3F800000u, 0xBF800000u, 0x3FC00000u, 0xC0490FDBu, 0x7F7FFFFFu,
    0xFF7FFFFFu, 0x7F800000u, 0xFF800000u, 0x7FC00000u, 0xFFC12345u, 0x7F800001u,
    0xFFA00001u, 0x15F374EBu, 0xA4C6CAA7u, 0xCA0131AAu, 0x82B83E14u, 0xFF5C90D2u,
    0x4FC00000u, 0x806EF64Eu, 0xC0AE1B38u, 0x028FD400u, 0x9706DA0Eu, 0x4E49F4FAu,
    0x87A694CFu, 0x3482C091u, 0x1D82C400u, 0x33B67C2Bu, 0x7101D2E2u, 0x410869D7u,
    0xF06D04CCu, 0x5A905702u, 0x600AEBA4u, 0x0D7B1841u, 0x5E3AD5D8u, 0x0B7BDB50u,
    0xC09FDA19u, 0xE7F65A12u, 0xE0B87407u, 0x1B83F899u, 0x08FE6F56u, 0xBFAA0000u,
    0xE9FFAED2u, 0xC76304D5u, 0xA369357Fu
};


int main(void)
{
    /* ---- CASE 01 [normal] nap bang flw roi fmv.x.w: 19 dac biet (NaN giu payload, khong chuan hoa) + 32 ngau nhien; fflags = 0 ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[1];
        for (int i = 0; i < 51; i++, p++, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("flw ft0,0(%2)\n\tcsrw fflags,zero\n\tfmv.x.w %0,ft0\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p) : "ft0", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 1;
    return 0;
}
