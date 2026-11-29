/* =============================================================================
 * Test C lenh : mmaccu.w.b
 * Nhom lenh   : Matrix multiplication integer (int8 -> int32)
 * Cu phap     : mmaccu.w.b md, ms2, ms1
 * Ngu nghia   : md(acc) += ms1(A, MxK) * ms2(B chuyen vi, NxK)^T, tich luy 32-bit wrap (u8 x u8)
 * Danh sach case:
 *   01 [normal] tile day du M=4 N=4 K=16, A/B/C ngau nhien
 *   02 [normal] K=4, gia tri nho de doc, C = 0; byte ngoai K la rac (phai bi bo qua)
 *   03 [normal] tile chua day M=2 N=3 K=7
 *   04 [edge  ] moi byte = 0x80, K=16: tong tich lon nhat ve do lon
 *   05 [edge  ] moi byte = 0xFF, C = 0x7FFFFFF0 -> tran so 32-bit phai wrap
 *   06 [edge  ] K = 1, byte 0x7F / 0x80 xen ke
 *   07 [edge  ] K = 5: phan tu k=4 o word 1, byte 5..15 la rac
 *   08 [edge  ] ms1 = ms2 = tr1: C += A * A^T
 *   09 [edge  ] K = 0: tong rong -> C giu nguyen
 *   10 [edge  ] vuot gioi han M=9 N=6 K=20 -> illegal, khong ghi C
 *   11 [edge  ] bien the int4 (inst[25] = 1) chua ho tro -> phai bi bo qua
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

uint32_t ct_out[1409] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0xCFA58132u, 0xB79F9046u, 0x1D54BFD9u, 0x8BEE2D5Eu, 0x6787F010u, 0x8D7754EFu, 0x67071514u, 0x5B703B1Eu, 0x66D27B14u, 0xEB7A50E7u, 0x9367EFC0u, 0x816B94D4u, 0xBAD3DBE7u, 0x6E9A4C44u, 0xCCF28FB6u, 0x1C11BA69u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x897F2D63u, 0x791AAB2Au, 0x46528DF9u, 0xD5703742u, 0x2E60FA35u, 0xB06996B9u, 0x5F42896Du, 0xF4CFA8F6u, 0xC94B611Au, 0x1B47AC8Eu, 0x8F196BF5u, 0xCBB68FC2u, 0x8B81933Bu, 0xEC3B94D2u, 0x83DC91E1u, 0xDFD24CC1u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xB8C00B77u, 0x4FD134E6u, 0xE9900AE2u, 0x8A1BF86Fu, 0x4ECC6F07u, 0x5DE3DD4Du, 0xDB9AA615u, 0x29AA60D4u, 0x5D8E89C8u, 0x593D06F0u, 0x3C48BD1Eu, 0xC05DEC4Cu, 0x40C4558Au, 0xC8CE6E5Cu, 0xAC4D7BB7u, 0x972824C4u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x04030201u, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x08070605u, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x281E140Au, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x03020164u, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x7F7F7F7Fu};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000001u, 0x81818181u, 0x81818181u, 0x81818181u, 0x00000100u, 0x81818181u, 0x81818181u, 0x81818181u, 0x01010101u, 0x81818181u, 0x81818181u, 0x81818181u, 0x05040302u, 0x81818181u, 0x81818181u, 0x81818181u};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x919A7802u, 0x9B486E14u, 0x5C68DEDAu, 0x625957CBu, 0xE66B2A59u, 0x96F285E6u, 0x5B98FDC5u, 0xF6CB54BDu, 0xF46DDE40u, 0x013C1D6Au, 0xFFFD3378u, 0xEFFD5174u, 0x00B3045Fu, 0x38837E44u, 0x416A340Du, 0x6D86858Cu};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x39BC9238u, 0x4DE1DC5Eu, 0xE44E38A9u, 0x76E7D3C4u, 0x12E70066u, 0xC86F9C35u, 0x57B707CAu, 0xA1780402u, 0x4B161216u, 0x733D679Bu, 0xE3CB624Fu, 0xA6F1298Au, 0x39006DC9u, 0xA1C8F5C6u, 0x8689C311u, 0x8ABF3864u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0xE12F40A2u, 0x60D30436u, 0x1B9777B4u, 0x461EF92Cu, 0x3C3C7162u, 0x17C52B21u, 0x875D3CB9u, 0x382FEAA4u, 0x2BC739AFu, 0x35118B2Fu, 0x8E92EEBBu, 0x7B76A2F0u, 0x8742AE74u, 0xAD07448Eu, 0xA9F37453u, 0xFC22B482u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x47775AD1u, 0x889A7BC5u, 0x411BFE92u, 0xB5660C48u, 0x308DA08Fu, 0xEF1C133Au, 0xCE379CE5u, 0xCB947BCCu, 0xAB3F85E8u, 0xC266E6A4u, 0x859793D2u, 0x73C363EEu, 0x4B7EB197u, 0xA366C40Au, 0xB6D5EE8Cu, 0x0F91D0C2u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x3E20F0E7u, 0xC772E0CBu, 0x17196052u, 0xD52A9D6Au, 0x1B38B679u, 0xD7C71D7Eu, 0x98479EF7u, 0x27B46510u, 0xA94E3F3Bu, 0x77EB1CA3u, 0x6A27EA46u, 0x6378084Bu, 0x43B5DA76u, 0xA3F568A0u, 0x288505B4u, 0x79F97AD3u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x53E2F312u, 0x3B386B6Fu, 0xD0CCCE53u, 0x0AF14BC2u, 0x20933E0Au, 0x3C4017AAu, 0xF583A4E5u, 0x2754D582u, 0x0250E2B0u, 0x42AED181u, 0x2848596Fu, 0x167F3435u, 0x6E7C7435u, 0xB7F6E1FFu, 0xE9389FA2u, 0x5BA7A217u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0xD200F3F4u, 0xE53EE516u, 0x2CC1FF76u, 0x8EEA9633u, 0xD00BFAF0u, 0x8757ABA5u, 0xBC1B121Cu, 0x939CA0A3u, 0x331EA3EEu, 0x06BE587Au, 0x324DE3AEu, 0x7FF55984u, 0x258F5506u, 0x213C76BCu, 0xDF0984E1u, 0x2958BFB6u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0xB9E3750Au, 0x59C061E9u, 0x1EB895A8u, 0xF86EEE9Cu, 0x2FBF6825u, 0xF3F713DBu, 0x207B0B7Du, 0x709376D4u, 0x22AB3B8Au, 0x595D6DF1u, 0x1BFC78DFu, 0x24718BD4u, 0x26503CC5u, 0x9E370C19u, 0x7CC56581u, 0x7DC3E40Fu};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0x8341F951u, 0x71009F8Cu, 0x8E241325u, 0x534AD031u, 0x2FFD4FADu, 0x1A40DB89u, 0x0A6EC75Du, 0xFDA22C53u, 0xA484FCAFu, 0x8B1E0BDBu, 0x3CD7BCE6u, 0xEC366271u, 0xC85EC42Du, 0xF7BAED6Bu, 0x433867DBu, 0x530D9130u};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x178A2636u, 0x7BEAA63Au, 0x63DA81B8u, 0x565AA8B5u, 0x21A5D19Du, 0xF0C435A2u, 0x3AF2C10Eu, 0xDDFFAEB0u, 0x42522DA7u, 0xBAFE911Fu, 0x0EE9787Cu, 0x87F9EE9Fu, 0xFCC72B7Au, 0x8C0437E0u, 0x2D8C8938u, 0x2D9D6F99u};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0xF8F75769u, 0xA11AA466u, 0x69951A6Cu, 0xAAF95BD8u, 0xA65F24FEu, 0xE3A1F1BAu, 0xFF2727CDu, 0x5308A176u, 0x6DF2055Bu, 0x54F2E76Au, 0x991F1B53u, 0x655A28E2u, 0x64E15E78u, 0xD5409989u, 0x745F02D0u, 0xAFF300A0u};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0xEFA6773Du, 0xA23CBB81u, 0x71DC88A8u, 0xFF874D2Cu, 0x659CD7AFu, 0x7C811FE7u, 0xD47A29F7u, 0x03214E2Bu, 0x10322791u, 0x4DC12766u, 0x1EA3BCBBu, 0x418826DCu, 0xEDB16A81u, 0xC123FF3Bu, 0xB82978D4u, 0xBDB84C45u};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0x816445EFu, 0xA16DF872u, 0xAA1DF1BEu, 0x823499EAu, 0xCFF579D5u, 0xB9F067FCu, 0x0F254AEBu, 0x971B2F4Bu, 0x50F771EAu, 0xA2242A59u, 0xB629A325u, 0x89A5277Au, 0x307AE3E1u, 0x3EDEB05Cu, 0x02F65E4Bu, 0xD52460CEu};
static const uint32_t d27[16] __attribute__((aligned(16))) = {0x1311B4AAu, 0x30389681u, 0x3160C1D6u, 0x0E254E73u, 0xE04B8E69u, 0x80F28C3Au, 0xB8AF7A53u, 0x33570AF1u, 0x536F35D9u, 0xDB654034u, 0xB280428Du, 0x2490304Bu, 0x85E1A688u, 0x10DF25D2u, 0xC1CA1CC5u, 0x0F2126F8u};
static const uint32_t d28[16] __attribute__((aligned(16))) = {0x417C1CFCu, 0x5A5418DCu, 0xC2202048u, 0x2631E357u, 0x10B1B99Cu, 0xF304ED58u, 0x6C326FBCu, 0x5155C95Du, 0x6899C972u, 0xAD84143Eu, 0x7F59FCD3u, 0x1D4AD06Eu, 0x4EE0FB4Bu, 0x11423714u, 0xB7AF0531u, 0x70F25A4Cu};

int main(void)
{
    /* ---- CASE 01 [normal] tile day du M=4 N=4 K=16, A/B/C ngau nhien ---- */
    ct_set(0, d0);  /* tr0 ngau nhien */
    ct_set(1, d1);  /* tr1 ngau nhien */
    ct_set(4, d2);  /* acc0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x18100a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccu.w.b acc0, tr1, tr0 */
    ct_dump(&ct_out[1]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] K=4, gia tri nho de doc, C = 0; byte ngoai K la rac (phai bi bo qua) ---- */
    ct_set(2, d3);  /* A, word 1..3 = rac */
    ct_set(3, d4);  /* B, word 1..3 = rac */
    ct_set(5, d5);  /* acc1 = 0x00000000 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x18310aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccu.w.b acc1, tr3, tr2 */
    ct_dump(&ct_out[129]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] tile chua day M=2 N=3 K=7 ---- */
    ct_set(0, d6);  /* tr0 ngau nhien */
    ct_set(2, d7);  /* tr2 ngau nhien */
    ct_set(6, d8);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1003802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 7 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x18200b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccu.w.b acc2, tr2, tr0 */
    ct_dump(&ct_out[257]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] moi byte = 0x80, K=16: tong tich lon nhat ve do lon ---- */
    ct_set(0, d9);  /* tr0 = 0x80808080 */
    ct_set(1, d10);  /* tr1 = 0x80808080 */
    ct_set(4, d11);  /* acc0 = 0x00000000 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x18100a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccu.w.b acc0, tr1, tr0 */
    ct_dump(&ct_out[385]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] moi byte = 0xFF, C = 0x7FFFFFF0 -> tran so 32-bit phai wrap ---- */
    ct_set(0, d12);  /* tr0 = 0xFFFFFFFF */
    ct_set(1, d13);  /* tr1 = 0xFFFFFFFF */
    ct_set(7, d14);  /* acc3 = 0x7FFFFFF0 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x18100bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccu.w.b acc3, tr1, tr0 */
    ct_dump(&ct_out[513]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] K = 1, byte 0x7F / 0x80 xen ke ---- */
    ct_set(0, d15);  /* tr0 = 0x807F807F */
    ct_set(1, d16);  /* tr1 = 0x7F807F80 */
    ct_set(5, d17);  /* acc1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x18100aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccu.w.b acc1, tr1, tr0 */
    ct_dump(&ct_out[641]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] K = 5: phan tu k=4 o word 1, byte 5..15 la rac ---- */
    ct_set(2, d18);  /* tr2 ngau nhien */
    ct_set(3, d19);  /* tr3 ngau nhien */
    ct_set(4, d20);  /* acc0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x18310a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccu.w.b acc0, tr3, tr2 */
    ct_dump(&ct_out[769]);
    ct_out[0] = 7;

    /* ---- CASE 08 [edge] ms1 = ms2 = tr1: C += A * A^T ---- */
    ct_set(1, d21);  /* tr1 ngau nhien */
    ct_set(6, d22);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x18108b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccu.w.b acc2, tr1, tr1 */
    ct_dump(&ct_out[897]);
    ct_out[0] = 8;

    /* ---- CASE 09 [edge] K = 0: tong rong -> C giu nguyen ---- */
    ct_set(0, d23);  /* tr0 ngau nhien */
    ct_set(1, d24);  /* tr1 ngau nhien */
    ct_set(5, d25);  /* acc1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 0 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x18100aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccu.w.b acc1, tr1, tr0 */
    ct_dump(&ct_out[1025]);
    ct_out[0] = 9;

    /* ---- CASE 10 [edge] vuot gioi han M=9 N=6 K=20 -> illegal, khong ghi C ---- */
    ct_set(3, d26);  /* tr3 ngau nhien */
    ct_set(0, d27);  /* tr0 ngau nhien */
    ct_set(7, d28);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2004802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 9 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3003002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 6 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x100a002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 20 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x18018bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccu.w.b acc3, tr0, tr3 */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    /* ---- CASE 11 [edge] bien the int4 (inst[25] = 1) chua ho tro -> phai bi bo qua ---- */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1a100a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccu.w.b acc0, tr1, tr0 (int4)  [phai bi tu choi] */
    ct_dump(&ct_out[1281]);
    ct_out[0] = 11;

    return 0;
}
