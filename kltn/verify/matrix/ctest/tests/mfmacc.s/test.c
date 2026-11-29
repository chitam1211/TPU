/* =============================================================================
 * Test C lenh : mfmacc.s
 * Nhom lenh   : Matrix multiplication floating-point (FP32)
 * Cu phap     : mfmacc.s md, ms2, ms1
 * Ngu nghia   : md(acc) = md + ms1(A, MxK) * ms2(B chuyen vi, NxK)^T, FP32, moi FMA lam tron RNE
 *               thu tu cong theo mang DiP: cot j cong k = j, j+1, j+2, j+3 (mod 4); M, N, K <= 4
 * Danh sach case:
 *   01 [normal] M=N=K=4, so nho / 2^-n -> ket qua chinh xac
 *   02 [normal] M=N=K=4, ngau nhien (lam tron moi buoc FMA)
 *   03 [normal] tile chua day M=3 N=2 K=3
 *   04 [normal] K = 1: tich ngoai
 *   05 [edge  ] gia tri dac biet: inf*0 -> NaN, inf-inf, NaN lan truyen, -0 + -0
 *   06 [edge  ] triet tieu lon 1e20 + 1 - 1e20 (phu thuoc thu tu cong DiP)
 *   07 [edge  ] tran so -> +inf, underflow -> subnormal
 *   08 [edge  ] K = 8 > 4 -> illegal, khong ghi C
 *   09 [edge  ] M = 0: C giu nguyen
 *   10 [edge  ] ms1 = ms2 = tr3, md = acc3
 *   11 [edge  ] mfmacc.s.h (s_size = 01, nguon FP16) chua ho tro -> phai bi bo qua
 * Ghi chu     : fflags cua core ma tran khong doc duoc tu CPU -> chi so gia tri.
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

uint32_t ct_out[1409] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x3F800000u, 0x40000000u, 0x40400000u, 0x40800000u, 0x00000000u, 0x3F800000u, 0x00000000u, 0x3F800000u, 0xBF800000u, 0xC0000000u, 0xC0400000u, 0xC0800000u, 0x3F000000u, 0x3E800000u, 0x40000000u, 0x41000000u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x3F800000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x3F800000u, 0x00000000u, 0x00000000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x40000000u, 0xBF800000u, 0x3F000000u, 0xBE800000u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x41200000u, 0x41A00000u, 0x41F00000u, 0x42200000u, 0x3F000000u, 0xBF000000u, 0x3FC00000u, 0xBFC00000u, 0x42C80000u, 0x43480000u, 0x43960000u, 0x43C80000u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0xBDB199A5u, 0xBFC3474Cu, 0x427518EFu, 0xBE94BA1Bu, 0xC024DA14u, 0x3E317F14u, 0xBF0C0F03u, 0x3C93FB8Eu, 0x40820124u, 0xBF1922B1u, 0xC16EDAB7u, 0x4065827Du, 0x3D65374Cu, 0x40BB3A14u, 0x3F9119BEu, 0xBED12FD7u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x3E63C155u, 0x3F2CE142u, 0xBFE405F2u, 0x40744CF9u, 0xBD82E893u, 0xBEA45E16u, 0x42437AC7u, 0xBE77B9CFu, 0x3D78B5A0u, 0x3F30951Eu, 0x3EC33265u, 0xC1BAC883u, 0x3EA01872u, 0xC067F52Fu, 0xC17AB7CCu, 0x3E739084u};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0xBE22896Cu, 0xC20CD249u, 0x40F4E9FEu, 0xBD4AE42Eu, 0x3EDAA813u, 0x404D1C22u, 0x42628E78u, 0x3E307609u, 0x3E58E6EFu, 0xBC4A464Fu, 0x3CE61333u, 0xBFA2C7C4u, 0x3D18649Du, 0x4216A9B5u, 0xBFFD24C6u, 0xBF046E6Au};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0xBFDC8EA4u, 0xBFA340D6u, 0xC1E32D5Eu, 0x409608F5u, 0x3FB865D4u, 0xBFA74912u, 0x3E35D6EAu, 0x3FC19EAEu, 0x3F722F8Cu, 0xBD664FC5u, 0xC0A530AAu, 0xBFDA3904u, 0x40240F25u, 0x3C4EB35Fu, 0x3D95FEBFu, 0x41ADDB67u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x3ED1AB97u, 0xC134F99Eu, 0x3EE488F8u, 0xBDCF5EB7u, 0xBFA7CABAu, 0xC0A98075u, 0xBF992261u, 0xC1591F96u, 0x40A790CAu, 0xBCEF0192u, 0x3F87DA2Eu, 0x3F959819u, 0x4129DFCFu, 0x404CC01Bu, 0xBCEDF621u, 0x3F400A78u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x3E660650u, 0xBD961AF4u, 0x40177149u, 0xBDE81B93u, 0x3EE8A4C2u, 0xC0417BE1u, 0x3FEFEB70u, 0x413FC774u, 0x3F4D8749u, 0x3FF8968Au, 0x40E68CA9u, 0xC1684FBFu, 0x3E4474BFu, 0x422FC4F9u, 0xBF6D5826u, 0x4115F63Au};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0xBD70EED8u, 0x3E96477Bu, 0xC096592Cu, 0x40CFC794u, 0x40809377u, 0xC0F2DB0Du, 0x40A54949u, 0xBE7FD5DDu, 0x3DCC54DDu, 0x3E69D67Du, 0x40F8E8DCu, 0x3F79350Fu, 0x404AF8BBu, 0xC154EA24u, 0x40394B55u, 0x3FEF7EAAu};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0xBED386B3u, 0x41F01381u, 0x3E1C29E3u, 0xBF099FE0u, 0xC1FF2575u, 0x41057B5Fu, 0xC1607134u, 0x3C9F13A0u, 0xC23FF79Bu, 0x3FEB6A36u, 0x410EC2BAu, 0x413BEDBDu, 0xC0778F81u, 0x3FE6F1DCu, 0xC0398F7Cu, 0x3F78ADDDu};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0xC0708AD7u, 0xC20904F4u, 0xBFCB4EEBu, 0xC0375D22u, 0xBE2F7838u, 0xBF6E8160u, 0x3DE47254u, 0x4160DCE9u, 0x3CA21F0Fu, 0xBFA76D62u, 0x3E3501F3u, 0xBD4E2204u, 0xBFE7EF8Cu, 0xBC2B7884u, 0x3D8D4B0Eu, 0xBD8F00B3u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x7F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x80000000u, 0x80000000u, 0x80000000u, 0x80000000u, 0x7FC00000u, 0x40000000u, 0x40400000u, 0x40800000u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x00000000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x7F800001u, 0x3F800000u, 0x3F800000u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0xFF800000u, 0x7F800000u, 0x40A00000u, 0xC0A00000u, 0x80000000u, 0x00000000u, 0x80000000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x60AD78ECu, 0x3F800000u, 0xE0AD78ECu, 0x3F800000u, 0x3F800000u, 0x60AD78ECu, 0x3F800000u, 0xE0AD78ECu, 0x40400000u, 0xC0400000u, 0x30800000u, 0x3F800000u, 0x3F800001u, 0xBF800000u, 0x33800000u, 0x33800000u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0xBF800000u, 0x3F800000u, 0xBF800000u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x7F7FFFFFu, 0x7F7FFFFFu, 0x3F800000u, 0x3F800000u, 0x1C800000u, 0x1C800000u, 0x1C800000u, 0x1C800000u, 0x00800000u, 0x00000001u, 0x3F000000u, 0x3F000000u, 0xFF7FFFFFu, 0x3F800000u, 0x3F800000u, 0x3F800000u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x40000000u, 0x40000000u, 0x00000000u, 0x00000000u, 0x1C800000u, 0x1C800000u, 0x1C800000u, 0x1C800000u, 0x3F000000u, 0x3F000000u, 0x00800000u, 0x00400000u, 0x40800000u, 0x00000000u, 0x00000000u, 0x00000000u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0xBEB51F99u, 0x3DC82D4Eu, 0x3D7124EDu, 0x3FEDFC86u, 0x3EDD8595u, 0x3F5EAC8Au, 0xBE551B4Au, 0x3FC68438u, 0xBE772DE7u, 0xBE71F7CBu, 0x417B5D64u, 0xC1AC2D2Du, 0xC1227D58u, 0xBEACF91Bu, 0xBF1D883Cu, 0xBF505F90u};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0x3F1C58D4u, 0xBE26110Bu, 0xC0D1FCF6u, 0xBDBCA825u, 0xBFF83076u, 0x3E89BB66u, 0x3DD4BA2Cu, 0xBCC78B3Bu, 0xBEAB3FE3u, 0x408BCDF1u, 0xBF5FC5C4u, 0xC1DCCB9Au, 0x3F36D3B6u, 0x3FACF51Fu, 0x402EB6ABu, 0x3E6BBC01u};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0xBFBBCD52u, 0xBF60316Bu, 0xC154C1A8u, 0xBD081607u, 0xBEE33413u, 0xC1BEA930u, 0xBF34BF12u, 0xBC845E76u, 0xC0B529BDu, 0x3E49522Eu, 0x3EA7351Bu, 0xBD3D280Fu, 0xBE2FFE5Eu, 0xC1066A04u, 0xBE57C2B1u, 0xBDFE399Du};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0xC30F333Eu, 0x3FF99D89u, 0x3DFB1C54u, 0x3FE0A0B9u, 0xC0B104E5u, 0xC09E5305u, 0xBEE0C453u, 0x3F39298Fu, 0xBDF29F42u, 0xBD63E27Au, 0xBE78B46Du, 0x3E313CCCu, 0xC022F9A5u, 0x3EF8FCD0u, 0x3DC1A4B1u, 0x3F78CF9Bu};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0xC0873F50u, 0xBFA88E5Du, 0x3FE95E83u, 0x3E8C4017u, 0xC1280729u, 0xBF9B880Eu, 0xBE034FF4u, 0xBFB2EEA6u, 0xC1CA82CEu, 0x3E7A43F8u, 0x3FDAAEA5u, 0x3F0BE256u, 0x432EF4C2u, 0xBF70D2AFu, 0x3EB798BEu, 0x3EC3BC9Cu};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0x3EE679D5u, 0xBFF7AFE0u, 0x409E5103u, 0xC129CAA3u, 0x3E8E9726u, 0x3ECDDDE6u, 0x3FA16D00u, 0xBF872D2Du, 0x41E2E516u, 0x41208A08u, 0xC096E978u, 0xC2079115u, 0x40830A2Eu, 0x3F666F46u, 0x428ED96Au, 0x4195414Fu};
static const uint32_t d27[16] __attribute__((aligned(16))) = {0x3E1EFBEEu, 0xC134895Cu, 0x3DF4AB90u, 0x3F6A609Bu, 0x3C4C6785u, 0x3D6870EDu, 0x3ED5B18Eu, 0x3F39DABCu, 0xC2FFCD69u, 0x3CBC733Cu, 0x436E258Eu, 0x3FE67ADFu, 0x3F081CA1u, 0xBE229742u, 0xC08087A5u, 0x41676A38u};
static const uint32_t d28[16] __attribute__((aligned(16))) = {0xBE66E860u, 0xC1D38931u, 0xC0C7F1EBu, 0xBE7741E6u, 0xBCB9651Au, 0x41584C92u, 0x3CD4A384u, 0x3FF0F673u, 0xC0899B36u, 0xC13AEE46u, 0x42251C79u, 0xBEFFA53Eu, 0xBF673F04u, 0xBEA906EEu, 0x3DC08544u, 0xC0562166u};

int main(void)
{
    /* ---- CASE 01 [normal] M=N=K=4, so nho / 2^-n -> ket qua chinh xac ---- */
    ct_set(0, d0);  /* A */
    ct_set(1, d1);  /* B */
    ct_set(4, d2);  /* C */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x08180a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmacc.s acc0, tr1, tr0 */
    ct_dump(&ct_out[1]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] M=N=K=4, ngau nhien (lam tron moi buoc FMA) ---- */
    ct_set(2, d3);  /* tr2 FP32 ngau nhien */
    ct_set(3, d4);  /* tr3 FP32 ngau nhien */
    ct_set(5, d5);  /* acc1 FP32 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x08390aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmacc.s acc1, tr3, tr2 */
    ct_dump(&ct_out[129]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] tile chua day M=3 N=2 K=3 ---- */
    ct_set(0, d6);  /* tr0 FP32 ngau nhien */
    ct_set(1, d7);  /* tr1 FP32 ngau nhien */
    ct_set(6, d8);  /* acc2 FP32 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x08180b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmacc.s acc2, tr1, tr0 */
    ct_dump(&ct_out[257]);
    ct_out[0] = 3;

    /* ---- CASE 04 [normal] K = 1: tich ngoai ---- */
    ct_set(1, d9);  /* tr1 FP32 ngau nhien */
    ct_set(2, d10);  /* tr2 FP32 ngau nhien */
    ct_set(7, d11);  /* acc3 FP32 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x08288bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmacc.s acc3, tr2, tr1 */
    ct_dump(&ct_out[385]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] gia tri dac biet: inf*0 -> NaN, inf-inf, NaN lan truyen, -0 + -0 ---- */
    ct_set(0, d12);  /* A */
    ct_set(1, d13);  /* B */
    ct_set(4, d14);  /* C */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x08180a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmacc.s acc0, tr1, tr0 */
    ct_dump(&ct_out[513]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] triet tieu lon 1e20 + 1 - 1e20 (phu thuoc thu tu cong DiP) ---- */
    ct_set(2, d15);  /* A */
    ct_set(3, d16);  /* B */
    ct_set(4, d17);  /* acc0 = 0x00000000 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x08390a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmacc.s acc0, tr3, tr2 */
    ct_dump(&ct_out[641]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] tran so -> +inf, underflow -> subnormal ---- */
    ct_set(0, d18);  /* A */
    ct_set(1, d19);  /* B */
    ct_set(6, d20);  /* acc2 = 0x00000000 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x08180b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmacc.s acc2, tr1, tr0 */
    ct_dump(&ct_out[769]);
    ct_out[0] = 7;

    /* ---- CASE 08 [edge] K = 8 > 4 -> illegal, khong ghi C ---- */
    ct_set(0, d21);  /* tr0 FP32 ngau nhien */
    ct_set(1, d22);  /* tr1 FP32 ngau nhien */
    ct_set(5, d23);  /* acc1 FP32 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1004002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 8 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x08180aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmacc.s acc1, tr1, tr0 */
    ct_dump(&ct_out[897]);
    ct_out[0] = 8;

    /* ---- CASE 09 [edge] M = 0: C giu nguyen ---- */
    ct_set(0, d24);  /* tr0 FP32 ngau nhien */
    ct_set(1, d25);  /* tr1 FP32 ngau nhien */
    ct_set(4, d26);  /* acc0 FP32 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 0 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x08180a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmacc.s acc0, tr1, tr0 */
    ct_dump(&ct_out[1025]);
    ct_out[0] = 9;

    /* ---- CASE 10 [edge] ms1 = ms2 = tr3, md = acc3 ---- */
    ct_set(3, d27);  /* tr3 FP32 ngau nhien */
    ct_set(7, d28);  /* acc3 FP32 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x08398bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmacc.s acc3, tr3, tr3 */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    /* ---- CASE 11 [edge] mfmacc.s.h (s_size = 01, nguon FP16) chua ho tro -> phai bi bo qua ---- */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x08140a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmacc.s.h acc0, tr1, tr0  [phai bi tu choi] */
    ct_dump(&ct_out[1281]);
    ct_out[0] = 11;

    return 0;
}
