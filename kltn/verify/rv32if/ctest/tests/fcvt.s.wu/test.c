/* =============================================================================
 * Test C lenh : fcvt.s.wu
 * Nhom lenh   : RV32F doi so nguyen -> so thuc
 * Cu phap     : fcvt.s.wu fd, rs1, rm
 * Ngu nghia   : fd = float(uint32 rs1), lam tron khi |rs1| > 2^24; khong dung -> NX
 * Danh sach case (10 case, 880 diem kiem tra):
 *   01 [normal] rne: bien (0, +-1, INT_MIN/MAX, 2^24+1, 2^24+3) + 48 ngau nhien
 *   02 [edge  ] rtz: bien (0, +-1, INT_MIN/MAX, 2^24+1, 2^24+3) + 48 ngau nhien
 *   03 [edge  ] rdn: bien (0, +-1, INT_MIN/MAX, 2^24+1, 2^24+3) + 48 ngau nhien
 *   04 [edge  ] rup: bien (0, +-1, INT_MIN/MAX, 2^24+1, 2^24+3) + 48 ngau nhien
 *   05 [edge  ] rmm: bien (0, +-1, INT_MIN/MAX, 2^24+1, 2^24+3) + 48 ngau nhien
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

uint32_t ct_out[881] __attribute__((aligned(16)));
static const uint32_t in0[64] __attribute__((aligned(4))) = {
    0x00000000u, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000001u,
    0x01000000u, 0x01000001u, 0x01000003u, 0x00FFFFFFu, 0xFF000001u, 0x7FFFFFC0u,
    0x7FFFFFBFu, 0xFFFFFF80u, 0x00000010u, 0xFFFFFFF0u, 0x000A56DFu, 0x0000136Fu,
    0x003895EAu, 0x06785604u, 0x02DF0D03u, 0x000118A7u, 0x00168D20u, 0x000106E2u,
    0x00E6D3D7u, 0x00000415u, 0xACB739DBu, 0x00000E4Cu, 0x0003A459u, 0x00024F1Bu,
    0x0000B645u, 0x0019FAF6u, 0x000287F6u, 0x0001F1CBu, 0x0B1B3B1Cu, 0x00007774u,
    0x000013DEu, 0x00A4C45Eu, 0x006312B5u, 0x005748FFu, 0x0065C18Cu, 0x00F6EC2Bu,
    0x0001D397u, 0x3E4158CDu, 0x0019C95Bu, 0x13B8756Du, 0x0003E195u, 0x0328E024u,
    0x000006EFu, 0x000B62E8u, 0x0217C855u, 0x0068CB9Fu, 0x0000009Bu, 0x0000843Eu,
    0x00001C58u, 0x00372A48u, 0x000008B4u, 0x0207FB69u, 0x00BA81FBu, 0x0335682Du,
    0x0025CDAEu, 0x3528D1CCu, 0x00000341u, 0x00002B1Bu
};
static const uint32_t in1[24] __attribute__((aligned(4))) = {
    0x00000000u, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000001u,
    0x01000000u, 0x01000001u, 0x01000003u, 0x00FFFFFFu, 0xFF000001u, 0x7FFFFFC0u,
    0x7FFFFFBFu, 0xFFFFFF80u, 0x00000010u, 0xFFFFFFF0u, 0x000A56DFu, 0x0000136Fu,
    0x003895EAu, 0x06785604u, 0x02DF0D03u, 0x000118A7u, 0x00168D20u, 0x000106E2u
};


int main(void)
{
    /* ---- CASE 01 [normal] rne: bien (0, +-1, INT_MIN/MAX, 2^24+1, 2^24+3) + 48 ngau nhien ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[1];
        for (int i = 0; i < 64; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("csrw fflags,zero\n\tfcvt.s.wu ft3,%2,rne\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 1;

    /* ---- CASE 02 [edge] rtz: bien (0, +-1, INT_MIN/MAX, 2^24+1, 2^24+3) + 48 ngau nhien ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[129];
        for (int i = 0; i < 64; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("csrw fflags,zero\n\tfcvt.s.wu ft3,%2,rtz\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 2;

    /* ---- CASE 03 [edge] rdn: bien (0, +-1, INT_MIN/MAX, 2^24+1, 2^24+3) + 48 ngau nhien ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[257];
        for (int i = 0; i < 64; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("csrw fflags,zero\n\tfcvt.s.wu ft3,%2,rdn\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] rup: bien (0, +-1, INT_MIN/MAX, 2^24+1, 2^24+3) + 48 ngau nhien ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[385];
        for (int i = 0; i < 64; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("csrw fflags,zero\n\tfcvt.s.wu ft3,%2,rup\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] rmm: bien (0, +-1, INT_MIN/MAX, 2^24+1, 2^24+3) + 48 ngau nhien ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[513];
        for (int i = 0; i < 64; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("csrw fflags,zero\n\tfcvt.s.wu ft3,%2,rmm\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 5;

    /* ---- CASE 06 [normal] rm = dyn, frm = rne ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[641];
        __asm__ volatile("fsrm %0" :: "r"(0));
        for (int i = 0; i < 24; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("csrw fflags,zero\n\tfcvt.s.wu ft3,%2\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 6;

    /* ---- CASE 07 [normal] rm = dyn, frm = rtz ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[689];
        __asm__ volatile("fsrm %0" :: "r"(1));
        for (int i = 0; i < 24; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("csrw fflags,zero\n\tfcvt.s.wu ft3,%2\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 7;

    /* ---- CASE 08 [normal] rm = dyn, frm = rdn ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[737];
        __asm__ volatile("fsrm %0" :: "r"(2));
        for (int i = 0; i < 24; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("csrw fflags,zero\n\tfcvt.s.wu ft3,%2\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 8;

    /* ---- CASE 09 [normal] rm = dyn, frm = rup ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[785];
        __asm__ volatile("fsrm %0" :: "r"(3));
        for (int i = 0; i < 24; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("csrw fflags,zero\n\tfcvt.s.wu ft3,%2\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 9;

    /* ---- CASE 10 [normal] rm = dyn, frm = rmm ---- */
    {
        const uint32_t *p = in1; uint32_t *o = &ct_out[833];
        __asm__ volatile("fsrm %0" :: "r"(4));
        for (int i = 0; i < 24; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("csrw fflags,zero\n\tfcvt.s.wu ft3,%2\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 10;
    return 0;
}
