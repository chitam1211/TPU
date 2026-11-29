/* =============================================================================
 * Test C lenh : mfmin.s.mm
 * Nhom lenh   : Element-wise floating-point (FP32, matrix-matrix)
 * Cu phap     : mfmin.s.mm md, ms2, ms1
 * Ngu nghia   : md[i][j] = fmin(ms2[i][j], ms1[i][j])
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
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x425DEE18u, 0xC2125AC9u, 0x41C067D6u, 0xC22A0FABu, 0x3D86119Du, 0xC02C5085u, 0xC2D52402u, 0x3F9F8570u, 0x3DA8A394u, 0x3F622B7Cu, 0x41227C7Bu, 0x3F00231Eu, 0x3D2E616Eu, 0x3CFF991Fu, 0x3D33136Fu, 0x407EE8C5u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0xBF9CF40Du, 0xBEEC9D6Fu, 0x406A831Au, 0xBFCB8B98u, 0xC1399050u, 0xC030935Au, 0x3F22677Du, 0x3DBA1C00u, 0x40358A68u, 0xC1A6FCADu, 0x40EF09EEu, 0xC2FE2777u, 0xBFBDB114u, 0x3EB71B3Fu, 0x412A53FCu, 0x3EF669E9u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0xBC6461EDu, 0x3E4E702Eu, 0x3E15720Du, 0xBD7C36EFu, 0x3CF32FEEu, 0x40042A86u, 0xBC1FD6CCu, 0x3EE3FE44u, 0x3FD74D4Du, 0x3FDC0AE1u, 0x3E48ACFCu, 0x401960F2u, 0x3EB4FCFFu, 0xBF55936Fu, 0xBE94A346u, 0x41CCFED6u};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0xBF81D438u, 0x3F8941FFu, 0xC1081179u, 0x40DB97A3u, 0xBD698AEFu, 0xBEF23774u, 0xBF45CDC4u, 0x40F30307u, 0x3D5C9332u, 0x40604109u, 0x3FA91EAEu, 0xBE2B604Au, 0xBEC4F9D2u, 0xC2EB40B8u, 0x3E79C494u, 0xC0DA7E94u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x354D65AFu, 0xD3DD670Du, 0x5A6A92E2u, 0x29DC9D17u, 0x7B2C4B68u, 0x038BEF14u, 0x646E0009u, 0x10900C8Eu, 0xB8373A3Au, 0x1708E754u, 0x3C0E5EC4u, 0x37311E19u, 0x11BE2C61u, 0xAE9B46CCu, 0xE927F615u, 0xF824E42Fu};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x00000000u, 0x80000000u, 0x7F800000u, 0xFF800000u, 0x7FC00000u, 0x7F800001u, 0x3F800000u, 0xBF800000u, 0x7F7FFFFFu, 0xFF7FFFFFu, 0x00000001u, 0x007FFFFFu, 0x00800000u, 0x40400000u, 0x80000000u, 0x7F800000u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x80000000u, 0x80000000u, 0xFF800000u, 0xFF800000u, 0x3F800000u, 0x3F800000u, 0x7FC00000u, 0x7F800001u, 0x7F7FFFFFu, 0x7F7FFFFFu, 0x00000001u, 0x80000001u, 0x80800000u, 0x00000000u, 0x00000000u, 0x00000000u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x3F800000u, 0x3F800000u, 0x7F7FFFFFu, 0x00800000u, 0x00000001u, 0x80000001u, 0x7149F2CAu, 0x40400000u, 0xBFC00000u, 0x3F800001u, 0x1A000000u, 0x5F800000u, 0x80000000u, 0x00000000u, 0x00800001u, 0x3F800000u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x33800000u, 0x34400000u, 0x7F7FFFFFu, 0x80000001u, 0x00000001u, 0x80000001u, 0x3F800000u, 0x3EAAAAABu, 0x3FC00000u, 0x3F800001u, 0x1A000000u, 0x5F800000u, 0x80000000u, 0x80000000u, 0x80800000u, 0xBF800000u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0xC0D7ED1Cu, 0x3F986CD3u, 0x41FDDED5u, 0x3C677AB7u, 0xBD109BD9u, 0x3DD48D0Au, 0x40BFB40Au, 0x3CA86585u, 0x3ED1FF38u, 0x401C502Fu, 0xBEB3329Bu, 0x3FB0A1F6u, 0x401D2336u, 0xC1A90B4Cu, 0x4046DE4Du, 0xC141077Fu};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xBE08D2FEu, 0x3EE09796u, 0xBDA4439Du, 0x3F375DF7u, 0xBF38CD97u, 0x3BA421A7u, 0xC0B7575Bu, 0xC0520DAAu, 0x3EF26EA6u, 0x3E55807Bu, 0x3EF857EAu, 0x42809281u, 0x3F6380D9u, 0x3D27F0B2u, 0xC05DF6D7u, 0x40D94F82u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x42465781u, 0x3ED84D5Eu, 0xBF993721u, 0x40F5A0D0u, 0x404FCA6Du, 0x3D16016Fu, 0x417C31AFu, 0x3CFA9258u, 0xC13385BCu, 0x3E16260Fu, 0xC00DE3BCu, 0x3F13A723u, 0x4178C637u, 0x41420669u, 0x3DF1F2EAu, 0xBF822C87u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x3DFFFC45u, 0x40F32782u, 0xBEBE6132u, 0xC0AA503Au, 0xBEA41567u, 0xC2D4B548u, 0x42231C30u, 0xBEA1F022u, 0x3D092D99u, 0xC0DE885Cu, 0xBE39042Du, 0xC0EB553Du, 0xC1BFABD9u, 0x3FE923A5u, 0x3FD65E95u, 0xBF30AA6Du};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xBEFA89E1u, 0xBB833416u, 0x40EAC5C2u, 0x3EF909CBu, 0x3CB459D4u, 0x3D2792B3u, 0xBF39297Du, 0xBF23D2C9u, 0x3FC4FFA7u, 0x405DCD81u, 0xC0F692A2u, 0xC2857677u, 0x4072DA96u, 0xBF957BEFu, 0x3EA25606u, 0xC2027081u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0xC0F98247u, 0xC0ADB148u, 0x3E148D52u, 0xBF04DCBAu, 0x429F2C89u, 0x4020D605u, 0x3DC9DC4Cu, 0xBD6DB2B1u, 0xC027A04Eu, 0x41C01217u, 0x40E2B46Au, 0xC0E47678u, 0xBE684CC1u, 0x3EA3E329u, 0x42087026u, 0xC05EF0AEu};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0xBF4C8830u, 0xBE3FC3D5u, 0xC0399B68u, 0xBD506E55u, 0xBF5963A9u, 0xBE44BA50u, 0xC07EA018u, 0xBDFE2560u, 0xC0BB0D70u, 0x3F5DC584u, 0x3E67D190u, 0xBDD58758u, 0xBD2ABE01u, 0x3CFD3DF4u, 0xC049CFFDu, 0x401D6038u};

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
      __asm__ volatile(".word 0x4bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmin.s.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x4beb9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmin.s.mm acc1, acc2, acc3 */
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
      __asm__ volatile(".word 0x4bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmin.s.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x4bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmin.s.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x4bdb1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmin.s.mm acc3, acc1, acc2 */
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
      __asm__ volatile(".word 0x4bfb9bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmin.s.mm acc3, acc3, acc3 */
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
      __asm__ volatile(".word 0x4bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmin.s.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x4bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmin.s.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x485b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmin acc0, acc1, acc2[0] (.mv.i)  [phai bi tu choi] */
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
      __asm__ volatile(".word 0x4bd7162b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmin.h.mm acc0, acc1, acc2  [phai bi tu choi] */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    return 0;
}
