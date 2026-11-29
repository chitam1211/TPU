/* =============================================================================
 * Test C lenh : mfmul.s.mm
 * Nhom lenh   : Element-wise floating-point (FP32, matrix-matrix)
 * Cu phap     : mfmul.s.mm md, ms2, ms1
 * Ngu nghia   : md[i][j] = ms2[i][j] * ms1[i][j] (FP32, RNE)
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
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x40DC063Au, 0xC05E67C1u, 0xC00E1BEBu, 0xBCF30FDDu, 0xC365C336u, 0xBF2626EFu, 0xC2457A90u, 0x3E4134FAu, 0x3FC1E5ECu, 0x3EBC0EA5u, 0xBFAAD1EDu, 0xBC9E5DD0u, 0x42FE8EEBu, 0xBCBA4644u, 0xBE307E8Bu, 0xC0D16F43u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0xBE20FA83u, 0x3D61FA58u, 0x3F67C604u, 0x3F736DF6u, 0xBEE532F8u, 0xBE17C6C2u, 0xBFAFD7A0u, 0xC0A64793u, 0xBEA307F5u, 0x3E0E8F7Fu, 0x43132C0Eu, 0x40B0AF64u, 0xBCCA480Au, 0x3FB996A8u, 0x3DC6565Au, 0xC3647051u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x3DC8D537u, 0xBFDC1EE9u, 0x412E413Du, 0xBEE5B0D1u, 0xBFFDA84Bu, 0xBF2A6D23u, 0xBE6F150Fu, 0x427329E2u, 0xC25EBDFFu, 0xC071E6C3u, 0x3DA5FCB6u, 0x3FD52AE1u, 0x3FAE9EF1u, 0xBEFD32F8u, 0x3E59E1A4u, 0x4178DFBFu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0xBF5B8868u, 0x4277EFA7u, 0x4014D46Fu, 0xC11F8EA3u, 0x4040AE10u, 0xBFEA584Bu, 0x414CE447u, 0x3EBE266Au, 0x3D848D6Du, 0x3CFC5A05u, 0xC2D21C5Cu, 0xBCFEBE21u, 0x3FE8C5F3u, 0x41D94D59u, 0xBEEA607Cu, 0xC1290B31u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0xB68743EFu, 0xFA9B2E7Au, 0xAE24FCCEu, 0x72E5505Bu, 0x3E49CF3Du, 0x1BD84267u, 0x6719C9D6u, 0xE3C0BC55u, 0xF4FC5D96u, 0xF8BD1368u, 0xDC427EC5u, 0xB52A6D90u, 0xFF89C549u, 0x1CC040C6u, 0xC8F07131u, 0x4B24E403u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x00000000u, 0x80000000u, 0x7F800000u, 0xFF800000u, 0x7FC00000u, 0x7F800001u, 0x3F800000u, 0xBF800000u, 0x7F7FFFFFu, 0xFF7FFFFFu, 0x00000001u, 0x007FFFFFu, 0x00800000u, 0x40400000u, 0x80000000u, 0x7F800000u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x80000000u, 0x80000000u, 0xFF800000u, 0xFF800000u, 0x3F800000u, 0x3F800000u, 0x7FC00000u, 0x7F800001u, 0x7F7FFFFFu, 0x7F7FFFFFu, 0x00000001u, 0x80000001u, 0x80800000u, 0x00000000u, 0x00000000u, 0x00000000u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x3F800000u, 0x3F800000u, 0x7F7FFFFFu, 0x00800000u, 0x00000001u, 0x80000001u, 0x7149F2CAu, 0x40400000u, 0xBFC00000u, 0x3F800001u, 0x1A000000u, 0x5F800000u, 0x80000000u, 0x00000000u, 0x00800001u, 0x3F800000u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x33800000u, 0x34400000u, 0x7F7FFFFFu, 0x80000001u, 0x00000001u, 0x80000001u, 0x3F800000u, 0x3EAAAAABu, 0x3FC00000u, 0x3F800001u, 0x1A000000u, 0x5F800000u, 0x80000000u, 0x80000000u, 0x80800000u, 0xBF800000u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0xC0B665A3u, 0x4017D6B9u, 0xC095463Cu, 0x4000244Du, 0x3FE91932u, 0xBD2D9774u, 0xBD1B4CA1u, 0xC1A2E16Cu, 0xBF7BFA01u, 0xBF37F9BEu, 0xBF554C2Au, 0x3D6A25B3u, 0xC21B83D3u, 0x4043107Du, 0x4004829Du, 0x3FD52954u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xBEB72858u, 0xC00EDD52u, 0xBDBA409Bu, 0xC3458CE3u, 0x3E2E3649u, 0xBEA351C8u, 0xC1277578u, 0x408E0906u, 0x410362D0u, 0x3C2C8CBFu, 0xBEDAFFBAu, 0x3F5CC81Du, 0xBF7421FEu, 0x3EA79523u, 0x3F283984u, 0x3C3B5A07u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x3EF99A88u, 0x3F35B4F7u, 0xC010D71Fu, 0xBD0EE4B1u, 0xBFEF9AF5u, 0x4022B4E0u, 0xBC0B5422u, 0x3E498847u, 0x3D0B67E2u, 0x3DE653C0u, 0x3F7A1A14u, 0xC1C27503u, 0x3EA6D714u, 0xC1722DA8u, 0x3E9C4668u, 0xBF9834EDu};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0xBF2F21C7u, 0xC1DA61F1u, 0xBBF55CB3u, 0x3E16C1E0u, 0xC1954992u, 0xBEF2EE22u, 0x406DFC0Cu, 0x3E82C65Bu, 0x405FF864u, 0x3DB4969Eu, 0xBFB93F26u, 0xBF3F74E3u, 0x408E35C5u, 0xBD2C1266u, 0xBFAA7BB6u, 0x3F8195D8u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xBF74689Cu, 0xBCF76370u, 0xBD68754Du, 0xBD49F965u, 0xBFBBFEDCu, 0xC0396B1Bu, 0xC1F603A2u, 0xBFA42C70u, 0x3FDFE970u, 0x3E207C75u, 0x3E53CBDEu, 0xBFBA1E9Fu, 0x3F653818u, 0x3E868327u, 0x42DD734Fu, 0x3DF50801u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x41E6ACA1u, 0x3F43BF84u, 0x42377EBAu, 0x3C505951u, 0x3ED180A3u, 0xBD2E2BCAu, 0x3DBFA7B4u, 0xBEF604CAu, 0xC02853E8u, 0x42EE33F8u, 0x40A2B7F4u, 0x3EE66C3Eu, 0xBBF3CBF7u, 0x3E8B5BE9u, 0x40C73D4Fu, 0xBFF34001u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x3E5DB02Cu, 0xBECB4872u, 0xBFE92D57u, 0xBD8B6C73u, 0xBD940D17u, 0x40EFEF18u, 0xBFA134AFu, 0xC14ED6D5u, 0x3DE872BEu, 0xBF15B1DAu, 0x4189562Du, 0x3E498871u, 0xC11291DDu, 0xBC198883u, 0x40A8A9CEu, 0x3CAEE62Du};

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
      __asm__ volatile(".word 0x2bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmul.s.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x2beb9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmul.s.mm acc1, acc2, acc3 */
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
      __asm__ volatile(".word 0x2bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmul.s.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x2bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmul.s.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x2bdb1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmul.s.mm acc3, acc1, acc2 */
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
      __asm__ volatile(".word 0x2bfb9bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmul.s.mm acc3, acc3, acc3 */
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
      __asm__ volatile(".word 0x2bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmul.s.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x2bdb1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmul.s.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x285b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmul acc0, acc1, acc2[0] (.mv.i)  [phai bi tu choi] */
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
      __asm__ volatile(".word 0x2bd7162b" :: "r"(a_), "r"(b_) : "memory"); }  /* mfmul.h.mm acc0, acc1, acc2  [phai bi tu choi] */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    return 0;
}
