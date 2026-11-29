/* =============================================================================
 * Test C lenh : madd.w.mm
 * Nhom lenh   : Element-wise integer (.w = 32-bit)
 * Cu phap     : madd.w.mm md, ms2, ms1
 * Ngu nghia   : md[i][j] = ms2[i][j] + ms1[i][j] (32-bit, wrap)
 *               chi xet tile mtilem x mtilen; phan tu ngoai tile = agnostic
 * Danh sach case:
 *   01 [normal] tile 4x4, md=acc0 ms2=acc1 ms1=acc2, du lieu ngau nhien
 *   02 [normal] tile 4x4, gia tri de doc, md=acc3 ms2=acc2 ms1=acc0
 *   03 [normal] tile chua day M=3 N=2: chi 3x2 phan tu duoc tinh, phan con lai agnostic
 *   04 [edge  ] gia tri bien: INT32_MAX/MIN, -1, 0, tran so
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x581E28C7u, 0xABC11A0Cu, 0x6C9FFA7Bu, 0x133FACEDu, 0x761AA6A4u, 0xC2C02E20u, 0xBABA8A71u, 0xCDC2AECFu, 0x7628A1FEu, 0x57B740C8u, 0x41680FF8u, 0xA2B37E39u, 0xA4173C0Bu, 0x9921920Fu, 0xCDF0329Cu, 0xEB6709B7u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x213310CCu, 0x5BC3DFA7u, 0xEBE0EE7Fu, 0x6C275C85u, 0xA1EF5AC1u, 0xBD4C0EA7u, 0xA234B5BBu, 0x927C2D4Au, 0x7B01E8C8u, 0x4039FBB1u, 0xFC99D2F8u, 0x820B6E74u, 0xE8005E19u, 0x334A675Au, 0x65B9F7A7u, 0x2D6066BDu};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x0718D212u, 0xA4663330u, 0x4F7E7B0Au, 0x08649AE0u, 0x8B4E66D9u, 0xE9030C4Eu, 0x000D5106u, 0xBBC590DFu, 0x6B9E2AB3u, 0x3810500Au, 0xD9ADF758u, 0x40903FF4u, 0x7AE05683u, 0xE3C92E82u, 0x2C9216A6u, 0x4E991ECEu};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x0000000Au, 0x00000014u, 0x0000001Eu, 0x00000028u, 0xFFFFFFFBu, 0xFFFFFFF1u, 0x00000019u, 0x00000023u, 0x000003E8u, 0xFFFFF830u, 0x00000BB8u, 0xFFFFF060u, 0x00000007u, 0x00000000u, 0xFFFFFFFFu, 0x0001E240u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000001u, 0x00000002u, 0x00000003u, 0x00000004u, 0x00000005u, 0xFFFFFFFAu, 0x00000007u, 0xFFFFFFF8u, 0x00000064u, 0x000000C8u, 0xFFFFFED4u, 0x00000190u, 0xFFFFFFF9u, 0x00000009u, 0x00000001u, 0xFFF6040Fu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0xCEA8062Fu, 0xD2EBBEDBu, 0xEC782528u, 0x226F5F67u, 0x4AB4E347u, 0xA226035Cu, 0x7C8D5C6Fu, 0x6CF67E2Au, 0x3FDE636Au, 0x9CADAC12u, 0xC8882063u, 0x7C7B0AD7u, 0x16C5CE5Cu, 0xF91AA26Eu, 0xE673360Bu, 0xB14AFA3Du};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x073BF901u, 0x3EA0FC17u, 0xD1095F5Cu, 0x551FE442u, 0xBE6771FFu, 0xE4D68FBDu, 0xC37062B8u, 0xC1A529F4u, 0xCA4944F6u, 0x0552682Du, 0x9DCFF026u, 0xF24327B6u, 0x1189EA60u, 0x9BBE9A40u, 0x63619FFAu, 0x6167D621u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0xDED68DEDu, 0xB4419A14u, 0xE6E4BAADu, 0xEBEED2B8u, 0x924EE457u, 0xBDB94EBFu, 0x4EE488BFu, 0x52373458u, 0x7DC18B25u, 0x7779C460u, 0x0EEF53A0u, 0x81A33464u, 0xC66F91E8u, 0x970DCCD3u, 0x08660BF7u, 0x9015FC36u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x0BF8CF5Du, 0x45998DC7u, 0x02C00734u, 0x6A1A4023u, 0xDA5E5894u, 0xBFB47BB6u, 0x13A63427u, 0x22BA8751u, 0x180FB676u, 0xDE610B89u, 0x996DF476u, 0x293DFE83u, 0xFAE09D9Eu, 0x71308F40u, 0x3947E64Bu, 0x231E0AE0u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x79954C8Eu, 0xB7227DA5u, 0xB3C69D96u, 0xE1B8BECEu, 0xEB2679ADu, 0xBF40A086u, 0x9C9FFFA2u, 0x106507E9u, 0x0F8F069Cu, 0x83FC747Au, 0x39B7A9BEu, 0xF0862214u, 0xB19DA9E1u, 0x195DCF53u, 0x771AB2DDu, 0x79B57798u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xEAC1A0D6u, 0x6D18AE9Cu, 0xB26B47A8u, 0xD52F6E1Bu, 0xEEAD6518u, 0x50A934A6u, 0x3D050958u, 0xA5F99D85u, 0x3450475Fu, 0xB13A3F1Au, 0x910D10A1u, 0x5A57DC66u, 0x38E36345u, 0xE16CDA4Eu, 0xE616A6D8u, 0x89039431u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0xBE556712u, 0xE59D2E96u, 0x24881ADDu, 0xDA966180u, 0x70BA10C9u, 0xDDD837FBu, 0x83F2A465u, 0x01828AB3u, 0x400E2012u, 0xB641A6FDu, 0xD8F89E4Fu, 0x35399A52u, 0x840F1513u, 0x5C7032CBu, 0x0D4ABD4Eu, 0x59A35A4Bu};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x7BA1590Eu, 0x34C5F71Au, 0xBBDB7698u, 0xBD8990B8u, 0xA5072F4Au, 0x28AF5BCCu, 0x2628A4B9u, 0x2190C57Eu, 0x2E8FCA16u, 0x38383F5Fu, 0xB9FE02CCu, 0xDEC05520u, 0x0EA19C24u, 0xE99DC8F6u, 0x41EEBB34u, 0xB4D9EE58u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x44D9201Cu, 0x9CFC02D9u, 0x761892C7u, 0x24AB3BBEu, 0x819AEAFEu, 0xF90A846Cu, 0xE3D14AD1u, 0x33BE0915u, 0x9DF7B4FEu, 0x6BF44837u, 0xB1D13C80u, 0x73ACA8C0u, 0xE7DEB4EFu, 0x06D35B45u, 0xD7871965u, 0x4D43E839u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x991DB8D9u, 0x01E19295u, 0x17E71C20u, 0x4ADD3814u, 0x2E0E0322u, 0xB7694F45u, 0xDCD711DAu, 0x7BCB4303u, 0x30C97861u, 0xA99E26C7u, 0xFAE2C9DFu, 0xB407F18Fu, 0xC4830AE9u, 0xD9EACC23u, 0xD5FC9925u, 0x20C203EEu};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x6BDBD5B9u, 0x7B1A45E2u, 0x569640C8u, 0x25837D98u, 0x808EE402u, 0xD3C50EBBu, 0x9E5B7DF6u, 0xE42E8A3Fu, 0x08F8B51Cu, 0x94157F9Du, 0xB2F40C54u, 0xE786FD9Au, 0xBB579D56u, 0xD082C151u, 0x5276EC15u, 0x52271C3Eu};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x19E897C0u, 0xE9BE6A5Au, 0x0B42FAC1u, 0xD6D713B3u, 0xA5427B36u, 0x7ACFF739u, 0x3B2D3604u, 0x732952EBu, 0x02041DB5u, 0xF749BFF0u, 0x5E80BC1Au, 0xB5D6EE89u, 0x6D528383u, 0xE895E431u, 0x92461209u, 0x5C9EFFAEu};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0xA59E1E1Eu, 0x3D85B7B0u, 0xA78E0B62u, 0x6F13EEABu, 0xD88A004Eu, 0x45552000u, 0xA85FF8F5u, 0x5F3C95BDu, 0x712E8E81u, 0x5D0D834Du, 0x5FFE9406u, 0x78A0ADD2u, 0x8F596D49u, 0xFB97F914u, 0x4A3139F2u, 0x2704C095u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x26CDCA30u, 0x9EF1C4B4u, 0x3C31E923u, 0xA2E1CD8Au, 0x1C83F072u, 0x7EA1D96Fu, 0x59CB1F33u, 0x38C84E08u, 0x40B384DCu, 0xEE7DBC67u, 0x88167120u, 0xC2655086u, 0x2AEF4FFFu, 0xFB819EC6u, 0xC9739DEBu, 0xCFBC7DDDu};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x7754B5D7u, 0xDACC168Au, 0xCBFD15FFu, 0x33F85203u, 0x49D687E2u, 0x3602AAEBu, 0x3B4B224Bu, 0x1A9FE24Fu, 0xDF8B399Fu, 0x81E91C87u, 0x504DF9C3u, 0xE86A090Au, 0xDEFC7C47u, 0x5A902D9Du, 0x11C1CA70u, 0x3B24F253u};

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
      __asm__ volatile(".word 0x07db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* madd.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x07ea1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* madd.w.mm acc3, acc2, acc0 */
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
      __asm__ volatile(".word 0x07db1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* madd.w.mm acc3, acc1, acc2 */
    ct_dump(&ct_out[257]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] gia tri bien: INT32_MAX/MIN, -1, 0, tran so ---- */
    ct_set(5, d8);  /* ms2 */
    ct_set(6, d9);  /* ms1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x07db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* madd.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x07db1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* madd.w.mm acc1, acc1, acc2 */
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
      __asm__ volatile(".word 0x07eb1b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* madd.w.mm acc2, acc2, acc2 */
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
      __asm__ volatile(".word 0x07cb9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* madd.w.mm acc1, acc0, acc3 */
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
      __asm__ volatile(".word 0x07db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* madd.w.mm acc0, acc1, acc2 */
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
      __asm__ volatile(".word 0x07fa1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* madd.w.mm acc1, acc3, acc0 */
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
      __asm__ volatile(".word 0x07d3122b" :: "r"(a_), "r"(b_) : "memory"); }  /* madd.w.mm (s_size = d_size = 00)  [phai bi tu choi] */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    return 0;
}
