/* =============================================================================
 * Test C lenh : fsub.s
 * Nhom lenh   : RV32F tinh toan co lam tron
 * Cu phap     : fsub.s fd, fs1, fs2, rm
 * Ngu nghia   : fd = fs1 - fs2, lam tron theo rm (tinh) hoac frm (dyn); fflags NV/DZ/OF/UF/NX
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
    0x618F3070u, 0x618F3077u, 0xFECE2E93u, 0x645374BDu, 0x0A6B4687u, 0x1E662F26u,
    0x61E80000u, 0xFE35FE12u, 0xBED00000u, 0xBED00007u, 0xFF36E4FFu, 0xFE3F73EAu,
    0x01308C31u, 0x1E2F0F7Du, 0x803CD708u, 0x005E10B6u, 0xCE75DBB1u, 0xCE75DBB1u,
    0x7E05276Eu, 0x7F740000u, 0x00D2ACF7u, 0x80093889u, 0x63C00000u, 0x79800000u,
    0xDBEE4C00u, 0xDBEE4C03u, 0xFE54372Au, 0x7F005772u, 0x814E1F1Du, 0x0D12E111u,
    0x5F801F0Du, 0x8063BAA6u, 0x3F314000u, 0x3F314006u, 0xFE3C1CF8u, 0xC025964Fu,
    0x0102CE2Cu, 0x805FD334u, 0xB2D79EE8u, 0x43415353u, 0x1B802000u, 0x1B802005u,
    0xFF06574Eu, 0xE443BDB9u, 0x80DCDB5Au, 0x00B65F2Cu, 0x80BE66C0u, 0x80E19000u,
    0xA983524Bu, 0xA9835249u, 0xFEEC0000u, 0xFE466267u, 0x0149461Au, 0x0D1BAD58u,
    0xC0AFF442u, 0xE41C80A7u, 0x142A2F97u, 0x142A2F93u, 0xFE5BB000u, 0xFE61AC29u,
    0x816B5000u, 0x9E498000u, 0x00A10921u, 0x3E6805D3u, 0xD380E548u, 0xD380E54Au,
    0x7EA6742Au, 0x3F880000u, 0x005F9384u, 0x1E1ED39Cu, 0xF8180000u, 0xD8128830u,
    0xA0E3FB0Cu, 0xA0E3FB0Eu, 0x7E128EEBu, 0xFF76132Du, 0xB22DB86Cu, 0x004F8CBAu,
    0xB9362A35u, 0x3F9CCC24u, 0x803BCD34u, 0x803BCD35u, 0x7F07A400u, 0x406189E3u,
    0x0A4B7BC5u, 0x9E12BB83u, 0xBF5B6A8Du, 0x00416D58u, 0xE047EB5Du, 0xE047EB59u,
    0xFF334000u, 0xE4054E5Du, 0xB25D74CEu, 0x9E41BC61u, 0xFF0CACE2u, 0xDCBD480Au,
    0x44120000u, 0x44120000u, 0x7EF1EA64u, 0xE44F48A7u, 0x00920000u, 0x002619F1u,
    0xD7D03000u, 0xC0B48A01u, 0x3643DBF6u, 0x3643DBF7u, 0xFEFB4648u, 0xFE200000u,
    0x3241A04Du, 0x80FC3B8Fu, 0xD5866D22u, 0xB2810A12u, 0x1051848Au, 0x1051848Bu,
    0xFEFF7817u, 0xFF540013u, 0x015229B1u, 0x0D5AFF69u, 0xD416C61Fu, 0x30400000u,
    0x000DE82Bu, 0x000DE82Bu, 0xFF064CFFu, 0xFE5B6AF7u, 0x8A5C7F6Cu, 0x005D53A7u,
    0x7F34A581u, 0x3E0310B5u, 0x4CF4A0B6u, 0x4CF4A0B1u, 0x7E363773u, 0xFE45FB39u,
    0x80D6B226u, 0x8083814Au, 0x40607313u, 0xC044A433u, 0xCE7687E4u, 0xCE7687E6u,
    0xFEEC5D41u, 0xFF1283A2u, 0x0A37B5F6u, 0x800D627Au, 0x37928000u, 0xD880EAC8u,
    0x7F54EA0Bu, 0x7F54EA08u, 0x7ED912FBu, 0x7F7268C1u, 0x3246A6C0u, 0x9E480947u,
    0xCA0A9E2Cu, 0xE3D369A7u, 0xCDAE7A24u, 0xCDAE7A21u, 0xFE4EDD09u, 0xFE251500u,
    0xB235849Eu, 0x1E2E6DEDu, 0xC0F6C530u, 0x67F5A71Fu, 0xB795FDD5u, 0xB795FDD1u,
    0x7E2747EFu, 0x7F37D442u, 0x002A090Au, 0x80D09D97u, 0x4B00E65Au, 0x3F260000u,
    0x3D14CC4Cu, 0x3D14CC48u, 0xFE795F03u, 0xE453728Eu, 0x809C0000u, 0x8D56174Fu,
    0x4929F446u, 0x23CA7E90u, 0x719DFEEBu, 0x719DFEEDu, 0x7EDC2E54u, 0x4025DFE8u,
    0x012774BBu, 0x80DDA1ABu, 0x972FD84Fu, 0x68ED32BAu, 0xD6B623D2u, 0xD6B623D3u,
    0x7E23A667u, 0xBFACFF66u, 0x0A000000u, 0x00896363u, 0xFF120000u, 0x0049E400u
};
static const uint32_t in2[48] __attribute__((aligned(4))) = {
    0x618F3070u, 0x618F3077u, 0xFECE2E93u, 0x645374BDu, 0x0A6B4687u, 0x1E662F26u,
    0x61E80000u, 0xFE35FE12u, 0xBED00000u, 0xBED00007u, 0xFF36E4FFu, 0xFE3F73EAu,
    0x01308C31u, 0x1E2F0F7Du, 0x803CD708u, 0x005E10B6u, 0xCE75DBB1u, 0xCE75DBB1u,
    0x7E05276Eu, 0x7F740000u, 0x00D2ACF7u, 0x80093889u, 0x63C00000u, 0x79800000u,
    0xDBEE4C00u, 0xDBEE4C03u, 0xFE54372Au, 0x7F005772u, 0x814E1F1Du, 0x0D12E111u,
    0x5F801F0Du, 0x8063BAA6u, 0x3F314000u, 0x3F314006u, 0xFE3C1CF8u, 0xC025964Fu,
    0x0102CE2Cu, 0x805FD334u, 0xB2D79EE8u, 0x43415353u, 0x1B802000u, 0x1B802005u,
    0xFF06574Eu, 0xE443BDB9u, 0x80DCDB5Au, 0x00B65F2Cu, 0x80BE66C0u, 0x80E19000u
};


int main(void)
{
    /* ---- CASE 01 [edge] rne: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[1];
        for (int i = 0; i < 361; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfsub.s ft3,ft0,ft1,rne\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 1;

    /* ---- CASE 02 [edge] rtz: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[723];
        for (int i = 0; i < 361; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfsub.s ft3,ft0,ft1,rtz\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 2;

    /* ---- CASE 03 [edge] rdn: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[1445];
        for (int i = 0; i < 361; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfsub.s ft3,ft0,ft1,rdn\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] rup: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[2167];
        for (int i = 0; i < 361; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfsub.s ft3,ft0,ft1,rup\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] rmm: moi cap trong 19 gia tri dac biet (+-0, subnormal, +-max, +-inf, qNaN, sNaN, payload) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[2889];
        for (int i = 0; i < 361; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfsub.s ft3,ft0,ft1,rmm\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 5;

    /* ---- CASE 06 [normal] rne: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[3611];
        for (int i = 0; i < 96; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfsub.s ft3,ft0,ft1,rne\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 6;

    /* ---- CASE 07 [normal] rtz: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[3803];
        for (int i = 0; i < 96; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfsub.s ft3,ft0,ft1,rtz\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 7;

    /* ---- CASE 08 [normal] rdn: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[3995];
        for (int i = 0; i < 96; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfsub.s ft3,ft0,ft1,rdn\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 8;

    /* ---- CASE 09 [normal] rup: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[4187];
        for (int i = 0; i < 96; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfsub.s ft3,ft0,ft1,rup\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 9;

    /* ---- CASE 10 [normal] rmm: 96 cap co chu dich (triet tieu, gan tran so, ket qua subnormal) + ngau nhien ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[4379];
        for (int i = 0; i < 96; i++, p += 2, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfsub.s ft3,ft0,ft1,rmm\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfsub.s ft3,ft0,ft1\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfsub.s ft3,ft0,ft1\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfsub.s ft3,ft0,ft1\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfsub.s ft3,ft0,ft1\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("fmv.w.x ft0,%2\n\tfmv.w.x ft1,%3\n\tcsrw fflags,zero\n\tfsub.s ft3,ft0,ft1\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]), "r"(p[1]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 15;
    return 0;
}
