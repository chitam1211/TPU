/* =============================================================================
 * Test C lenh : fcvt.wu.s
 * Nhom lenh   : RV32F doi so thuc -> so nguyen
 * Cu phap     : fcvt.wu.s rd, fs1, rm
 * Ngu nghia   : rd = uint32(round(fs1)); NaN/vuot -> 2^32-1 / 0 + NV; khong dung -> NX
 * Danh sach case (10 case, 1010 diem kiem tra):
 *   01 [normal] rne: dac biet + bien +-2^31, 2^32, +-0.5/1.5/2.5 (tie), so ngau nhien quanh 1..2^31
 *   02 [edge  ] rtz: dac biet + bien +-2^31, 2^32, +-0.5/1.5/2.5 (tie), so ngau nhien quanh 1..2^31
 *   03 [edge  ] rdn: dac biet + bien +-2^31, 2^32, +-0.5/1.5/2.5 (tie), so ngau nhien quanh 1..2^31
 *   04 [edge  ] rup: dac biet + bien +-2^31, 2^32, +-0.5/1.5/2.5 (tie), so ngau nhien quanh 1..2^31
 *   05 [edge  ] rmm: dac biet + bien +-2^31, 2^32, +-0.5/1.5/2.5 (tie), so ngau nhien quanh 1..2^31
 *   06 [normal] rm = dyn, frm = rne
 *   07 [normal] rm = dyn, frm = rtz
 *   08 [normal] rm = dyn, frm = rdn
 *   09 [normal] rm = dyn, frm = rup
 *   10 [normal] rm = dyn, frm = rmm
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi trong
 * expect.json, so sanh bang verify/rv32if/ctest/tools/run_rv32if_ctests.py.
 * FILE SINH TU DONG boi verify/rv32if/ctest/tools/gen_rv32if_ctests.py - sua o generator.
 * ============================================================================= */
#include <stdint.h>

uint32_t ct_out[1011] __attribute__((aligned(16)));
static const uint32_t in0[75] __attribute__((aligned(4))) = {
    0x00000000u, 0x80000000u, 0x00000001u, 0x80000001u, 0x007FFFFFu, 0x00800000u,
    0x80800000u, 0x3F800000u, 0xBF800000u, 0x3FC00000u, 0xC0490FDBu, 0x7F7FFFFFu,
    0xFF7FFFFFu, 0x7F800000u, 0xFF800000u, 0x7FC00000u, 0xFFC12345u, 0x7F800001u,
    0xFFA00001u, 0x4F000000u, 0x4EFFFFFFu, 0xCF000000u, 0xCF000001u, 0x4F800000u,
    0x4F7FFFFFu, 0x3F000000u, 0xBF000000u, 0x3FC00000u, 0xBFC00000u, 0x40200000u,
    0xC0200000u, 0x3EFFFFFFu, 0xBF800000u, 0x3F7FFFFFu, 0xBF7FFFFFu, 0x40100000u,
    0xCEEF93A8u, 0x43C00000u, 0x438D0500u, 0xBF58AAFFu, 0x4F7433DDu, 0x4E82831Du,
    0xBFD03998u, 0x3F444768u, 0x4FB1E000u, 0x4ECF64A0u, 0xCFBEFE76u, 0x3FC0FE00u,
    0xCFEB95AEu, 0x3F61D97Bu, 0x4F800000u, 0x4F0053E6u, 0xCEC4D1D9u, 0xCF42D1FBu,
    0x4FA1F91Du, 0xBF2691E9u, 0x43C3F6EEu, 0xCFEF83E2u, 0x3FDE7591u, 0x3F479E97u,
    0x4E987857u, 0x43FE5F6Au, 0x4ED1A31Du, 0xC06BFDDFu, 0xCF6FB65Du, 0xCE81CA2Cu,
    0xC0113B2Eu, 0xCB6233F4u, 0xBF7B1EA2u, 0x4B1A09EEu, 0xCF8734E6u, 0xCEA782CDu,
    0x4F580000u, 0xCB4F7A13u, 0x3FC66195u
};
static const uint32_t in1[26] __attribute__((aligned(4))) = {
    0x4F000000u, 0x4EFFFFFFu, 0xCF000000u, 0xCF000001u, 0x4F800000u, 0x4F7FFFFFu,
    0x3F000000u, 0xBF000000u, 0x3FC00000u, 0xBFC00000u, 0x40200000u, 0xC0200000u,
    0x3EFFFFFFu, 0xBF800000u, 0x3F7FFFFFu, 0xBF7FFFFFu, 0x40100000u, 0xCEEF93A8u,
    0x43C00000u, 0x438D0500u, 0xBF58AAFFu, 0x4F7433DDu, 0x4E82831Du, 0xBFD03998u,
    0x3F444768u, 0x4FB1E000u
};


int main(void)
{
    /* ---- CASE 01 [normal] rne: dac biet + bien +-2^31, 2^32, +-0.5/1.5/2.5 (tie), so ngau nhien quanh 1..2^31 ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[1];
        for (int i = 0; i < 75; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfcvt.wu.s %0,ft0,rne\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 1;

    /* ---- CASE 02 [edge] rtz: dac biet + bien +-2^31, 2^32, +-0.5/1.5/2.5 (tie), so ngau nhien quanh 1..2^31 ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[151];
        for (int i = 0; i < 75; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfcvt.wu.s %0,ft0,rtz\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 2;

    /* ---- CASE 03 [edge] rdn: dac biet + bien +-2^31, 2^32, +-0.5/1.5/2.5 (tie), so ngau nhien quanh 1..2^31 ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[301];
        for (int i = 0; i < 75; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfcvt.wu.s %0,ft0,rdn\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] rup: dac biet + bien +-2^31, 2^32, +-0.5/1.5/2.5 (tie), so ngau nhien quanh 1..2^31 ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[451];
        for (int i = 0; i < 75; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfcvt.wu.s %0,ft0,rup\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] rmm: dac biet + bien +-2^31, 2^32, +-0.5/1.5/2.5 (tie), so ngau nhien quanh 1..2^31 ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[601];
        for (int i = 0; i < 75; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfcvt.wu.s %0,ft0,rmm\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 5;

    /* ---- CASE 06 [normal] rm = dyn, frm = rne ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[751];
        __asm__ volatile("fsrm %0" :: "r"(0));
        for (int i = 0; i < 26; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfcvt.wu.s %0,ft0\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 6;

    /* ---- CASE 07 [normal] rm = dyn, frm = rtz ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[803];
        __asm__ volatile("fsrm %0" :: "r"(1));
        for (int i = 0; i < 26; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfcvt.wu.s %0,ft0\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 7;

    /* ---- CASE 08 [normal] rm = dyn, frm = rdn ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[855];
        __asm__ volatile("fsrm %0" :: "r"(2));
        for (int i = 0; i < 26; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfcvt.wu.s %0,ft0\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 8;

    /* ---- CASE 09 [normal] rm = dyn, frm = rup ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[907];
        __asm__ volatile("fsrm %0" :: "r"(3));
        for (int i = 0; i < 26; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfcvt.wu.s %0,ft0\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 9;

    /* ---- CASE 10 [normal] rm = dyn, frm = rmm ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[959];
        __asm__ volatile("fsrm %0" :: "r"(4));
        for (int i = 0; i < 26; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfcvt.wu.s %0,ft0\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 10;
    return 0;
}
