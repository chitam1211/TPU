/* =============================================================================
 * Test C lenh : mfsub.s.mm
 * Nhom lenh   : Element-wise floating-point (FP32, matrix-matrix)
 * Cu phap     : mfsub.s.mm md, ms2, ms1
 * Ngu nghia   : md[i][j] = ms2[i][j] - ms1[i][j] (FP32, RNE)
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
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x3F3D1232u, 0x3E7C2C75u, 0xBFF8B8FDu, 0x3FEE061Fu, 0xBCA19631u, 0xBF9649EDu, 0xBE772661u, 0x3F626D5Du, 0xBE70CA0Eu, 0x3FE06966u, 0x3F289A77u, 0xC08E06B6u, 0x3FCC3692u, 0x40BB3C53u, 0xBD809749u, 0xBE4FDECFu};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x3E473564u, 0xC20DF588u, 0x4180550Au, 0xBC1C16BEu, 0xBEB4EC4Du, 0x4093E911u, 0x3FE5C36Fu, 0x4029B97Du, 0xC2FB438Eu, 0xBF65FB94u, 0xBEBCB8AEu, 0xC0BB98D6u, 0xBE962419u, 0x3D7015EDu, 0x426E5E23u, 0x407D46ABu};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0xC21D640Bu, 0xC14FAD47u, 0xBF6A4DAEu, 0x40D8B840u, 0x3CA899D6u, 0xBFF76577u, 0x3F87D1CCu, 0x40EEBCCDu, 0x40682D89u, 0xC212D4C2u, 0xBD3B0512u, 0x413B10C1u, 0x3C60FCF2u, 0xBFDC33CBu, 0xBFE0F8B7u, 0x3E7607E1u};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x3D4C6705u, 0xC28F629Bu, 0xC05F4D5Fu, 0x3F3D2687u, 0xC020074Fu, 0x4220E602u, 0xBBB4CFD2u, 0xC1932FC9u, 0x3ED6AEC9u, 0xBEDFD384u, 0x3FEF8C15u, 0x3FB3600Bu, 0xBC42568Eu, 0xC1BCFC88u, 0x3ECD3311u, 0x4240D5A4u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x992BF2B4u, 0x01D932DAu, 0xCED29D57u, 0x7A40A2C4u, 0x7967C3C3u, 0xC5A27BC7u, 0xEC8785F9u, 0x141E8253u, 0xB78FBB94u, 0xDD930C61u, 0xDD3FC8ACu, 0xED9CE30Cu, 0x25C29914u, 0xF25DED94u, 0x05025DA3u, 0x44B47762u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x00000000u, 0x80000000u, 0x7F800000u, 0xFF800000u, 0x7FC00000u, 0x7F800001u, 0x3F800000u, 0xBF800000u, 0x7F7FFFFFu, 0xFF7FFFFFu, 0x00000001u, 0x007FFFFFu, 0x00800000u, 0x40400000u, 0x80000000u, 0x7F800000u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x80000000u, 0x80000000u, 0xFF800000u, 0xFF800000u, 0x3F800000u, 0x3F800000u, 0x7FC00000u, 0x7F800001u, 0x7F7FFFFFu, 0x7F7FFFFFu, 0x00000001u, 0x80000001u, 0x80800000u, 0x00000000u, 0x00000000u, 0x00000000u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x3F800000u, 0x3F800000u, 0x7F7FFFFFu, 0x00800000u, 0x00000001u, 0x80000001u, 0x7149F2CAu, 0x40400000u, 0xBFC00000u, 0x3F800001u, 0x1A000000u, 0x5F800000u, 0x80000000u, 0x00000000u, 0x00800001u, 0x3F800000u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x33800000u, 0x34400000u, 0x7F7FFFFFu, 0x80000001u, 0x00000001u, 0x80000001u, 0x3F800000u, 0x3EAAAAABu, 0x3FC00000u, 0x3F800001u, 0x1A000000u, 0x5F800000u, 0x80000000u, 0x80000000u, 0x80800000u, 0xBF800000u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x3D775939u, 0xBE9A5B2Cu, 0xBEB0FADCu, 0xC2446F21u, 0xBE8EF668u, 0xC08E7A4Au, 0x4174B442u, 0xBE8FEE46u, 0x3B9F82E6u, 0xBD0A70E2u, 0xBE9BD1C2u, 0x3ED746B4u, 0x40F3F8B0u, 0x3F0FEE40u, 0x3D33AD84u, 0x3F2E736Bu};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x3EC7EB1Au, 0xC106DD59u, 0x3E611491u, 0x3F744C81u, 0xBD876280u, 0xBFCB50A9u, 0xBEAFF15Au, 0xBDF825D7u, 0x405970A8u, 0x3F1C47AAu, 0xC2370759u, 0xBE2664EDu, 0x3E21CDD7u, 0x3DCAC646u, 0xBDF6FA78u, 0xC2FD9DE4u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0xBC851895u, 0x406A6C7Au, 0x3F0EC458u, 0xC16751C4u, 0x3C5C26CAu, 0x41EE3449u, 0x3D1C331Au, 0x41618BD4u, 0x3EC671A3u, 0x3D89B256u, 0x40ADB61Eu, 0x400FD9ADu, 0xBD1587D7u, 0x3F377A85u, 0xC01A8087u, 0xBD13171Cu};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x40D8C089u, 0xC326D8DDu, 0x405AE97Bu, 0xBE1E06F0u, 0xBEE4082Au, 0xBBA3DB5Bu, 0xC1A4D2DDu, 0xC0BD7EC1u, 0x40D9EDAFu, 0xBCAC598Fu, 0x3D1EA581u, 0xC0BCF781u, 0xBF193A56u, 0x4241235Fu, 0x3F6E97EAu, 0x425C7D28u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xC01FA89Fu, 0x404FCB13u, 0x40354BCEu, 0xC042FBD3u, 0x40C2306Eu, 0xBD0AAC69u, 0x411DEBE1u, 0xC173A315u, 0x3DAB2CABu, 0xBE1511F8u, 0xBD29B824u, 0xBC618F29u, 0xBEF9EED9u, 0x4261B783u, 0xC019BDA7u, 0xBE05CAE5u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x3D32193Eu, 0xBE46B1A0u, 0x4063EC59u, 0x3E112A9Du, 0x3F6D57CAu, 0xC0658AE8u, 0x40FC749Du, 0xBCFCC92Fu, 0x3F4CF32Du, 0x42B3172Cu, 0x3FC67462u, 0x42BF2FC1u, 0xC27E75DBu, 0x3EEE9866u, 0xBFFE0BBBu, 0x406EF02Bu};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x41D78DD3u, 0x42A6082Eu, 0x3EBE4447u, 0xBF741B87u, 0xC0472C52u, 0xC00038E2u, 0xBC91C65Du, 0xC1772EB6u, 0xBD5C294Du, 0xBF02C89Fu, 0x3FED57D7u, 0xBC6ECA3Bu, 0xBC5AB5E3u, 0x4227C00Eu, 0xBF06A1EFu, 0xC1B99990u};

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
      __asm__ volatile(".word 0x1bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfsub.s.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x1beb9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mfsub.s.mm acc1, acc2, acc3 */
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
      __asm__ volatile(".word 0x1bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfsub.s.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x1bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfsub.s.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x1bdb1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mfsub.s.mm acc3, acc1, acc2 */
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
      __asm__ volatile(".word 0x1bfb9bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mfsub.s.mm acc3, acc3, acc3 */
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
      __asm__ volatile(".word 0x1bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfsub.s.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x1bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfsub.s.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x185b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfsub acc0, acc1, acc2[0] (.mv.i)  [phai bi tu choi] */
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
      __asm__ volatile(".word 0x1bd7162b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfsub.h.mm acc0, acc1, acc2  [phai bi tu choi] */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    return 0;
}
