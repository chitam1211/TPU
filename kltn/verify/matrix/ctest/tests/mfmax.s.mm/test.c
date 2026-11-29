/* =============================================================================
 * Test C lenh : mfmax.s.mm
 * Nhom lenh   : Element-wise floating-point (FP32, matrix-matrix)
 * Cu phap     : mfmax.s.mm md, ms2, ms1
 * Ngu nghia   : md[i][j] = fmax(ms2[i][j], ms1[i][j]) (RISC-V: NaN bi bo qua, -0 < +0)
 *               lam tron RNE (xmfrm mac dinh); chi xet tile mtilem x mtilen
 * Danh sach case:
 *   01 [normal] tile 4x4, so FP32 de doc
 *   02 [normal] tile 4x4, so FP32 ngau nhien (lam tron RNE)
 *   03 [normal] tile chua day M=2 N=3; ngoai tile agnostic
 *   04 [edge  ] gia tri dac biet: +-0, +-inf, qNaN, sNaN, FLT_MAX, subnormal
 *   05 [edge  ] lam tron hoa (tie-to-even), tran so, underflow ve subnormal/0, triet tieu -> +0
 *   06 [edge  ] trung thanh ghi md = ms1 = ms2 (acc3 OP acc3)
 *   07 [edge  ] tile rong mtilem = 0
 *   08 [edge  ] cau hinh vuot gioi han M=6 N=5 -> illegal, khong ghi md (proposal 5.5.2)
 *   09 [edge  ] dang .mv.i (imm3 = 0) cua lenh FP chua ho tro -> phai bi bo qua
 *   10 [edge  ] FP16 (s_size = d_size = 01) chua ho tro -> phai bi bo qua
 * Ghi chu     : fflags cua core ma tran khong doc duoc tu CPU -> chi so gia tri (NaN canonical, inf, subnormal).
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

uint32_t ct_out[1281] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x3F800000u, 0x40000000u, 0x40400000u, 0x40800000u, 0xBFC00000u, 0x3E800000u, 0x41200000u, 0xC2C80000u, 0x447A2000u, 0xBE000000u, 0x40E00000u, 0x47800000u, 0x40700000u, 0xC1000000u, 0x3F000000u, 0x4640E400u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x3F000000u, 0xC0000000u, 0x3FC00000u, 0x40800000u, 0x40200000u, 0x3F400000u, 0xC1200000u, 0x3C23D70Au, 0x3F000000u, 0x41000000u, 0xC0400000u, 0x44800000u, 0xC0700000u, 0x40000000u, 0x3F000000u, 0xBF800000u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x41B78940u, 0x3E3E1A05u, 0xBFA906C5u, 0x3E380803u, 0x4201CED7u, 0x3D195444u, 0xBEA9E01Fu, 0x3DBD17D2u, 0x3FC818DFu, 0xBE7DB8BDu, 0xC02EE4DBu, 0x3C5C8497u, 0x3EBC6F2Cu, 0xBFB3ABEBu, 0xBDAED283u, 0x3F310BDCu};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0xC15B0099u, 0xC194D22Fu, 0xC2456D3Cu, 0x3FF391F6u, 0x3E8C07BCu, 0xBFC2B03Eu, 0xC139CE5Cu, 0x3FFC3897u, 0xBEF08496u, 0xBFF0ABE6u, 0x41A15C86u, 0x3CBFFD98u, 0x3F1BDFF4u, 0x4056E2C9u, 0xBF78F2D4u, 0x41FC471Du};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x400D3E1Du, 0x3E7FFD26u, 0xC15D7EF3u, 0xBF3EA146u, 0xBEDBCEE6u, 0x3EA040F6u, 0xBE9B03ADu, 0x40132D34u, 0x3E602FABu, 0xBF12CDA3u, 0x3DFC9AEAu, 0x3E4EB40Au, 0x40DCA3FDu, 0x40132FFBu, 0x421CB099u, 0x3DBB98FFu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0xC2697E49u, 0x3FBEBA43u, 0x3FD2DAEFu, 0xC1DC6D60u, 0xBEDC0A9Au, 0xBD3BB172u, 0xBE197FCBu, 0xBF5CD315u, 0x3F33226Du, 0x3D3B5CA5u, 0x3DD9C676u, 0xBE66FC86u, 0xBF80A1FEu, 0xC2B10D30u, 0xBE34ADCDu, 0x40C34CBDu};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0xD2FF2E14u, 0x171E15A9u, 0x5FFD08BFu, 0x18E11714u, 0xD0127C64u, 0x97F0CFABu, 0x5CFC13B3u, 0x1166FA7Fu, 0x545E2298u, 0xC7BFFCD6u, 0x335AA1BFu, 0x57AD10B4u, 0x3F4AF287u, 0xD09EE8A8u, 0x87F196BDu, 0xF76475D6u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x00000000u, 0x80000000u, 0x7F800000u, 0xFF800000u, 0x7FC00000u, 0x7F800001u, 0x3F800000u, 0xBF800000u, 0x7F7FFFFFu, 0xFF7FFFFFu, 0x00000001u, 0x007FFFFFu, 0x00800000u, 0x40400000u, 0x80000000u, 0x7F800000u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x80000000u, 0x80000000u, 0xFF800000u, 0xFF800000u, 0x3F800000u, 0x3F800000u, 0x7FC00000u, 0x7F800001u, 0x7F7FFFFFu, 0x7F7FFFFFu, 0x00000001u, 0x80000001u, 0x80800000u, 0x00000000u, 0x00000000u, 0x00000000u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x3F800000u, 0x3F800000u, 0x7F7FFFFFu, 0x00800000u, 0x00000001u, 0x80000001u, 0x7149F2CAu, 0x40400000u, 0xBFC00000u, 0x3F800001u, 0x1A000000u, 0x5F800000u, 0x80000000u, 0x00000000u, 0x00800001u, 0x3F800000u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x33800000u, 0x34400000u, 0x7F7FFFFFu, 0x80000001u, 0x00000001u, 0x80000001u, 0x3F800000u, 0x3EAAAAABu, 0x3FC00000u, 0x3F800001u, 0x1A000000u, 0x5F800000u, 0x80000000u, 0x80000000u, 0x80800000u, 0xBF800000u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0xBF4E65AFu, 0xBED79054u, 0xC20BA931u, 0x3E134878u, 0x3D9C56E1u, 0xBD0B9D47u, 0x4158A39Eu, 0xBFBCD3ABu, 0x3D5D8A44u, 0x3FF89475u, 0xC07C76A8u, 0xBF63C587u, 0x3F276B69u, 0xBDC89354u, 0x4021B211u, 0x3F8C470Du};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xBF5FED03u, 0x4032F1A8u, 0x40675CC7u, 0xBE64C442u, 0x3F9831A1u, 0x41349D18u, 0xBF06E5BEu, 0xC144410Du, 0xC095DD1Cu, 0x3D1F5098u, 0x3DB32C16u, 0xC00C4E9Eu, 0xBF65024Du, 0x3EFD8C1Au, 0x3D22593Fu, 0xC10FCD2Cu};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x403BA9D6u, 0x40E8F695u, 0xBEB31779u, 0xC1CE9415u, 0x3F531D22u, 0xBE9CF21Fu, 0xBFE2DFA4u, 0x3E2810CAu, 0xBD6D0093u, 0x431A2888u, 0x42D22D54u, 0x3E2AFA1Cu, 0xBEFD49F3u, 0x3D437192u, 0x40353576u, 0xC18A59E7u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0xC1099F46u, 0x40E5005Fu, 0xBD2F1086u, 0xBFB74A12u, 0x3F2241C2u, 0xBEABBA98u, 0xBF99338Eu, 0xBFECEFA5u, 0x40D5F08Au, 0xBFA16F8Fu, 0xBC7B7786u, 0xBEB60A0Du, 0x3D320E5Du, 0xBF742E02u, 0xBC6E2ED5u, 0x3F0C8A6Cu};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xBDA92940u, 0x3CBD118Du, 0x3F05F1BDu, 0xC16E44D3u, 0x40D39770u, 0x3F7CC2E2u, 0xBB8234F9u, 0xC1DF43CDu, 0x3F656A7Fu, 0xBE657AEAu, 0x3F09FA70u, 0xC0FA7172u, 0xC14E894Au, 0xBD8F2B17u, 0x3EB23402u, 0xBF10E5B6u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0xBE73C446u, 0x406C9076u, 0x40AC7505u, 0xBF52B017u, 0x3B8D95E5u, 0x411C963Fu, 0xBE4D3875u, 0x3D4A87A3u, 0x3FFD9C09u, 0xBFAA3514u, 0xC0411929u, 0x42D3BCE0u, 0xBF5F7C70u, 0xBCA0E7D3u, 0x3C125DBBu, 0x3E1C5F7Bu};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0xBE36147Fu, 0x40411365u, 0x3EAFD7CFu, 0xBCC32213u, 0x3FB3FDB2u, 0x408CF061u, 0xBCE96AF6u, 0x3CD13BBAu, 0xBFEB5961u, 0xC0847DD5u, 0x3D372EABu, 0xBF99D276u, 0xC174465Au, 0x3F163DA3u, 0x3EC23B12u, 0xC0546392u};

int main(void)
{
    /* ---- CASE 01 [normal] tile 4x4, so FP32 de doc ---- */
    ct_set(5, d0);  /* ms2 */
    ct_set(6, d1);  /* ms1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmax.s.mm acc0, acc1, acc2 */
    ct_dump(&ct_out[1]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] tile 4x4, so FP32 ngau nhien (lam tron RNE) ---- */
    ct_set(6, d2);  /* acc2 FP32 ngau nhien */
    ct_set(7, d3);  /* acc3 FP32 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3beb9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmax.s.mm acc1, acc2, acc3 */
    ct_dump(&ct_out[129]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] tile chua day M=2 N=3; ngoai tile agnostic ---- */
    ct_set(5, d4);  /* acc1 FP32 ngau nhien */
    ct_set(6, d5);  /* acc2 FP32 ngau nhien */
    ct_set(4, d6);  /* acc0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmax.s.mm acc0, acc1, acc2 */
    ct_dump(&ct_out[257]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] gia tri dac biet: +-0, +-inf, qNaN, sNaN, FLT_MAX, subnormal ---- */
    ct_set(5, d7);  /* ms2 */
    ct_set(6, d8);  /* ms1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmax.s.mm acc0, acc1, acc2 */
    ct_dump(&ct_out[385]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] lam tron hoa (tie-to-even), tran so, underflow ve subnormal/0, triet tieu -> +0 ---- */
    ct_set(5, d9);  /* ms2 */
    ct_set(6, d10);  /* ms1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3bdb1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmax.s.mm acc3, acc1, acc2 */
    ct_dump(&ct_out[513]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] trung thanh ghi md = ms1 = ms2 (acc3 OP acc3) ---- */
    ct_set(7, d11);  /* acc3 FP32 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3bfb9bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmax.s.mm acc3, acc3, acc3 */
    ct_dump(&ct_out[641]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] tile rong mtilem = 0 ---- */
    ct_set(5, d12);  /* acc1 FP32 ngau nhien */
    ct_set(6, d13);  /* acc2 FP32 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 0 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmax.s.mm acc0, acc1, acc2 */
    ct_dump(&ct_out[769]);
    ct_out[0] = 7;

    /* ---- CASE 08 [edge] cau hinh vuot gioi han M=6 N=5 -> illegal, khong ghi md (proposal 5.5.2) ---- */
    ct_set(5, d14);  /* acc1 FP32 ngau nhien */
    ct_set(6, d15);  /* acc2 FP32 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2003002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 6 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 5 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmax.s.mm acc0, acc1, acc2 */
    ct_dump(&ct_out[897]);
    ct_out[0] = 8;

    /* ---- CASE 09 [edge] dang .mv.i (imm3 = 0) cua lenh FP chua ho tro -> phai bi bo qua ---- */
    ct_set(5, d16);  /* acc1 FP32 ngau nhien */
    ct_set(6, d17);  /* acc2 FP32 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x385b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmax acc0, acc1, acc2[0] (.mv.i)  [phai bi tu choi] */
    ct_dump(&ct_out[1025]);
    ct_out[0] = 9;

    /* ---- CASE 10 [edge] FP16 (s_size = d_size = 01) chua ho tro -> phai bi bo qua ---- */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3bd7162b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmax.h.mm acc0, acc1, acc2  [phai bi tu choi] */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    return 0;
}
