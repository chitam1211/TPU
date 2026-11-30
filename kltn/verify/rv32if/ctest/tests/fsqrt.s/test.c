/* =============================================================================
 * Test C lenh : fsqrt.s
 * Nhom lenh   : RV32F can bac hai
 * Cu phap     : fsqrt.s fd, fs1, rm
 * Ngu nghia   : fd = sqrt(fs1); fs1 < 0 -> qNaN chuan + NV; sqrt(-0) = -0
 * Danh sach case (10 case, 1080 diem kiem tra):
 *   01 [normal] rne: 19 dac biet + so chinh phuong + 60 ngau nhien (ca subnormal, so am)
 *   02 [edge  ] rtz: 19 dac biet + so chinh phuong + 60 ngau nhien (ca subnormal, so am)
 *   03 [edge  ] rdn: 19 dac biet + so chinh phuong + 60 ngau nhien (ca subnormal, so am)
 *   04 [edge  ] rup: 19 dac biet + so chinh phuong + 60 ngau nhien (ca subnormal, so am)
 *   05 [edge  ] rmm: 19 dac biet + so chinh phuong + 60 ngau nhien (ca subnormal, so am)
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

uint32_t ct_out[1081] __attribute__((aligned(16)));
static const uint32_t in0[84] __attribute__((aligned(4))) = {
    0x00000000u, 0x80000000u, 0x00000001u, 0x80000001u, 0x007FFFFFu, 0x00800000u,
    0x80800000u, 0x3F800000u, 0xBF800000u, 0x3FC00000u, 0xC0490FDBu, 0x7F7FFFFFu,
    0xFF7FFFFFu, 0x7F800000u, 0xFF800000u, 0x7FC00000u, 0xFFC12345u, 0x7F800001u,
    0xFFA00001u, 0x40800000u, 0x40100000u, 0x3E800000u, 0x00000004u, 0x00400000u,
    0x62324800u, 0x451DABB3u, 0x7F5ECD00u, 0x40B94FE7u, 0x0C000000u, 0x1AAA4794u,
    0x1B5CAB31u, 0x087A1400u, 0x7F12E560u, 0x0BDE15FBu, 0x1C1A973Eu, 0x2AD20888u,
    0x002B0260u, 0x53534C09u, 0x40F00000u, 0x484FD719u, 0x0C1637D6u, 0x305901CDu,
    0x74A71D2Bu, 0x0F3A36E3u, 0x65063633u, 0x417DD2CEu, 0x3F14C7DDu, 0x7F076B27u,
    0x6EAFAAD1u, 0x056D6000u, 0x593FB34Du, 0x003EB045u, 0x1E800000u, 0x06000000u,
    0x004E95F1u, 0x416EE9A7u, 0x47D8F39Du, 0x339D0C5Au, 0x27DBC6EEu, 0x7F0FCE2Au,
    0x79257762u, 0x05ED3365u, 0x129F6CE0u, 0x40A74A93u, 0x22DE1818u, 0x004EAEE1u,
    0x3EB7A9DCu, 0x3E68A855u, 0x3EA93767u, 0x0EE2B203u, 0x4058C7EBu, 0x53A3805Bu,
    0x003DC1C0u, 0x017D8000u, 0x26F1D496u, 0x72E3798Bu, 0x6CD0FB78u, 0x56497CB6u,
    0x45BF0859u, 0x78EDDE72u, 0xD71B5360u, 0x86E967E6u, 0x86EC8DCAu, 0xA37D0000u
};
static const uint32_t in1[24] __attribute__((aligned(4))) = {
    0x40800000u, 0x40100000u, 0x3E800000u, 0x00000004u, 0x00400000u, 0x62324800u,
    0x451DABB3u, 0x7F5ECD00u, 0x40B94FE7u, 0x0C000000u, 0x1AAA4794u, 0x1B5CAB31u,
    0x087A1400u, 0x7F12E560u, 0x0BDE15FBu, 0x1C1A973Eu, 0x2AD20888u, 0x002B0260u,
    0x53534C09u, 0x40F00000u, 0x484FD719u, 0x0C1637D6u, 0x305901CDu, 0x74A71D2Bu
};


int main(void)
{
    /* ---- CASE 01 [normal] rne: 19 dac biet + so chinh phuong + 60 ngau nhien (ca subnormal, so am) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[1];
        for (int i = 0; i < 84; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfsqrt.s ft3,ft0,rne\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 1;

    /* ---- CASE 02 [edge] rtz: 19 dac biet + so chinh phuong + 60 ngau nhien (ca subnormal, so am) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[169];
        for (int i = 0; i < 84; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfsqrt.s ft3,ft0,rtz\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 2;

    /* ---- CASE 03 [edge] rdn: 19 dac biet + so chinh phuong + 60 ngau nhien (ca subnormal, so am) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[337];
        for (int i = 0; i < 84; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfsqrt.s ft3,ft0,rdn\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] rup: 19 dac biet + so chinh phuong + 60 ngau nhien (ca subnormal, so am) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[505];
        for (int i = 0; i < 84; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfsqrt.s ft3,ft0,rup\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] rmm: 19 dac biet + so chinh phuong + 60 ngau nhien (ca subnormal, so am) ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[673];
        for (int i = 0; i < 84; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfsqrt.s ft3,ft0,rmm\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 5;

    /* ---- CASE 06 [normal] rm = dyn, frm = rne ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[841];
        __asm__ volatile("fsrm %0" :: "r"(0));
        for (int i = 0; i < 24; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfsqrt.s ft3,ft0\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 6;

    /* ---- CASE 07 [normal] rm = dyn, frm = rtz ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[889];
        __asm__ volatile("fsrm %0" :: "r"(1));
        for (int i = 0; i < 24; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfsqrt.s ft3,ft0\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 7;

    /* ---- CASE 08 [normal] rm = dyn, frm = rdn ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[937];
        __asm__ volatile("fsrm %0" :: "r"(2));
        for (int i = 0; i < 24; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfsqrt.s ft3,ft0\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 8;

    /* ---- CASE 09 [normal] rm = dyn, frm = rup ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[985];
        __asm__ volatile("fsrm %0" :: "r"(3));
        for (int i = 0; i < 24; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfsqrt.s ft3,ft0\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 9;

    /* ---- CASE 10 [normal] rm = dyn, frm = rmm ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[1033];
        __asm__ volatile("fsrm %0" :: "r"(4));
        for (int i = 0; i < 24; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("fmv.w.x ft0,%2\n\tcsrw fflags,zero\n\tfsqrt.s ft3,ft0\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 10;
    return 0;
}
