/* =============================================================================
 * Test C lenh : fdiv.s
 * Nhom lenh   : RV32F tinh toan co lam tron
 * Cu phap     : fdiv.s fd, fs1, fs2, rm
 * Ngu nghia   : fd = fs1 / fs2, lam tron theo rm (tinh) hoac frm (dyn); fflags NV/DZ/OF/UF/NX
 * Danh sach case (15 case, 4810 diem kiem tra):
 *   01 [edge  ] rne: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload)
 *   02 [edge  ] rtz: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload)
 *   03 [edge  ] rdn: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload)
 *   04 [edge  ] rup: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload)
 *   05 [edge  ] rmm: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload)
 *   06 [normal] rne: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien
 *   07 [normal] rtz: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien
 *   08 [normal] rdn: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien
 *   09 [normal] rup: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien
 *   10 [normal] rmm: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien
 *   11 [normal] rm = dyn, frm = rne: 24 cap ngau nhien
 *   12 [normal] rm = dyn, frm = rtz: 24 cap ngau nhien
 *   13 [normal] rm = dyn, frm = rdn: 24 cap ngau nhien
 *   14 [normal] rm = dyn, frm = rup: 24 cap ngau nhien
 *   15 [normal] rm = dyn, frm = rmm: 24 cap ngau nhien
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi trong
 * expect.json, so sanh bang verify/rv32if/ctest/tools/run_rv32if_ctests.py.
 * FILE SINH TU DONG boi verify/rv32if/ctest/tools/gen_rv32if_ctests.py - sua o generator.
 * ============================================================================= */
#include <stdint.h>

