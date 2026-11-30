/* =============================================================================
 * Test C lenh : fcvt.s.w
 * Nhom lenh   : RV32F doi so nguyen -> so thuc
 * Cu phap     : fcvt.s.w fd, rs1, rm
 * Ngu nghia   : fd = float(int32 rs1), lam tron khi |rs1| > 2^24; khong dung -> NX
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
    0x7FFFFFBFu, 0xFFFFFF80u, 0x00000010u, 0xFFFFFFF0u, 0x0034D854u, 0x001C5CFAu,
    0x3F0E5900u, 0x00F7F810u, 0x0000020Du, 0x00741623u, 0x0197B54Du, 0x00004EDCu,
    0x0177303Au, 0x1F0EC8AAu, 0x00014DFBu, 0x0000146Cu, 0x27216C71u, 0x02E1F081u,
    0x0231F80Cu, 0x0C79C3F3u, 0x11618E38u, 0x00030983u, 0x057E4D33u, 0x00032892u,
    0x08DC74FDu, 0x00060C09u, 0x00008B2Eu, 0x0423942Eu, 0x006FECEEu, 0x0000A3EDu,
    0x00001644u, 0x0AE4B1B5u, 0x00000BECu, 0x001F4E23u, 0x00000B9Fu, 0x022F466Bu,
    0x0279ACF0u, 0x009F6873u, 0x62BF2C86u, 0x00697294u, 0x000712DFu, 0x0000F682u,
    0x0000936Cu, 0x00002F3Au, 0x005BE393u, 0x00000132u, 0x00000E31u, 0x005428C8u,
    0x1DBC5318u, 0x0495A54Bu, 0x004E60AAu, 0x0000376Au
};
static const uint32_t in1[24] __attribute__((aligned(4))) = {
    0x00000000u, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000001u,
    0x01000000u, 0x01000001u, 0x01000003u, 0x00FFFFFFu, 0xFF000001u, 0x7FFFFFC0u,
    0x7FFFFFBFu, 0xFFFFFF80u, 0x00000010u, 0xFFFFFFF0u, 0x0034D854u, 0x001C5CFAu,
    0x3F0E5900u, 0x00F7F810u, 0x0000020Du, 0x00741623u, 0x0197B54Du, 0x00004EDCu
};


int main(void)
{
    /* ---- CASE 01 [normal] rne: bien (0, +-1, INT_MIN/MAX, 2^24+1, 2^24+3) + 48 ngau nhien ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[1];
        for (int i = 0; i < 64; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("csrw fflags,zero\n\tfcvt.s.w ft3,%2,rne\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 1;

    /* ---- CASE 02 [edge] rtz: bien (0, +-1, INT_MIN/MAX, 2^24+1, 2^24+3) + 48 ngau nhien ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[129];
        for (int i = 0; i < 64; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("csrw fflags,zero\n\tfcvt.s.w ft3,%2,rtz\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 2;

    /* ---- CASE 03 [edge] rdn: bien (0, +-1, INT_MIN/MAX, 2^24+1, 2^24+3) + 48 ngau nhien ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[257];
        for (int i = 0; i < 64; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("csrw fflags,zero\n\tfcvt.s.w ft3,%2,rdn\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] rup: bien (0, +-1, INT_MIN/MAX, 2^24+1, 2^24+3) + 48 ngau nhien ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[385];
        for (int i = 0; i < 64; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("csrw fflags,zero\n\tfcvt.s.w ft3,%2,rup\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
    }
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] rmm: bien (0, +-1, INT_MIN/MAX, 2^24+1, 2^24+3) + 48 ngau nhien ---- */
    {
        const uint32_t *p = in0; uint32_t *o = &ct_out[513];
        for (int i = 0; i < 64; i++, p += 1, o += 2) {
            uint32_t r0, r1;
            __asm__ volatile("csrw fflags,zero\n\tfcvt.s.w ft3,%2,rmm\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("csrw fflags,zero\n\tfcvt.s.w ft3,%2\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("csrw fflags,zero\n\tfcvt.s.w ft3,%2\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("csrw fflags,zero\n\tfcvt.s.w ft3,%2\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("csrw fflags,zero\n\tfcvt.s.w ft3,%2\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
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
            __asm__ volatile("csrw fflags,zero\n\tfcvt.s.w ft3,%2\n\tfmv.x.w %0,ft3\n\tfrflags %1" : "=&r"(r0), "=&r"(r1) : "r"(p[0]) : "ft0", "ft1", "ft2", "ft3", "memory");
            o[0] = r0; o[1] = r1;
        }
        __asm__ volatile("fsrm zero");
    }
    ct_out[0] = 10;
    return 0;
}
