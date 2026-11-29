/* =============================================================================
 * Test C lenh : msll.w.mm
 * Nhom lenh   : Element-wise integer (.w = 32-bit)
 * Cu phap     : msll.w.mm md, ms2, ms1
 * Ngu nghia   : md[i][j] = ms2[i][j] << ms1[i][j][4:0]
 *               chi xet tile mtilem x mtilen; phan tu ngoai tile = agnostic
 * Danh sach case:
 *   01 [normal] tile 4x4, md=acc0 ms2=acc1 ms1=acc2, du lieu ngau nhien
 *   02 [normal] tile 4x4, gia tri de doc, md=acc3 ms2=acc2 ms1=acc0
 *   03 [normal] tile chua day M=3 N=2: chi 3x2 phan tu duoc tinh, phan con lai agnostic
 *   04 [edge  ] gia tri bien cua luong dich: 0, 31, 32, 33, 63, am, 0x80000000
 *   05 [edge  ] trung thanh ghi md = ms2 (ghi de len chinh nguon)
 *   06 [edge  ] trung thanh ghi md = ms1 = ms2 (ca 3 la acc2)
 *   07 [edge  ] tile 1x1 (chi phan tu [0][0])
 *   08 [edge  ] tile rong mtilem = 0: lenh van phai hoan thanh
 *   09 [edge  ] cau hinh vuot gioi han M=7 N=9 -> illegal, khong ghi md (proposal 5.5.1)
 *   10 [edge  ] encoding sai kich thuoc (s_size = d_size = 00) -> phai bi bo qua, trang thai khong doi
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

uint32_t ct_out[1281] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0xAD53B649u, 0x887E9CEEu, 0x23088495u, 0xF8B32C46u, 0x70C331E1u, 0x22D03CFFu, 0x664BE516u, 0xC4D6F06Cu, 0x8EB6BE7Au, 0xE3F1CFDAu, 0xC59C1F64u, 0x816611BFu, 0x85122ED8u, 0x1C1BDEB6u, 0xE844F0ACu, 0x5E395A8Eu};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x803208A6u, 0xE5290621u, 0x355C02A5u, 0xA33516CAu, 0x6A2118E4u, 0xA317B3B4u, 0xBB564089u, 0x6B6BD1A3u, 0x61FC9948u, 0x0D026036u, 0xC30B2A51u, 0x2E0EC31Du, 0xDD437C5Fu, 0x459B4CECu, 0x8A8B1476u, 0x0CA594C2u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xAF9692D0u, 0xAD21AAF5u, 0xB2499CD7u, 0x24B62B5Bu, 0x25F008B4u, 0x82C8BFDDu, 0xCBB53E0Au, 0x570C4F71u, 0x38CDBA49u, 0xC8041CACu, 0xCCE5F416u, 0x2C476447u, 0x1FC1A39Fu, 0x41A9ACBDu, 0xBFD33D8Cu, 0x8C37D0F6u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x80000000u, 0x12345678u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0xF0F0F0F0u, 0x00000001u, 0x0000FFFFu, 0xFFFF0000u, 0x80000001u, 0xDEADBEEFu, 0x00000100u, 0x40000000u, 0xC0000000u, 0x0F0F0F0Fu, 0x00000003u, 0x87654321u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000000u, 0x00000001u, 0x00000002u, 0x00000003u, 0x00000004u, 0x00000005u, 0x00000008u, 0x00000010u, 0x0000001Fu, 0x00000001u, 0x00000007u, 0x0000000Cu, 0x00000003u, 0x0000001Eu, 0x00000000u, 0x0000000Fu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0xA227D18Cu, 0x72385105u, 0x3B6F577Eu, 0xE2428C51u, 0xF64872F3u, 0x56F1E4E2u, 0x45CAE38Eu, 0xA21B080Du, 0xD1819F87u, 0x07499457u, 0xBB2DCFCCu, 0x6344A077u, 0x0C1592E7u, 0xD67D49C6u, 0x11AC689Au, 0xF61455F4u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0xA845E761u, 0xB993E25Du, 0x35F4767Au, 0x2A60634Au, 0xF35B5B61u, 0x12F23C20u, 0xE976FA78u, 0x44782DC0u, 0xFC20E265u, 0x9D7E67B5u, 0xEE349AC8u, 0x56562535u, 0x43FEB4DAu, 0x6038E6C9u, 0xC03BC7D7u, 0x0767C2F0u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x37C12E39u, 0x993C3CDDu, 0x73269F78u, 0x6686B47Eu, 0x51DF794Fu, 0x9C5246A0u, 0xC29B34AEu, 0x47EFAA55u, 0x1981533Cu, 0xF7685950u, 0x7DB2A3ADu, 0xDC4C5BC4u, 0xB551241Bu, 0xE2662C42u, 0x818FECECu, 0xB4E2ACD0u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x80000000u, 0x80000000u, 0x80000000u, 0x80000000u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000001u, 0x12345678u, 0x00000001u, 0xFFFFFFFFu, 0x80000000u, 0xA5A5A5A5u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x00000001u, 0xCAFEBABEu};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x00000000u, 0x0000001Fu, 0x00000020u, 0x00000021u, 0x0000003Fu, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFE1u, 0x00000001u, 0x00000010u, 0x0000001Fu, 0x00000000u, 0x00000020u, 0x0000003Fu, 0xFFFFFFE0u, 0x00000005u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x3E123E10u, 0x4491FD34u, 0x56533591u, 0x81D27E50u, 0x94A47D47u, 0x38F4CF9Du, 0x282809F6u, 0xA6378BB3u, 0xABCB0791u, 0xE4F77EEFu, 0x2AD754A5u, 0xF2D74439u, 0x687DBDE8u, 0x740924C9u, 0xC17F0846u, 0xEBDAD5E1u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x4D49B033u, 0x1C21E085u, 0x24ED0028u, 0x78B588D1u, 0xFF32990Eu, 0xDBA21F9Cu, 0xFFDE3418u, 0x543CEEBAu, 0xE687DCBFu, 0x6C56582Au, 0x35017A04u, 0xFF615676u, 0x0C0A525Bu, 0xC1E96320u, 0x7A99C1E6u, 0xEB04D7FFu};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x75B1632Du, 0x21BEB47Au, 0x45E31991u, 0x2B61C026u, 0x3F2F24DEu, 0x6312F46Fu, 0x0BB8E19Fu, 0x429B60B4u, 0x495F2556u, 0x422EB719u, 0xF70E4932u, 0x83FE29C3u, 0x66C9AB15u, 0x7934E42Fu, 0xA5179072u, 0x77B8D416u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x48B5F4DEu, 0xF5E8FDE2u, 0xE7ABB7D2u, 0x122FB6DCu, 0xEB17B314u, 0x90514763u, 0x6C91CE69u, 0x921242F5u, 0xA47E2825u, 0xFDDD9744u, 0x1A7A8BDAu, 0x32ACDF1Au, 0x6D641CE3u, 0x58AC029Du, 0xE7634909u, 0x6736EDA9u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x76377060u, 0x9CC732DEu, 0xBF867A3Du, 0x29609D94u, 0x555B905Au, 0x46C06202u, 0xF4BE140Eu, 0xA548A4FFu, 0xFF2C9EFCu, 0xA9B1E38Eu, 0x061ED57Eu, 0x81D131D1u, 0xF6C8C846u, 0xE6FE35A1u, 0xD922E669u, 0x5FB08D57u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xD7E87D3Eu, 0x7FD36411u, 0xC4E95C36u, 0xDD6A460Fu, 0xADFDDAC4u, 0xC3C64093u, 0x2EEDE428u, 0x8EFA00F2u, 0xC9397CF3u, 0x445A86F6u, 0xE099099Cu, 0x3ADDBA49u, 0x8C4DE45Cu, 0x58E82B68u, 0x7294931Cu, 0xFB37026Fu};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x6C9B12A2u, 0x1A2A589Au, 0x2E306966u, 0x6647DDC3u, 0x37047F92u, 0xF85A1F4Au, 0x0BA33709u, 0xBF6394BEu, 0x5D3ABF29u, 0x68647406u, 0x910C2AAFu, 0x4CA77EF5u, 0x6A620AE2u, 0x364CCD15u, 0x0D09EFDAu, 0x6D54C7EBu};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0xC9A5D033u, 0xB86A8DEFu, 0x1F5B6633u, 0x113270C0u, 0x54A3CEC9u, 0x7E8E0AEDu, 0x0CFAC097u, 0x5115A6C1u, 0x87EE3013u, 0xC8CD117Fu, 0x1EE87B96u, 0x7C18A947u, 0x02696A26u, 0x92CC1335u, 0xA0CE2A64u, 0x4531D576u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x425DA16Eu, 0xA44FAA32u, 0x2DE4901Eu, 0xD3B8F7A9u, 0xDC1997C2u, 0x60B40948u, 0xB837CDE8u, 0x8AED8AFFu, 0xB59BAB0Au, 0x5E7C242Du, 0xF84267AFu, 0xA8974F1Fu, 0x9907BC60u, 0xDF51AA73u, 0x697066A7u, 0xBAC284CEu};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x196DC3D4u, 0xAA0A7F74u, 0x8B584DF4u, 0xA57FD417u, 0x3DD2FD31u, 0x0A1F988Cu, 0xC7C1F7D6u, 0x9625CD69u, 0xF9840A09u, 0xE9E72DD1u, 0xE868FEBAu, 0xD5F8D55Au, 0x2FE8492Au, 0x1343ADD6u, 0x9D1FC4D8u, 0x8BDB03B1u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0xFC4EFD07u, 0xC903C2E1u, 0x0588661Au, 0xE413181Cu, 0xAF41FC74u, 0x36E7D876u, 0x4A317E44u, 0xE5625AEEu, 0xA7DCDE55u, 0x3C2D0F66u, 0x6314C634u, 0xCA239F8Du, 0x3E7DDB52u, 0xBB953410u, 0x8213693Au, 0x7D6F926Du};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x7F246598u, 0xD2F0A8A6u, 0xCDC971F1u, 0x1554DCB9u, 0x14581BACu, 0x225A4A1Fu, 0x38CD5AFDu, 0x1E1B02D2u, 0xD98F9C02u, 0x896C76E8u, 0x9700C7C7u, 0x49D68347u, 0xDCFBB0FCu, 0x06BB7AA4u, 0x6A64AA08u, 0xA18279C4u};

int main(void)
{
    /* ---- CASE 01 [normal] tile 4x4, md=acc0 ms2=acc1 ms1=acc2, du lieu ngau nhien ---- */
    ct_set(5, d0);  /* acc1 ngau nhien */
    ct_set(6, d1);  /* acc2 ngau nhien */
    ct_set(4, d2);  /* acc0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x97db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msll.w.mm acc0, acc1, acc2 */
    ct_dump(&ct_out[1]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] tile 4x4, gia tri de doc, md=acc3 ms2=acc2 ms1=acc0 ---- */
    ct_set(6, d3);  /* ms2 */
    ct_set(4, d4);  /* ms1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x97ea1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* msll.w.mm acc3, acc2, acc0 */
    ct_dump(&ct_out[129]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] tile chua day M=3 N=2: chi 3x2 phan tu duoc tinh, phan con lai agnostic ---- */
    ct_set(5, d5);  /* acc1 ngau nhien */
    ct_set(6, d6);  /* acc2 ngau nhien */
    ct_set(7, d7);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x97db1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* msll.w.mm acc3, acc1, acc2 */
    ct_dump(&ct_out[257]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] gia tri bien cua luong dich: 0, 31, 32, 33, 63, am, 0x80000000 ---- */
    ct_set(5, d8);  /* ms2 */
    ct_set(6, d9);  /* ms1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x97db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msll.w.mm acc0, acc1, acc2 */
    ct_dump(&ct_out[385]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] trung thanh ghi md = ms2 (ghi de len chinh nguon) ---- */
    ct_set(5, d10);  /* acc1 ngau nhien */
    ct_set(6, d11);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x97db1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msll.w.mm acc1, acc1, acc2 */
    ct_dump(&ct_out[513]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] trung thanh ghi md = ms1 = ms2 (ca 3 la acc2) ---- */
    ct_set(6, d12);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x97eb1b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msll.w.mm acc2, acc2, acc2 */
    ct_dump(&ct_out[641]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] tile 1x1 (chi phan tu [0][0]) ---- */
    ct_set(4, d13);  /* acc0 ngau nhien */
    ct_set(7, d14);  /* acc3 ngau nhien */
    ct_set(5, d15);  /* acc1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x97cb9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msll.w.mm acc1, acc0, acc3 */
    ct_dump(&ct_out[769]);
    ct_out[0] = 7;

    /* ---- CASE 08 [edge] tile rong mtilem = 0: lenh van phai hoan thanh ---- */
    ct_set(5, d16);  /* acc1 ngau nhien */
    ct_set(6, d17);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 0 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x97db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msll.w.mm acc0, acc1, acc2 */
    ct_dump(&ct_out[897]);
    ct_out[0] = 8;

    /* ---- CASE 09 [edge] cau hinh vuot gioi han M=7 N=9 -> illegal, khong ghi md (proposal 5.5.1) ---- */
    ct_set(7, d18);  /* acc3 ngau nhien */
    ct_set(4, d19);  /* acc0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2003802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 7 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3004802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 9 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x97fa1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msll.w.mm acc1, acc3, acc0 */
    ct_dump(&ct_out[1025]);
    ct_out[0] = 9;

    /* ---- CASE 10 [edge] encoding sai kich thuoc (s_size = d_size = 00) -> phai bi bo qua, trang thai khong doi ---- */
    ct_set(5, d20);  /* acc1 ngau nhien */
    ct_set(6, d21);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x97d3122b" :: "r"(a_), "r"(b_) : "memory"); }  /* msll.w.mm (s_size = d_size = 00)  [phai bi tu choi] */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    return 0;
}