uint32_t ct_out[4811] __attribute__((aligned(16)));
static const uint32_t in0[722] __attribute__((aligned(4))) = {
    0x00000000u, 0x00000000u, 0x00000000u, 0x80000000u, 0x00000000u, 0x00000001u,
    0x00000000u, 0x80000001u, 0x00000000u, 0x007FFFFFu, 0x00000000u, 0x00800000u,
    0x00000000u, 0x80800000u, 0x00000000u, 0x3F800000u, 0x00000000u, 0xBF800000u,
    0x00000000u, 0x3FC00000u, 0x00000000u, 0xC0490FDBu, 0x00000000u, 0x7F7FFFFFu,
    0x00000000u, 0xFF7FFFFFu, 0x00000000u, 0x7F800000u, 0x00000000u, 0xFF800000u,
    0x00000000u, 0x7FC00000u, 0x00000000u, 0xFFC12345u, 0x00000000u, 0x7F800001u,
    0x00000000u, 0xFFA00001u, 0x80000000u, 0x00000000u, 0x80000000u, 0x80000000u,
    0x80000000u, 0x00000001u, 0x80000000u, 0x80000001u, 0x80000000u, 0x007FFFFFu,
    0x80000000u, 0x00800000u, 0x80000000u, 0x80800000u, 0x80000000u, 0x3F800000u,
    0x80000000u, 0xBF800000u, 0x80000000u, 0x3FC00000u, 0x80000000u, 0xC0490FDBu,
    0x80000000u, 0x7F7FFFFFu, 0x80000000u, 0xFF7FFFFFu, 0x80000000u, 0x7F800000u,
    0x80000000u, 0xFF800000u, 0x80000000u, 0x7FC00000u, 0x80000000u, 0xFFC12345u,
    0x80000000u, 0x7F800001u, 0x80000000u, 0xFFA00001u, 0x00000001u, 0x00000000u,
    0x00000001u, 0x80000000u, 0x00000001u, 0x00000001u, 0x00000001u, 0x80000001u,
    0x00000001u, 0x007FFFFFu, 0x00000001u, 0x00800000u, 0x00000001u, 0x80800000u,
    0x00000001u, 0x3F800000u, 0x00000001u, 0xBF800000u, 0x00000001u, 0x3FC00000u,
    0x00000001u, 0xC0490FDBu, 0x00000001u, 0x7F7FFFFFu, 0x00000001u, 0xFF7FFFFFu,
    0x00000001u, 0x7F800000u, 0x00000001u, 0xFF800000u, 0x00000001u, 0x7FC00000u,
    0x00000001u, 0xFFC12345u, 0x00000001u, 0x7F800001u, 0x00000001u, 0xFFA00001u,
    0x80000001u, 0x00000000u, 0x80000001u, 0x80000000u, 0x80000001u, 0x00000001u,
    0x80000001u, 0x80000001u, 0x80000001u, 0x007FFFFFu, 0x80000001u, 0x00800000u,
    0x80000001u, 0x80800000u, 0x80000001u, 0x3F800000u, 0x80000001u, 0xBF800000u,
    0x80000001u, 0x3FC00000u, 0x80000001u, 0xC0490FDBu, 0x80000001u, 0x7F7FFFFFu,
    0x80000001u, 0xFF7FFFFFu, 0x80000001u, 0x7F800000u, 0x80000001u, 0xFF800000u,
    0x80000001u, 0x7FC00000u, 0x80000001u, 0xFFC12345u, 0x80000001u, 0x7F800001u,
    0x80000001u, 0xFFA00001u, 0x007FFFFFu, 0x00000000u, 0x007FFFFFu, 0x80000000u,
    0x007FFFFFu, 0x00000001u, 0x007FFFFFu, 0x80000001u, 0x007FFFFFu, 0x007FFFFFu,
    0x007FFFFFu, 0x00800000u, 0x007FFFFFu, 0x80800000u, 0x007FFFFFu, 0x3F800000u,
    0x007FFFFFu, 0xBF800000u, 0x007FFFFFu, 0x3FC00000u, 0x007FFFFFu, 0xC0490FDBu,
    0x007FFFFFu, 0x7F7FFFFFu, 0x007FFFFFu, 0xFF7FFFFFu, 0x007FFFFFu, 0x7F800000u,
    0x007FFFFFu, 0xFF800000u, 0x007FFFFFu, 0x7FC00000u, 0x007FFFFFu, 0xFFC12345u,
    0x007FFFFFu, 0x7F800001u, 0x007FFFFFu, 0xFFA00001u, 0x00800000u, 0x00000000u,
    0x00800000u, 0x80000000u, 0x00800000u, 0x00000001u, 0x00800000u, 0x80000001u,
    0x00800000u, 0x007FFFFFu, 0x00800000u, 0x00800000u, 0x00800000u, 0x80800000u,
    0x00800000u, 0x3F800000u, 0x00800000u, 0xBF800000u, 0x00800000u, 0x3FC00000u,
    0x00800000u, 0xC0490FDBu, 0x00800000u, 0x7F7FFFFFu, 0x00800000u, 0xFF7FFFFFu,
    0x00800000u, 0x7F800000u, 0x00800000u, 0xFF800000u, 0x00800000u, 0x7FC00000u,
    0x00800000u, 0xFFC12345u, 0x00800000u, 0x7F800001u, 0x00800000u, 0xFFA00001u,
    0x80800000u, 0x00000000u, 0x80800000u, 0x80000000u, 0x80800000u, 0x00000001u,
    0x80800000u, 0x80000001u, 0x80800000u, 0x007FFFFFu, 0x80800000u, 0x00800000u,
    0x80800000u, 0x80800000u, 0x80800000u, 0x3F800000u, 0x80800000u, 0xBF800000u,
    0x80800000u, 0x3FC00000u, 0x80800000u, 0xC0490FDBu, 0x80800000u, 0x7F7FFFFFu,
    0x80800000u, 0xFF7FFFFFu, 0x80800000u, 0x7F800000u, 0x80800000u, 0xFF800000u,
    0x80800000u, 0x7FC00000u, 0x80800000u, 0xFFC12345u, 0x80800000u, 0x7F800001u,
    0x80800000u, 0xFFA00001u, 0x3F800000u, 0x00000000u, 0x3F800000u, 0x80000000u,
    0x3F800000u, 0x00000001u, 0x3F800000u, 0x80000001u, 0x3F800000u, 0x007FFFFFu,
    0x3F800000u, 0x00800000u, 0x3F800000u, 0x80800000u, 0x3F800000u, 0x3F800000u,
    0x3F800000u, 0xBF800000u, 0x3F800000u, 0x3FC00000u, 0x3F800000u, 0xC0490FDBu,
    0x3F800000u, 0x7F7FFFFFu, 0x3F800000u, 0xFF7FFFFFu, 0x3F800000u, 0x7F800000u,
    0x3F800000u, 0xFF800000u, 0x3F800000u, 0x7FC00000u, 0x3F800000u, 0xFFC12345u,
    0x3F800000u, 0x7F800001u, 0x3F800000u, 0xFFA00001u, 0xBF800000u, 0x00000000u,
    0xBF800000u, 0x80000000u, 0xBF800000u, 0x00000001u, 0xBF800000u, 0x80000001u,
    0xBF800000u, 0x007FFFFFu, 0xBF800000u, 0x00800000u, 0xBF800000u, 0x80800000u,
    0xBF800000u, 0x3F800000u, 0xBF800000u, 0xBF800000u, 0xBF800000u, 0x3FC00000u,
    0xBF800000u, 0xC0490FDBu, 0xBF800000u, 0x7F7FFFFFu, 0xBF800000u, 0xFF7FFFFFu,
    0xBF800000u, 0x7F800000u, 0xBF800000u, 0xFF800000u, 0xBF800000u, 0x7FC00000u,
    0xBF800000u, 0xFFC12345u, 0xBF800000u, 0x7F800001u, 0xBF800000u, 0xFFA00001u,
    0x3FC00000u, 0x00000000u, 0x3FC00000u, 0x80000000u, 0x3FC00000u, 0x00000001u,
    0x3FC00000u, 0x80000001u, 0x3FC00000u, 0x007FFFFFu, 0x3FC00000u, 0x00800000u,
    0x3FC00000u, 0x80800000u, 0x3FC00000u, 0x3F800000u, 0x3FC00000u, 0xBF800000u,
    0x3FC00000u, 0x3FC00000u, 0x3FC00000u, 0xC0490FDBu, 0x3FC00000u, 0x7F7FFFFFu,
    0x3FC00000u, 0xFF7FFFFFu, 0x3FC00000u, 0x7F800000u, 0x3FC00000u, 0xFF800000u,
    0x3FC00000u, 0x7FC00000u, 0x3FC00000u, 0xFFC12345u, 0x3FC00000u, 0x7F800001u,
    0x3FC00000u, 0xFFA00001u, 0xC0490FDBu, 0x00000000u, 0xC0490FDBu, 0x80000000u,
    0xC0490FDBu, 0x00000001u, 0xC0490FDBu, 0x80000001u, 0xC0490FDBu, 0x007FFFFFu,
    0xC0490FDBu, 0x00800000u, 0xC0490FDBu, 0x80800000u, 0xC0490FDBu, 0x3F800000u,
    0xC0490FDBu, 0xBF800000u, 0xC0490FDBu, 0x3FC00000u, 0xC0490FDBu, 0xC0490FDBu,
    0xC0490FDBu, 0x7F7FFFFFu, 0xC0490FDBu, 0xFF7FFFFFu, 0xC0490FDBu, 0x7F800000u,
    0xC0490FDBu, 0xFF800000u, 0xC0490FDBu, 0x7FC00000u, 0xC0490FDBu, 0xFFC12345u,
    0xC0490FDBu, 0x7F800001u, 0xC0490FDBu, 0xFFA00001u, 0x7F7FFFFFu, 0x00000000u,
    0x7F7FFFFFu, 0x80000000u, 0x7F7FFFFFu, 0x00000001u, 0x7F7FFFFFu, 0x80000001u,
    0x7F7FFFFFu, 0x007FFFFFu, 0x7F7FFFFFu, 0x00800000u, 0x7F7FFFFFu, 0x80800000u,
    0x7F7FFFFFu, 0x3F800000u, 0x7F7FFFFFu, 0xBF800000u, 0x7F7FFFFFu, 0x3FC00000u,
    0x7F7FFFFFu, 0xC0490FDBu, 0x7F7FFFFFu, 0x7F7FFFFFu, 0x7F7FFFFFu, 0xFF7FFFFFu,
    0x7F7FFFFFu, 0x7F800000u, 0x7F7FFFFFu, 0xFF800000u, 0x7F7FFFFFu, 0x7FC00000u,
    0x7F7FFFFFu, 0xFFC12345u, 0x7F7FFFFFu, 0x7F800001u, 0x7F7FFFFFu, 0xFFA00001u,
    0xFF7FFFFFu, 0x00000000u, 0xFF7FFFFFu, 0x80000000u, 0xFF7FFFFFu, 0x00000001u,
    0xFF7FFFFFu, 0x80000001u, 0xFF7FFFFFu, 0x007FFFFFu, 0xFF7FFFFFu, 0x00800000u,
    0xFF7FFFFFu, 0x80800000u, 0xFF7FFFFFu, 0x3F800000u, 0xFF7FFFFFu, 0xBF800000u,
    0xFF7FFFFFu, 0x3FC00000u, 0xFF7FFFFFu, 0xC0490FDBu, 0xFF7FFFFFu, 0x7F7FFFFFu,
    0xFF7FFFFFu, 0xFF7FFFFFu, 0xFF7FFFFFu, 0x7F800000u, 0xFF7FFFFFu, 0xFF800000u,
    0xFF7FFFFFu, 0x7FC00000u, 0xFF7FFFFFu, 0xFFC12345u, 0xFF7FFFFFu, 0x7F800001u,
    0xFF7FFFFFu, 0xFFA00001u, 0x7F800000u, 0x00000000u, 0x7F800000u, 0x80000000u,
    0x7F800000u, 0x00000001u, 0x7F800000u, 0x80000001u, 0x7F800000u, 0x007FFFFFu,
    0x7F800000u, 0x00800000u, 0x7F800000u, 0x80800000u, 0x7F800000u, 0x3F800000u,
    0x7F800000u, 0xBF800000u, 0x7F800000u, 0x3FC00000u, 0x7F800000u, 0xC0490FDBu,
    0x7F800000u, 0x7F7FFFFFu, 0x7F800000u, 0xFF7FFFFFu, 0x7F800000u, 0x7F800000u,
    0x7F800000u, 0xFF800000u, 0x7F800000u, 0x7FC00000u, 0x7F800000u, 0xFFC12345u,
    0x7F800000u, 0x7F800001u, 0x7F800000u, 0xFFA00001u, 0xFF800000u, 0x00000000u,
    0xFF800000u, 0x80000000u, 0xFF800000u, 0x00000001u, 0xFF800000u, 0x80000001u,
    0xFF800000u, 0x007FFFFFu, 0xFF800000u, 0x00800000u, 0xFF800000u, 0x80800000u,
    0xFF800000u, 0x3F800000u, 0xFF800000u, 0xBF800000u, 0xFF800000u, 0x3FC00000u,
    0xFF800000u, 0xC0490FDBu, 0xFF800000u, 0x7F7FFFFFu, 0xFF800000u, 0xFF7FFFFFu,
    0xFF800000u, 0x7F800000u, 0xFF800000u, 0xFF800000u, 0xFF800000u, 0x7FC00000u,
    0xFF800000u, 0xFFC12345u, 0xFF800000u, 0x7F800001u, 0xFF800000u, 0xFFA00001u,
    0x7FC00000u, 0x00000000u, 0x7FC00000u, 0x80000000u, 0x7FC00000u, 0x00000001u,
    0x7FC00000u, 0x80000001u, 0x7FC00000u, 0x007FFFFFu, 0x7FC00000u, 0x00800000u,
    0x7FC00000u, 0x80800000u, 0x7FC00000u, 0x3F800000u, 0x7FC00000u, 0xBF800000u,
    0x7FC00000u, 0x3FC00000u, 0x7FC00000u, 0xC0490FDBu, 0x7FC00000u, 0x7F7FFFFFu,
    0x7FC00000u, 0xFF7FFFFFu, 0x7FC00000u, 0x7F800000u, 0x7FC00000u, 0xFF800000u,
    0x7FC00000u, 0x7FC00000u, 0x7FC00000u, 0xFFC12345u, 0x7FC00000u, 0x7F800001u,
    0x7FC00000u, 0xFFA00001u, 0xFFC12345u, 0x00000000u, 0xFFC12345u, 0x80000000u,
    0xFFC12345u, 0x00000001u, 0xFFC12345u, 0x80000001u, 0xFFC12345u, 0x007FFFFFu,
    0xFFC12345u, 0x00800000u, 0xFFC12345u, 0x80800000u, 0xFFC12345u, 0x3F800000u,
    0xFFC12345u, 0xBF800000u, 0xFFC12345u, 0x3FC00000u, 0xFFC12345u, 0xC0490FDBu,
    0xFFC12345u, 0x7F7FFFFFu, 0xFFC12345u, 0xFF7FFFFFu, 0xFFC12345u, 0x7F800000u,
    0xFFC12345u, 0xFF800000u, 0xFFC12345u, 0x7FC00000u, 0xFFC12345u, 0xFFC12345u,
    0xFFC12345u, 0x7F800001u, 0xFFC12345u, 0xFFA00001u, 0x7F800001u, 0x00000000u,
    0x7F800001u, 0x80000000u, 0x7F800001u, 0x00000001u, 0x7F800001u, 0x80000001u,
    0x7F800001u, 0x007FFFFFu, 0x7F800001u, 0x00800000u, 0x7F800001u, 0x80800000u,
    0x7F800001u, 0x3F800000u, 0x7F800001u, 0xBF800000u, 0x7F800001u, 0x3FC00000u,
    0x7F800001u, 0xC0490FDBu, 0x7F800001u, 0x7F7FFFFFu, 0x7F800001u, 0xFF7FFFFFu,
    0x7F800001u, 0x7F800000u, 0x7F800001u, 0xFF800000u, 0x7F800001u, 0x7FC00000u,
    0x7F800001u, 0xFFC12345u, 0x7F800001u, 0x7F800001u, 0x7F800001u, 0xFFA00001u,
    0xFFA00001u, 0x00000000u, 0xFFA00001u, 0x80000000u, 0xFFA00001u, 0x00000001u,
    0xFFA00001u, 0x80000001u, 0xFFA00001u, 0x007FFFFFu, 0xFFA00001u, 0x00800000u,
    0xFFA00001u, 0x80800000u, 0xFFA00001u, 0x3F800000u, 0xFFA00001u, 0xBF800000u,
    0xFFA00001u, 0x3FC00000u, 0xFFA00001u, 0xC0490FDBu, 0xFFA00001u, 0x7F7FFFFFu,
    0xFFA00001u, 0xFF7FFFFFu, 0xFFA00001u, 0x7F800000u, 0xFFA00001u, 0xFF800000u,
    0xFFA00001u, 0x7FC00000u, 0xFFA00001u, 0xFFC12345u, 0xFFA00001u, 0x7F800001u,
    0xFFA00001u, 0xFFA00001u
};
static const uint32_t in1[192] __attribute__((aligned(4))) = {
    0x002C1F03u, 0x61636D5Au, 0xFE25B22Fu, 0x00C00000u, 0x80A80000u, 0x64065FEBu,
    0x3EE30000u, 0x91800000u, 0xDE970B0Bu, 0x7F53C31Au, 0xFF400000u, 0x9E515C1Au,
    0x016C1D04u, 0xFF6EF877u, 0x6A668D50u, 0xC1FE227Du, 0xBF5C8000u, 0xF5ED6C89u,
    0xFE400000u, 0xBF6B9030u, 0x0115BD05u, 0xC60812C7u, 0x5E2FED7Du, 0xF63B62EEu,
    0x1AD23948u, 0x6EC752A1u, 0xFEC50038u, 0xBF66A825u, 0x0026A158u, 0x644229C8u,
    0x126530B9u, 0xF0894DB6u, 0xEDEF7786u, 0x5CFDAC00u, 0xFE79DEA2u, 0x80A3DACAu,
    0xB22C93DFu, 0x46680324u, 0x94ED341Au, 0xBE2AB680u, 0xD0B9B7ECu, 0xF154E17Au,
    0xFE55A540u, 0x1E05C878u, 0x80F6E466u, 0x7F526C12u, 0xA94470CDu, 0xE4E00000u,
    0xCB375209u, 0x566FAA2Bu, 0x7EE1F154u, 0x80933FE5u, 0x8A766169u, 0xE42D0493u,
    0x5917AE2Fu, 0x99EF4297u, 0x7F40D993u, 0x4D9158CFu, 0xFEE66BCDu, 0x3F145198u,
    0x0A12F677u, 0xE4180000u, 0xD340E80Eu, 0xAD0418B0u, 0x003C6592u, 0x6223FACBu,
    0xFF0EB96Au, 0x9E040000u, 0x80E72E25u, 0xE46B1524u, 0x171C9056u, 0x7F48A054u,
    0x030EF517u, 0x3F46BE0Bu, 0xFEA455F4u, 0x80E1C5BDu, 0x01000000u, 0xE418277Du,
    0x9087BF90u, 0x9ADBFAA0u, 0x7F7D6AB2u, 0x879A3072u, 0x7E357000u, 0x00CD85E4u,
    0x806A1000u, 0xFF4C4361u, 0x53BC380Du, 0x0F127000u, 0x3F755BFFu, 0x7F73A2AEu,
    0x7E9BE53Eu, 0x00D462E6u, 0x00648147u, 0x640FF444u, 0x8024D835u, 0x8224B787u,
    0x7B0259E2u, 0x821B0E18u, 0xFE683000u, 0xBF0EF31Bu, 0x324F141Eu, 0x4678BFBAu,
    0x3F7116A4u, 0x9896F13Bu, 0x8A922800u, 0x9A8E03C7u, 0x7EC1B8B2u, 0x9E568868u,
    0x8083F400u, 0xE42D33CDu, 0x3718350Au, 0x32330CA9u, 0xB5B85CC8u, 0x40130981u,
    0x7E51F327u, 0x0086D47Au, 0x81052C00u, 0xC60E1F75u, 0x3F452CB5u, 0x0FE80C89u,
    0xD80D5980u, 0x481FE6CFu, 0x7E6CED09u, 0x3F6E3713u, 0x007DE9D0u, 0xC6791F70u,
    0x80400000u, 0x3FD7C13Eu, 0x4A5DE9B2u, 0x942E0000u, 0x7EFE3504u, 0xBF000000u,
    0x01613600u, 0x46000000u, 0x0080DEB0u, 0x37A92A0Au, 0x80E86CD7u, 0x22D3FB00u,
    0x7F45380Bu, 0x9E780000u, 0x0A12C758u, 0x7F44E458u, 0xBF3B8000u, 0xF99DCFF9u,
    0x02D5CF91u, 0xEE714480u, 0x7E2B0000u, 0x1E233546u, 0x8133830Au, 0xE4264C00u,
    0x8053EFA3u, 0xDD44B3CFu, 0x805563F8u, 0x2DC978DDu, 0x7EFB0000u, 0x1E62B191u,
    0x00BE6071u, 0xC6170CC0u, 0x3FA5CF31u, 0xDF67323Eu, 0x6E280000u, 0x3EF4AD18u,
    0x7E6E7A88u, 0x9E03709Fu, 0x01117C80u, 0xFF280000u, 0xDACCF895u, 0x7EC35D2Au,
    0x454578C8u, 0xA8498974u, 0x7E6AA52Au, 0x80B60F2Du, 0x0095DAA0u, 0xFF77A5E0u,
    0xD77152BEu, 0x80A138DCu, 0x8006A796u, 0xF11427C1u, 0xFF105D02u, 0xBF239ABFu,
    0x012720F7u, 0x64600000u, 0x40BC2432u, 0x005CCAE7u, 0xE7018000u, 0x00B53BBBu,
    0x7E76D85Bu, 0xBF71CD05u, 0x8A580000u, 0x642E6800u, 0xFE818641u, 0x3FDA0000u
};
static const uint32_t in2[48] __attribute__((aligned(4))) = {
    0x002C1F03u, 0x61636D5Au, 0xFE25B22Fu, 0x00C00000u, 0x80A80000u, 0x64065FEBu,
    0x3EE30000u, 0x91800000u, 0xDE970B0Bu, 0x7F53C31Au, 0xFF400000u, 0x9E515C1Au,
    0x016C1D04u, 0xFF6EF877u, 0x6A668D50u, 0xC1FE227Du, 0xBF5C8000u, 0xF5ED6C89u,
    0xFE400000u, 0xBF6B9030u, 0x0115BD05u, 0xC60812C7u, 0x5E2FED7Du, 0xF63B62EEu,
    0x1AD23948u, 0x6EC752A1u, 0xFEC50038u, 0xBF66A825u, 0x0026A158u, 0x644229C8u,
    0x126530B9u, 0xF0894DB6u, 0xEDEF7786u, 0x5CFDAC00u, 0xFE79DEA2u, 0x80A3DACAu,
    0xB22C93DFu, 0x46680324u, 0x94ED341Au, 0xBE2AB680u, 0xD0B9B7ECu, 0xF154E17Au,
    0xFE55A540u, 0x1E05C878u, 0x80F6E466u, 0x7F526C12u, 0xA94470CDu, 0xE4E00000u
};


