/* =============================================================================
 * Test C lenh : fcvt.w.s
 * Nhom lenh   : RV32F doi so thuc -> so nguyen
 * Cu phap     : fcvt.w.s rd, fs1, rm
 * Ngu nghia   : rd = int32(round(fs1)); NaN/vuot -> 2^31-1 / -2^31 + NV; khong dung -> NX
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
    0xC0200000u, 0x3EFFFFFFu, 0xBF800000u, 0x3F7FFFFFu, 0xBF7FFFFFu, 0x438706C6u,
    0xC3ABAAC9u, 0xBF482915u, 0xCE9C0000u, 0x3F1EFABEu, 0xBF7A0000u, 0x3F848000u,
    0x4EDC4F09u, 0x4F4477C7u, 0x4F774E09u, 0xCB7BF48Fu, 0xCEEDAD2Fu, 0xCF267380u,
    0x43E2070Fu, 0x4E900000u, 0x4FC4F75Fu, 0x4EC26DBCu, 0xC3FCB760u, 0x3F6A49E2u,
    0xCEABA8E5u, 0xBFDF4CB4u, 0xCEB1C1D6u, 0xCEFCDACAu, 0x3F480000u, 0xCE9AE667u,
    0xBF21A7BDu, 0xCFCBEC20u, 0x438A02DBu, 0xC0706788u, 0x43A5EAA1u, 0xCF55D897u,
    0xBF59A712u, 0xCF6C2D6Bu, 0xBF833E3Cu, 0xCFB0C80Au, 0xCEFD3DA7u, 0xBF7AE031u,
    0x4E83D819u, 0xCB61B0ADu, 0x4F19D8DCu
};
static const uint32_t in1[26] __attribute__((aligned(4))) = {
    0x4F000000u, 0x4EFFFFFFu, 0xCF000000u, 0xCF000001u, 0x4F800000u, 0x4F7FFFFFu,
    0x3F000000u, 0xBF000000u, 0x3FC00000u, 0xBFC00000u, 0x40200000u, 0xC0200000u,
    0x3EFFFFFFu, 0xBF800000u, 0x3F7FFFFFu, 0xBF7FFFFFu, 0x438706C6u, 0xC3ABAAC9u,
    0xBF482915u, 0xCE9C0000u, 0x3F1EFABEu, 0xBF7A0000u, 0x3F848000u, 0x4EDC4F09u,
    0x4F4477C7u, 0x4F774E09u
};


int main(void)
{
    /* ---- CASE 01 [normal] rne: dac biet + bien +-2^31, 2^32, +-0.5/1.5/2.5 (tie), so ngau nhien quanh 1..2^31 ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[1];
        for (int i = 0; i < 75; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfcvt.w.s %0,ft0,rne\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 1;

    /* ---- CASE 02 [edge] rtz: dac biet + bien +-2^31, 2^32, +-0.5/1.5/2.5 (tie), so ngau nhien quanh 1..2^31 ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[151];
        for (int i = 0; i < 75; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfcvt.w.s %0,ft0,rtz\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 2;

    /* ---- CASE 03 [edge] rdn: dac biet + bien +-2^31, 2^32, +-0.5/1.5/2.5 (tie), so ngau nhien quanh 1..2^31 ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[301];
        for (int i = 0; i < 75; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfcvt.w.s %0,ft0,rdn\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] rup: dac biet + bien +-2^31, 2^32, +-0.5/1.5/2.5 (tie), so ngau nhien quanh 1..2^31 ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[451];
        for (int i = 0; i < 75; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfcvt.w.s %0,ft0,rup\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] rmm: dac biet + bien +-2^31, 2^32, +-0.5/1.5/2.5 (tie), so ngau nhien quanh 1..2^31 ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[601];
        for (int i = 0; i < 75; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfcvt.w.s %0,ft0,rmm\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfcvt.w.s %0,ft0\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfcvt.w.s %0,ft0\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfcvt.w.s %0,ft0\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfcvt.w.s %0,ft0\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfcvt.w.s %0,ft0\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 10;
    return 0;
}
