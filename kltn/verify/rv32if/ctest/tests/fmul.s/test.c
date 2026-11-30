/* =============================================================================
 * Test C lenh : fmul.s
 * Nhom lenh   : RV32F tinh toan co lam tron
 * Cu phap     : fmul.s fd, fs1, fs2, rm
 * Ngu nghia   : fd = fs1 * fs2, lam tron theo rm (tinh) hoac frm (dyn); fflags NV/DZ/OF/UF/NX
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
    0x00D47BE3u, 0x3FE0FF83u, 0x7E688000u, 0x7F026B27u, 0x3256AFC9u, 0x8D467924u,
    0x806B3A15u, 0xF34BCA31u, 0x220A1695u, 0x274B9933u, 0xFF44AE00u, 0xFE7882A5u,
    0x810A88E8u, 0x0019E9C3u, 0xE8F02365u, 0x00C00CC1u, 0x08000000u, 0xCC7E6FBDu,
    0x7E11FBCCu, 0x403BCCADu, 0x0A76FDE2u, 0x80892BAAu, 0x1676D7F7u, 0x9A9D38F9u,
    0x00F12400u, 0x6AA49707u, 0x7F1B3A71u, 0x402927AFu, 0x8052D67Au, 0x80320000u,
    0x17A3BB1Eu, 0xD6EF1829u, 0xD1C54330u, 0xE9F86CD8u, 0xFF7A4D9Cu, 0x7E6FCCC1u,
    0x3250BBF9u, 0x80F03F54u, 0xF43DB646u, 0xA357B382u, 0x77A00000u, 0xA93F6669u,
    0xFED26342u, 0xBFD873D8u, 0xB2500000u, 0x00200000u, 0xE0E39EDFu, 0x7F3D7C41u,
    0xEBC40000u, 0x3CA9C000u, 0x7F5B3373u, 0xFF04CB38u, 0x32411BCDu, 0x80ED9CFAu,
    0x66246142u, 0x0050AD2Fu, 0x78ACD64Du, 0xACEEEA07u, 0x7F10E48Eu, 0xC069D400u,
    0x80DD8433u, 0x80BB0000u, 0x3E60F8B2u, 0xC019E390u, 0x8074F7B5u, 0x4063D800u,
    0xFF547120u, 0x7E443ABAu, 0x80BB8A06u, 0x804AB4AAu, 0xD25B9A55u, 0xE4114F30u,
    0x5B7D79CFu, 0x08B69F05u, 0x7EE1D02Fu, 0xBFB5FA4Cu, 0x016354AAu, 0x00CC24C0u,
    0xFF12FBABu, 0x987582D2u, 0x3E15CC3Cu, 0x80686D89u, 0xFF676FF3u, 0xC03EF649u,
    0x8164E41Au, 0x00245CE8u, 0x787854F6u, 0x0D06B35Eu, 0xB5965E1Du, 0xC099F6FDu,
    0x7F1AB0D1u, 0xE47786DFu, 0x0105D851u, 0x80D0D182u, 0x6D8FB3D8u, 0xA42224E0u,
    0x262A6100u, 0xCF48A552u, 0xFF75D448u, 0xFE53AF6Au, 0x8175C5D2u, 0x008EE38Eu,
    0x430FE6BAu, 0x9A50C700u, 0xA519C19Cu, 0x574F7E14u, 0xFE30E14Du, 0x7E35B901u,
    0x8A022166u, 0x0D7B7C33u, 0xABAE4400u, 0x201F9C0Bu, 0xF789ABB0u, 0x03D7F94Eu,
    0xFF4748F4u, 0xFF5F5D91u, 0x3274EA00u, 0x00E3E2FFu, 0x0DCB5752u, 0x5950FFF1u,
    0xFB3E83D9u, 0x007C6819u, 0x7EC62EAFu, 0x3FE531D6u, 0x8A056DB3u, 0x008F4797u,
    0x27CB0146u, 0x80303851u, 0x9B912CB1u, 0x456DDE52u, 0xFE8F2000u, 0xBF8D8200u,
    0x8A266000u, 0x80C31304u, 0xF6FF75BAu, 0xBF59F356u, 0xB70F5B87u, 0x00F85C1Eu,
    0x7E00FA38u, 0x3FD22E06u, 0x00CFB000u, 0x006EECA5u, 0x617301FFu, 0x16400000u,
    0xF17C71E6u, 0x12960192u, 0x7F448B49u, 0xFE643A43u, 0x0A2F3684u, 0x9E3B4366u,
    0x3E2C556Eu, 0xE441B486u, 0xA580C6AAu, 0x21254BF0u, 0x7E2FEFF7u, 0x7F30CF23u,
    0x80BCC900u, 0x80634F7Bu, 0xBE556427u, 0xCA183F02u, 0x6ACE4512u, 0x3EAAC4ACu,
    0xFEBC144Eu, 0xFF57CA24u, 0x0A096C79u, 0x8D016070u, 0xC7406000u, 0x802AB5CEu,
    0x3FF29000u, 0x3FB1381Du, 0x7E9343C6u, 0xFF4DE020u, 0x32563F9Eu, 0x8049D3CBu,
    0xBBB091F4u, 0xD3A40000u, 0x2DE33E8Bu, 0x5D0061C6u, 0xFE6D544Bu, 0xC00801B4u,
    0x01663EA9u, 0x00E20EF4u, 0x9819C899u, 0x19F6CA08u, 0x3D1D0609u, 0x4010CD41u,
    0x7F583427u, 0xC031DA0Cu, 0x0A123691u, 0x807EA50Au, 0xEF978FABu, 0xDCBB96FAu
};
static const uint32_t in2[48] __attribute__((aligned(4))) = {
    0x00D47BE3u, 0x3FE0FF83u, 0x7E688000u, 0x7F026B27u, 0x3256AFC9u, 0x8D467924u,
    0x806B3A15u, 0xF34BCA31u, 0x220A1695u, 0x274B9933u, 0xFF44AE00u, 0xFE7882A5u,
    0x810A88E8u, 0x0019E9C3u, 0xE8F02365u, 0x00C00CC1u, 0x08000000u, 0xCC7E6FBDu,
    0x7E11FBCCu, 0x403BCCADu, 0x0A76FDE2u, 0x80892BAAu, 0x1676D7F7u, 0x9A9D38F9u,
    0x00F12400u, 0x6AA49707u, 0x7F1B3A71u, 0x402927AFu, 0x8052D67Au, 0x80320000u,
    0x17A3BB1Eu, 0xD6EF1829u, 0xD1C54330u, 0xE9F86CD8u, 0xFF7A4D9Cu, 0x7E6FCCC1u,
    0x3250BBF9u, 0x80F03F54u, 0xF43DB646u, 0xA357B382u, 0x77A00000u, 0xA93F6669u,
    0xFED26342u, 0xBFD873D8u, 0xB2500000u, 0x00200000u, 0xE0E39EDFu, 0x7F3D7C41u
};


int main(void)
{
    /* ---- CASE 01 [edge] rne: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[1];
        for (int i = 0; i < 361; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfmul.s ft3,ft0,ft1,rne\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 1;

    /* ---- CASE 02 [edge] rtz: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[723];
        for (int i = 0; i < 361; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfmul.s ft3,ft0,ft1,rtz\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 2;

    /* ---- CASE 03 [edge] rdn: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[1445];
        for (int i = 0; i < 361; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfmul.s ft3,ft0,ft1,rdn\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] rup: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[2167];
        for (int i = 0; i < 361; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfmul.s ft3,ft0,ft1,rup\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] rmm: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[2889];
        for (int i = 0; i < 361; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfmul.s ft3,ft0,ft1,rmm\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 5;

    /* ---- CASE 06 [normal] rne: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[3611];
        for (int i = 0; i < 96; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfmul.s ft3,ft0,ft1,rne\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 6;

    /* ---- CASE 07 [normal] rtz: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[3803];
        for (int i = 0; i < 96; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfmul.s ft3,ft0,ft1,rtz\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 7;

    /* ---- CASE 08 [normal] rdn: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[3995];
        for (int i = 0; i < 96; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfmul.s ft3,ft0,ft1,rdn\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 8;

    /* ---- CASE 09 [normal] rup: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[4187];
        for (int i = 0; i < 96; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfmul.s ft3,ft0,ft1,rup\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 9;

    /* ---- CASE 10 [normal] rmm: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[4379];
        for (int i = 0; i < 96; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfmul.s ft3,ft0,ft1,rmm\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfmul.s ft3,ft0,ft1\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfmul.s ft3,ft0,ft1\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfmul.s ft3,ft0,ft1\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfmul.s ft3,ft0,ft1\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfmul.s ft3,ft0,ft1\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 15;
    return 0;
}