int main(void)
{
    /* ---- CASE 01 [edge] rne: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[1];
        for (int i = 0; i < 361; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfdiv.s ft3,ft0,ft1,rne\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 1;

    /* ---- CASE 02 [edge] rtz: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[723];
        for (int i = 0; i < 361; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfdiv.s ft3,ft0,ft1,rtz\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 2;

    /* ---- CASE 03 [edge] rdn: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[1445];
        for (int i = 0; i < 361; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfdiv.s ft3,ft0,ft1,rdn\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] rup: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[2167];
        for (int i = 0; i < 361; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfdiv.s ft3,ft0,ft1,rup\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] rmm: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[2889];
        for (int i = 0; i < 361; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfdiv.s ft3,ft0,ft1,rmm\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 5;

    /* ---- CASE 06 [normal] rne: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[3611];
        for (int i = 0; i < 96; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfdiv.s ft3,ft0,ft1,rne\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 6;

    /* ---- CASE 07 [normal] rtz: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[3803];
        for (int i = 0; i < 96; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfdiv.s ft3,ft0,ft1,rtz\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 7;

    /* ---- CASE 08 [normal] rdn: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[3995];
        for (int i = 0; i < 96; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfdiv.s ft3,ft0,ft1,rdn\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 8;

    /* ---- CASE 09 [normal] rup: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[4187];
        for (int i = 0; i < 96; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfdiv.s ft3,ft0,ft1,rup\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 9;

    /* ---- CASE 10 [normal] rmm: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[4379];
        for (int i = 0; i < 96; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfdiv.s ft3,ft0,ft1,rmm\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 10;

    /* ---- CASE 11 [normal] rm = dyn, frm = rne: 24 cap ngau nhien ---- */
    {
        const uint32_t *p = in2; uint32_t *o = &ct_out[4571];
        __asm__ volatile("fsrm %0" :: "r"(0));
        for (int i = 0; i < 24; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfdiv.s ft3,ft0,ft1\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 11;

    /* ---- CASE 12 [normal] rm = dyn, frm = rtz: 24 cap ngau nhien ---- */
    {
        const uint32_t *p = in2; uint32_t *o = &ct_out[4619];
        __asm__ volatile("fsrm %0" :: "r"(1));
        for (int i = 0; i < 24; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfdiv.s ft3,ft0,ft1\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 12;

    /* ---- CASE 13 [normal] rm = dyn, frm = rdn: 24 cap ngau nhien ---- */
    {
        const uint32_t *p = in2; uint32_t *o = &ct_out[4667];
        __asm__ volatile("fsrm %0" :: "r"(2));
        for (int i = 0; i < 24; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfdiv.s ft3,ft0,ft1\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 13;

    /* ---- CASE 14 [normal] rm = dyn, frm = rup: 24 cap ngau nhien ---- */
    {
        const uint32_t *p = in2; uint32_t *o = &ct_out[4715];
        __asm__ volatile("fsrm %0" :: "r"(3));
        for (int i = 0; i < 24; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfdiv.s ft3,ft0,ft1\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 14;

    /* ---- CASE 15 [normal] rm = dyn, frm = rmm: 24 cap ngau nhien ---- */
    {
        const uint32_t *p = in2; uint32_t *o = &ct_out[4763];
        __asm__ volatile("fsrm %0" :: "r"(4));
        for (int i = 0; i < 24; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfdiv.s ft3,ft0,ft1\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 15;
    return 0;
}
