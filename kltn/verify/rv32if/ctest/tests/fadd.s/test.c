/* =============================================================================
 * Test C lenh : fadd.s
 * Nhom lenh   : RV32F tinh toan co lam tron
 * Cu phap     : fadd.s fd, fs1, fs2, rm
 * Ngu nghia   : fd = fs1 + fs2, lam tron theo rm (tinh) hoac frm (dyn); fflags NV/DZ/OF/UF/NX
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
    0xB9EE8FD3u, 0x39EE8FD3u, 0xFF7808DAu, 0xBF9DF18Au, 0x0A431B33u, 0x9E7B22ABu,
    0xF7706000u, 0x84F06B3Fu, 0x3FDD5FFCu, 0xBFDD5FF8u, 0x7EDEC69Au, 0x7E5AD3A1u,
    0x00B00000u, 0x0D51F10Eu, 0xE4FBCCBFu, 0x89371C3Au, 0x507ACF59u, 0xD07ACF5Fu,
    0xFE524843u, 0xC015F060u, 0x81374067u, 0x8082D1CFu, 0xD8FE832Du, 0x40500000u,
    0x3E8BD687u, 0xBE8BD686u, 0xFEB1E000u, 0xFE6DD249u, 0x8152EF14u, 0x80342634u,
    0xEE7A9752u, 0x406CEA9Eu, 0x3ED797E7u, 0xBED797E3u, 0xFF0BE97Eu, 0xE47902A7u,
    0x8A100000u, 0x0D68D15Cu, 0x65F7BE1Eu, 0x3EB7D31Au, 0x7F75766Cu, 0xFF75766Eu,
    0x7F33972Bu, 0x4039E22Bu, 0x323A4E00u, 0x1E13512Fu, 0x80A74120u, 0xE7600000u,
    0xC04EB2CFu, 0x404EB2CAu, 0xFE8B4000u, 0xFE469BC9u, 0x0A000000u, 0x0D400000u,
    0x24CA8B67u, 0x07A0D1ADu, 0xE16403E7u, 0x616403E5u, 0x7F5F0E4Du, 0x7E68CA1Au,
    0x00D7D559u, 0x80B3A000u, 0x2F197ADDu, 0x79614CC6u, 0x1425F216u, 0x9425F215u,
    0x7E1239D3u, 0x7F7B2CF0u, 0x8001C7FDu, 0x0D0B94EDu, 0x2F8D14D5u, 0x95000000u,
    0x80510A6Au, 0x00510A68u, 0xFE890EF5u, 0x641A6D5Fu, 0x32312905u, 0x8D0F8000u,
    0x707B97DDu, 0x8075F853u, 0x7279707Cu, 0xF279707Cu, 0x7E845193u, 0x643EE610u,
    0x3255E4D9u, 0x9E210000u, 0xB8496000u, 0x618CC4D4u, 0x00161A69u, 0x80161A6Au,
    0xFEC00000u, 0x406026FAu, 0x0119C126u, 0x0D2D4A89u, 0x720AC2E2u, 0x3AD7B9DAu,
    0x6F081FD9u, 0xEF081FDBu, 0xFF368B86u, 0x7E7AA751u, 0x0107B7F4u, 0x1E073577u,
    0xB0DB2670u, 0x505E52F2u, 0xC11D16ECu, 0x411D16EAu, 0x7E2FF400u, 0x404F6DA1u,
    0x326E24E4u, 0x9E5BAF23u, 0xA42C5500u, 0x403A2F87u, 0x457C4000u, 0xC57C4001u,
    0xFE038800u, 0xFF4AE0B2u, 0x01439EC6u, 0x8D43D0EEu, 0xFF74BB3Du, 0x57CFE30Bu,
    0x6F89A072u, 0xEF89A076u, 0x7F620000u, 0xE402E000u, 0x00858B9Cu, 0x1E4D6116u,
    0x915E6000u, 0xC3AA9DA4u, 0x7332DEC3u, 0xF332DEC2u, 0x7F1D3276u, 0xC050F2FAu,
    0x8A3EBCFDu, 0x1E36E2E9u, 0x86FEE9F9u, 0xC03BAC00u, 0xA7200000u, 0x27200000u,
    0x7E060000u, 0x3FB980C6u, 0x3242BEA9u, 0x0076AB14u, 0x861AD18Au, 0x00549197u,
    0x3F108412u, 0xBF108413u, 0x7F14FCF9u, 0x6453EED0u, 0x0095D216u, 0x80BF1A1Fu,
    0x3D4D9981u, 0x72CEF400u, 0x1CE706A0u, 0x9CE706A6u, 0xFF3179DCu, 0x7F581A43u,
    0x00AF7B83u, 0x1E2EE167u, 0x6C164737u, 0xFA2764BAu, 0x6C044B3Au, 0xEC044B38u,
    0xFE5C5055u, 0x402A8A86u, 0xB21D5F41u, 0x1E54D519u, 0xBE639780u, 0x5943200Fu,
    0x007B858Du, 0x807B858Au, 0x7F61A000u, 0x7E238038u, 0x0A4B8B3Du, 0x1E580000u,
    0x5EF0507Fu, 0x40B5C000u, 0x23F00000u, 0xA3F00006u, 0x7ECD2397u, 0x3FEA1FA5u,
    0x0054FAACu, 0x9E325138u, 0x00000001u, 0x58F3D18Eu, 0xA289676Au, 0x22896768u,
    0xFEE76200u, 0xE4699473u, 0x813CF924u, 0x801455FEu, 0xC0E01F08u, 0x6DD2198Du
};
static const uint32_t in2[48] __attribute__((aligned(4))) = {
    0xB9EE8FD3u, 0x39EE8FD3u, 0xFF7808DAu, 0xBF9DF18Au, 0x0A431B33u, 0x9E7B22ABu,
    0xF7706000u, 0x84F06B3Fu, 0x3FDD5FFCu, 0xBFDD5FF8u, 0x7EDEC69Au, 0x7E5AD3A1u,
    0x00B00000u, 0x0D51F10Eu, 0xE4FBCCBFu, 0x89371C3Au, 0x507ACF59u, 0xD07ACF5Fu,
    0xFE524843u, 0xC015F060u, 0x81374067u, 0x8082D1CFu, 0xD8FE832Du, 0x40500000u,
    0x3E8BD687u, 0xBE8BD686u, 0xFEB1E000u, 0xFE6DD249u, 0x8152EF14u, 0x80342634u,
    0xEE7A9752u, 0x406CEA9Eu, 0x3ED797E7u, 0xBED797E3u, 0xFF0BE97Eu, 0xE47902A7u,
    0x8A100000u, 0x0D68D15Cu, 0x65F7BE1Eu, 0x3EB7D31Au, 0x7F75766Cu, 0xFF75766Eu,
    0x7F33972Bu, 0x4039E22Bu, 0x323A4E00u, 0x1E13512Fu, 0x80A74120u, 0xE7600000u
};


int main(void)
{
    /* ---- CASE 01 [edge] rne: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[1];
        for (int i = 0; i < 361; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfadd.s ft3,ft0,ft1,rne\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 1;

    /* ---- CASE 02 [edge] rtz: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[723];
        for (int i = 0; i < 361; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfadd.s ft3,ft0,ft1,rtz\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 2;

    /* ---- CASE 03 [edge] rdn: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[1445];
        for (int i = 0; i < 361; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfadd.s ft3,ft0,ft1,rdn\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] rup: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[2167];
        for (int i = 0; i < 361; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfadd.s ft3,ft0,ft1,rup\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] rmm: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[2889];
        for (int i = 0; i < 361; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfadd.s ft3,ft0,ft1,rmm\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 5;

    /* ---- CASE 06 [normal] rne: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[3611];
        for (int i = 0; i < 96; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfadd.s ft3,ft0,ft1,rne\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 6;

    /* ---- CASE 07 [normal] rtz: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[3803];
        for (int i = 0; i < 96; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfadd.s ft3,ft0,ft1,rtz\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 7;

    /* ---- CASE 08 [normal] rdn: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[3995];
        for (int i = 0; i < 96; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfadd.s ft3,ft0,ft1,rdn\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 8;

    /* ---- CASE 09 [normal] rup: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[4187];
        for (int i = 0; i < 96; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfadd.s ft3,ft0,ft1,rup\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 9;

    /* ---- CASE 10 [normal] rmm: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[4379];
        for (int i = 0; i < 96; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfadd.s ft3,ft0,ft1,rmm\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfadd.s ft3,ft0,ft1\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfadd.s ft3,ft0,ft1\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfadd.s ft3,ft0,ft1\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfadd.s ft3,ft0,ft1\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfadd.s ft3,ft0,ft1\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 15;
    return 0;
}
