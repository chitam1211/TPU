/* =============================================================================
 * Test C lenh : msra.w.mm
 * Nhom lenh   : Element-wise integer (.w = 32-bit)
 * Cu phap     : msra.w.mm md, ms2, ms1
 * Ngu nghia   : md[i][j] = ms2[i][j] >>> ms1[i][j][4:0]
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0xE1AE8B72u, 0x1E73023Au, 0x21ED4BCFu, 0x2F3A750Eu, 0x06C3ED9Fu, 0xEFBAD71Bu, 0x048FAB1Bu, 0x8B98A535u, 0x77FA6C95u, 0x44AAE58Fu, 0x614AB0BEu, 0x3B07737Au, 0xDAF15CCCu, 0x9EC87B96u, 0x28A2A98Eu, 0x67F51EC7u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x0799A394u, 0xCD276C21u, 0x573A92D8u, 0xE8A17F2Eu, 0xE7BD8CB1u, 0x753AD18Au, 0x25A52E90u, 0x9AB4339Au, 0x43920F40u, 0xE63CBD29u, 0x3B78EC88u, 0x1963020Cu, 0x58D76446u, 0x6BB78806u, 0x8C37E472u, 0x024E0004u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x18F71085u, 0x0AE28E48u, 0x966428A5u, 0x22D7F884u, 0xA2A85D1Fu, 0xA8A28C22u, 0x2B31BC2Fu, 0xE9B32A91u, 0x64426E7Bu, 0xED1DF83Bu, 0x166F41E7u, 0x66FD27E8u, 0x9C2CDBDAu, 0xB47E8FBFu, 0x4DDEBE05u, 0xD72D8B78u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x80000000u, 0x12345678u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0xF0F0F0F0u, 0x00000001u, 0x0000FFFFu, 0xFFFF0000u, 0x80000001u, 0xDEADBEEFu, 0x00000100u, 0x40000000u, 0xC0000000u, 0x0F0F0F0Fu, 0x00000003u, 0x87654321u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000000u, 0x00000001u, 0x00000002u, 0x00000003u, 0x00000004u, 0x00000005u, 0x00000008u, 0x00000010u, 0x0000001Fu, 0x00000001u, 0x00000007u, 0x0000000Cu, 0x00000003u, 0x0000001Eu, 0x00000000u, 0x0000000Fu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x3352DCBAu, 0x7B4632E1u, 0xE01604F4u, 0x47762B72u, 0xE0EFEDA1u, 0x4692ED40u, 0x2F8D0098u, 0xA22886C4u, 0x46131A14u, 0x49F9CD43u, 0xA014C964u, 0x72A00700u, 0x34A11047u, 0x276C26CFu, 0x791C816Au, 0xFA39111Cu};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x0C6AD759u, 0x73B5EC06u, 0xA1AF789Cu, 0x2C2FE9B9u, 0x5A15CC7Au, 0x549F62C7u, 0x0944A7DAu, 0xE94193F1u, 0x831C12F9u, 0xC82A6ED7u, 0x13EC1354u, 0x020776D1u, 0xB889C6BFu, 0xAE9E7B30u, 0x82617914u, 0x22B28582u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0xD5BDA775u, 0xAB4F8AC0u, 0xF0247CE2u, 0xE2529165u, 0x970657D2u, 0x2F13F378u, 0x152893C2u, 0x94EF48C4u, 0x53403351u, 0x9F885967u, 0xBA735881u, 0x150D4169u, 0x19BCC597u, 0x6C18F0E1u, 0x462AC88Eu, 0x295806A5u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x80000000u, 0x80000000u, 0x80000000u, 0x80000000u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000001u, 0x12345678u, 0x00000001u, 0xFFFFFFFFu, 0x80000000u, 0xA5A5A5A5u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x00000001u, 0xCAFEBABEu};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x00000000u, 0x0000001Fu, 0x00000020u, 0x00000021u, 0x0000003Fu, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFE1u, 0x00000001u, 0x00000010u, 0x0000001Fu, 0x00000000u, 0x00000020u, 0x0000003Fu, 0xFFFFFFE0u, 0x00000005u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0xC6068703u, 0x9BD1E8C7u, 0x40BED74Eu, 0x17596F9Du, 0xAE8B06A7u, 0x7386419Bu, 0x4013C8C9u, 0xDA23AF01u, 0x62C25A48u, 0xBF9FF62Cu, 0xBCF925E8u, 0x4956C2D9u, 0x1B526490u, 0xD0D25729u, 0x48A5FE0Au, 0xB344861Du};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x39B4E938u, 0x3425820Fu, 0x36BD98A5u, 0xB00C449Au, 0x53019069u, 0x196C1E08u, 0x7E125649u, 0x955975E6u, 0x0A461AB3u, 0x3F67419Au, 0xB96E2225u, 0x8ED52C29u, 0xD39685B1u, 0x6E4DB731u, 0x11C68DBBu, 0x037A3E23u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xFF0EBD82u, 0x0BA9BDBBu, 0xECC87B55u, 0x4AE388EFu, 0x5043FD7Du, 0x42E106C0u, 0x961D5F68u, 0xEDB8A140u, 0x21037A75u, 0x62072909u, 0x555557C7u, 0x50AC475Cu, 0x976D625Du, 0xA3EC9C56u, 0x9B30C879u, 0x244C4D1Du};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0xA285979Cu, 0x7658F46Du, 0xFC320CB3u, 0xD90A5FDDu, 0xB7522E2Eu, 0x979FFCCEu, 0xE5A0848Fu, 0xA5574FBAu, 0xF2A081E0u, 0xE9572E7Bu, 0xA329F2B4u, 0xCDC60D27u, 0x590B1174u, 0x0A711804u, 0x79C9A1ABu, 0x075FA6C2u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0xBC8E3545u, 0x1F26A33Du, 0x11778A99u, 0xB5814F69u, 0x29B1AE29u, 0x88A631DBu, 0x3FEBBEC6u, 0x7699CD57u, 0x71BDAD1Du, 0x66D004F9u, 0xDC72E1CFu, 0x8D4EB61Au, 0x00E03825u, 0x797830D5u, 0x8191E388u, 0x92F09F99u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x443FB325u, 0x86752017u, 0x345A6D78u, 0xD8833FEFu, 0xFD182DC0u, 0x12799A68u, 0x7FB3A5F6u, 0x5710E21Au, 0xD8CC5598u, 0x86FDEAAAu, 0x1842A83Fu, 0x8E5EC036u, 0xD9EB968Bu, 0x45A43C1Fu, 0x6579BA7Du, 0x37AC0CA2u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x84EF2D3Fu, 0x10FC5180u, 0xCC2C293Au, 0x68199350u, 0xC9BE73A0u, 0x19A522A8u, 0xB5414CB4u, 0x82F71395u, 0x368A5939u, 0xE28F9B13u, 0xA87080AEu, 0x41BBF4F5u, 0xD7C0560Bu, 0xE6BBA12Du, 0xE189CF9Bu, 0xAB3BC708u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x5D59E173u, 0x67F03B78u, 0xD657FAEFu, 0x82BA6056u, 0xEF3DEA61u, 0x46713EC6u, 0x6A05B271u, 0x6E4D7AB8u, 0x5EE6C9BBu, 0xE9C18D4Au, 0xD50BC7F9u, 0x6F777959u, 0xAF56A671u, 0xFA3CEADFu, 0xACF23F8Cu, 0xA80E1D34u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0xFC245F69u, 0xF9EBE035u, 0x38D55567u, 0xD9D77213u, 0x2A2BF962u, 0x4979495Au, 0x107E6AC3u, 0x24F54637u, 0x0A027171u, 0x9A750FB1u, 0xCE7A0CB3u, 0x839D458Bu, 0xEC77D397u, 0x41EA25DDu, 0xB7646E41u, 0xACC276E0u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0xC8E71A4Fu, 0x3A178E50u, 0x702FA9DFu, 0xD0345B87u, 0xF509DE8Du, 0xAE5ED0CBu, 0xADAE4E32u, 0x1A0A8296u, 0xD89E3C69u, 0xBD6E253Fu, 0x613DBE4Cu, 0x613C5B4Du, 0x72305971u, 0x36556BF5u, 0x8325A10Cu, 0x314F2316u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x59D6FA55u, 0x27D75A13u, 0xAD3ED221u, 0x140673D6u, 0x97F1CA3Du, 0x15749116u, 0xF34F1B01u, 0x3AF99D91u, 0x956CB636u, 0xCEFB8D07u, 0x66D5C213u, 0x5BE0ADA8u, 0xE3E52CD3u, 0x5A4EF443u, 0x5B4ECFC2u, 0x71AF4E22u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x5306BA11u, 0xD2B9DE14u, 0x2F8DE628u, 0xCBD7DB76u, 0x9EA0ADA1u, 0x1A986A23u, 0x2BCD3EE7u, 0xD43C60AAu, 0x2F2C66CBu, 0x7B1E94DCu, 0xA965E9F1u, 0x68E2B44Au, 0x111DCBB4u, 0x84F0A7E2u, 0xE8ADC522u, 0xBD96291Eu};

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
      __asm__ volatile(".word 0xa7db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msra.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0xa7ea1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* msra.w.mm acc3, acc2, acc0 */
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
      __asm__ volatile(".word 0xa7db1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* msra.w.mm acc3, acc1, acc2 */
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
      __asm__ volatile(".word 0xa7db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msra.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0xa7db1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msra.w.mm acc1, acc1, acc2 */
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
      __asm__ volatile(".word 0xa7eb1b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msra.w.mm acc2, acc2, acc2 */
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
      __asm__ volatile(".word 0xa7cb9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msra.w.mm acc1, acc0, acc3 */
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
      __asm__ volatile(".word 0xa7db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msra.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0xa7fa1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msra.w.mm acc1, acc3, acc0 */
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
      __asm__ volatile(".word 0xa7d3122b" :: "r"(a_), "r"(b_) : "memory"); }  /* msra.w.mm (s_size = d_size = 00)  [phai bi tu choi] */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    return 0;
}
