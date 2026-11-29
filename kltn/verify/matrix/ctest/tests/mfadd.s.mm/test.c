/* =============================================================================
 * Test C lenh : mfadd.s.mm
 * Nhom lenh   : Element-wise floating-point (FP32, matrix-matrix)
 * Cu phap     : mfadd.s.mm md, ms2, ms1
 * Ngu nghia   : md[i][j] = ms2[i][j] + ms1[i][j] (FP32, RNE)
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
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x3C8A2E41u, 0xBE247A2Du, 0xBF5D855Eu, 0xC0577B53u, 0x3F85F554u, 0xC0418125u, 0x3BD44869u, 0xBF409A1Au, 0x40843690u, 0xC24690D4u, 0x3E5D593Cu, 0x41D5B351u, 0xBFADAF09u, 0x403432C5u, 0x40C3A58Eu, 0x4074AC6Au};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x40B6CDF2u, 0x426127FDu, 0x414FCD58u, 0xBEB02544u, 0xBF24A64Eu, 0x416E8527u, 0x404CFF78u, 0x3DAD13E3u, 0x3D7BB750u, 0xC23B1B9Bu, 0x40706DD3u, 0x3D5F5EADu, 0x3D96F2F0u, 0xBF545FD0u, 0x4054661Bu, 0xBE87E664u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0xBE828172u, 0xBFBA9618u, 0x3D57AF55u, 0x3EBD6F6Du, 0xC1D10A0Cu, 0xBEC83C70u, 0x406B6ADAu, 0x3C64E7A0u, 0xBD88347Cu, 0x42ECE3B2u, 0xBFB107A8u, 0x40B07A9Fu, 0x3F2FA32Eu, 0xBF2F55D7u, 0x3D9DADAEu, 0x3EF5F4F7u};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0xBDA517BCu, 0xBFEC3251u, 0xBF0B13D7u, 0x3E9943B0u, 0xBF258CD3u, 0x41B34137u, 0x3C471C2Au, 0x3DDE589Eu, 0xBC7CCE9Eu, 0x400F4882u, 0x3FCCB6B8u, 0xBEABEF08u, 0x3E90E783u, 0x40BD27D2u, 0xBE595554u, 0xBF71204Cu};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x23D8E0A5u, 0x931C3AF9u, 0xDABB2638u, 0x160673E4u, 0x9954F3C2u, 0x28ACDEA0u, 0x3ED859FEu, 0x7F4E0A7Du, 0x867CABC4u, 0x0ADAAE15u, 0x3F67E93Du, 0xFFA5E45Bu, 0x86E6D94Bu, 0xD74971E1u, 0xE7288A96u, 0x84AEF7B3u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x00000000u, 0x80000000u, 0x7F800000u, 0xFF800000u, 0x7FC00000u, 0x7F800001u, 0x3F800000u, 0xBF800000u, 0x7F7FFFFFu, 0xFF7FFFFFu, 0x00000001u, 0x007FFFFFu, 0x00800000u, 0x40400000u, 0x80000000u, 0x7F800000u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x80000000u, 0x80000000u, 0xFF800000u, 0xFF800000u, 0x3F800000u, 0x3F800000u, 0x7FC00000u, 0x7F800001u, 0x7F7FFFFFu, 0x7F7FFFFFu, 0x00000001u, 0x80000001u, 0x80800000u, 0x00000000u, 0x00000000u, 0x00000000u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x3F800000u, 0x3F800000u, 0x7F7FFFFFu, 0x00800000u, 0x00000001u, 0x80000001u, 0x7149F2CAu, 0x40400000u, 0xBFC00000u, 0x3F800001u, 0x1A000000u, 0x5F800000u, 0x80000000u, 0x00000000u, 0x00800001u, 0x3F800000u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x33800000u, 0x34400000u, 0x7F7FFFFFu, 0x80000001u, 0x00000001u, 0x80000001u, 0x3F800000u, 0x3EAAAAABu, 0x3FC00000u, 0x3F800001u, 0x1A000000u, 0x5F800000u, 0x80000000u, 0x80000000u, 0x80800000u, 0xBF800000u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x3DD3D0DBu, 0x3E6A2523u, 0x3E9AD4A1u, 0xC0C19282u, 0xBE6D4CFEu, 0xBC7788ECu, 0xC0A56E50u, 0xBFAE151Au, 0xBF646D0Bu, 0x41EF1E5Au, 0x4026D68Fu, 0x4322FC7Au, 0x4017FF29u, 0x3FC8CA81u, 0xC0ED0A0Du, 0x3D3E8126u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x3D7EF84Cu, 0xC02FA24Cu, 0xBDCD1964u, 0xBD73A8F1u, 0x40DACD43u, 0x4372AAF0u, 0xBCF4A796u, 0x3E0FCC06u, 0x3DFFC013u, 0xBF8BA916u, 0x3E5A9E65u, 0xBED7BC1Du, 0x3D0E710Au, 0x3FD203EEu, 0x42BC368Cu, 0x404D8EA7u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0xBCF42781u, 0x3F35A972u, 0xC09B5A25u, 0x3E9BDA9Fu, 0xBE5D1104u, 0x3EA5A45Bu, 0x3C80E1B2u, 0xBD54AF33u, 0x410799C1u, 0xC0F2B9F6u, 0xC2201725u, 0xBFD416B9u, 0x3F22D159u, 0x42ED7591u, 0xC2A5077Au, 0xBF9CA27Bu};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x3CE53C4Bu, 0xBF4C3EADu, 0x41613C57u, 0xBE2F7FB6u, 0x3ED79FE6u, 0x3EB5B066u, 0x3EE2C8CDu, 0xC0EBD626u, 0xBC57F341u, 0x3FBB6D57u, 0xC02C8C5Fu, 0x3DFB52D2u, 0xC02BF8F0u, 0xBCC3FB97u, 0x3D94EF0Eu, 0x3CCDA1E8u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x3FD82634u, 0xBD93ABA2u, 0xC1117B0Eu, 0x40E7DE5Bu, 0x3FF72884u, 0xC252B077u, 0x3F84E30Eu, 0xBFD75609u, 0xC052165Du, 0xBE311D58u, 0x4048908Cu, 0xBF7E8FC2u, 0xBE7631C2u, 0x3E25A23Fu, 0xBF60B19Bu, 0x41E6C348u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x41FEF1BEu, 0xC17736FAu, 0x3E788EA1u, 0x40877DB8u, 0x42C0A22Fu, 0xC17753DAu, 0x40E571DEu, 0xC0CADE45u, 0xBF97D6ABu, 0xC11019C6u, 0xBF82AD75u, 0xBFF8BD95u, 0x40C3FF5Au, 0x42BF1C5Du, 0x3DCD14BDu, 0xC0F9AA4Fu};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0xBC9F268Eu, 0x3F21FDB7u, 0xC14E704Du, 0xBF0F8F56u, 0x3CD28F54u, 0xBF9CDF7Du, 0xBF022AB6u, 0x413B6AB6u, 0x3EE36075u, 0xBF6A86D7u, 0x3DA2B5F5u, 0xBDD2EEBBu, 0xC28E701Au, 0x3ECF932Eu, 0xC08C2679u, 0x3D19F1C9u};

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
      __asm__ volatile(".word 0x0bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfadd.s.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x0beb9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mfadd.s.mm acc1, acc2, acc3 */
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
      __asm__ volatile(".word 0x0bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfadd.s.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x0bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfadd.s.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x0bdb1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mfadd.s.mm acc3, acc1, acc2 */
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
      __asm__ volatile(".word 0x0bfb9bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mfadd.s.mm acc3, acc3, acc3 */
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
      __asm__ volatile(".word 0x0bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfadd.s.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x0bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfadd.s.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x085b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfadd acc0, acc1, acc2[0] (.mv.i)  [phai bi tu choi] */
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
      __asm__ volatile(".word 0x0bd7162b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfadd.h.mm acc0, acc1, acc2  [phai bi tu choi] */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    return 0;
}
