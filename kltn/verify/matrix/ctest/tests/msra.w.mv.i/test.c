/* =============================================================================
 * Test C lenh : msra.w.mv.i
 * Nhom lenh   : Element-wise integer (.w = 32-bit)
 * Cu phap     : msra.w.mv.i md, ms2, ms1[imm3]
 * Ngu nghia   : md[i][j] = ms2[i][j] >>> ms1[imm3][j][4:0]
 *               chi xet tile mtilem x mtilen; phan tu ngoai tile = agnostic
 * Danh sach case:
 *   01 [normal] tile 4x4, md=acc0 ms2=acc1 ms1=acc2, du lieu ngau nhien, vector hang 0
 *   02 [normal] tile 4x4, gia tri de doc, md=acc3 ms2=acc2 ms1=acc0, vector hang 2
 *   03 [normal] tile M=2 N=3, vector la hang 3 (nam ngoai M - van hop le)
 *   04 [edge  ] gia tri bien cua luong dich: 0, 31, 32, 33, 63, am, 0x80000000, vector hang 1
 *   05 [edge  ] vector la hang 3 cua ms1, cac gia tri bien
 *   06 [edge  ] trung thanh ghi md = ms2 (ghi de len chinh nguon)
 *   07 [edge  ] trung thanh ghi md = ms1: hang vector 1 bi ghi de giua chung (phai dung gia tri cu)
 *   08 [edge  ] tile 1x1 (chi phan tu [0][0])
 *   09 [edge  ] tile rong mtilem = 0: lenh van phai hoan thanh
 *   10 [edge  ] cau hinh vuot gioi han M=7 N=9 -> illegal, khong ghi md (proposal 5.5.1)
 *   11 [edge  ] encoding sai kich thuoc (s_size = d_size = 00) -> phai bi bo qua, trang thai khong doi
 *   12 [edge  ] imm3 = 4 vuot ROWNUM -> chi dung 2 bit thap -> hang 0
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

uint32_t ct_out[1537] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x65356359u, 0x8AF2D945u, 0xEFC75ABDu, 0xD1ABE7C8u, 0x1636BD06u, 0xB7A211D2u, 0x717D73C0u, 0x369A9346u, 0xE6D8D2DCu, 0x2673F575u, 0x500BE60Bu, 0xF88C14CAu, 0x756DAB2Au, 0x32E4F58Cu, 0x1E059E86u, 0x86DCD8E7u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0xC8923168u, 0xC6F3C373u, 0x07550EECu, 0x61EF4BC3u, 0x458B45C0u, 0x3BE3AF0Au, 0xC28BEF5Cu, 0x9E75FFA8u, 0xD9AAD2DCu, 0x8C5892B6u, 0xB190F8BCu, 0x9ED166F7u, 0xBA2C269Eu, 0x1A083787u, 0xE208DB97u, 0x1DF05DD6u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xAF803AE7u, 0x47FD5916u, 0x44AAA0E0u, 0x95ECA882u, 0xA9D338F0u, 0x21258434u, 0xEB0B92ACu, 0x782F25BAu, 0x8CEF2D40u, 0xF1047C94u, 0x23521526u, 0x8DD45DC7u, 0xBB730B64u, 0x7A71EB9Au, 0xF43D7409u, 0x8F656615u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x80000000u, 0x12345678u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0xF0F0F0F0u, 0x00000001u, 0x0000FFFFu, 0xFFFF0000u, 0x80000001u, 0xDEADBEEFu, 0x00000100u, 0x40000000u, 0xC0000000u, 0x0F0F0F0Fu, 0x00000003u, 0x87654321u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000000u, 0x00000001u, 0x00000002u, 0x00000003u, 0x00000004u, 0x00000005u, 0x00000008u, 0x00000010u, 0x0000001Fu, 0x00000001u, 0x00000007u, 0x0000000Cu, 0x00000003u, 0x0000001Eu, 0x00000000u, 0x0000000Fu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x489E9021u, 0x54D20F64u, 0xD90D858Eu, 0xA9C74E80u, 0x3F0EEEDBu, 0xEB630067u, 0xEA9D806Du, 0xD71D9792u, 0xF7810126u, 0xC075EA16u, 0xA40CF0D1u, 0x9AD204B1u, 0xE4F2B1EAu, 0xD5466877u, 0x2EB52F15u, 0x9969C52Cu};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x3CC4AF65u, 0xDC3F6446u, 0x92C1B9C7u, 0x5800384Eu, 0x63F6926Fu, 0x142B9E90u, 0x8E505CA3u, 0xE0028058u, 0x7C4113C1u, 0xAB7C3A70u, 0x0E37EED8u, 0x0350AF62u, 0x253273D4u, 0x466326D8u, 0x95DDFF1Du, 0x38853D87u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x4A88D941u, 0x0D423A06u, 0xEBEDDFF9u, 0x7F707109u, 0x0888434Cu, 0xFA57AC1Cu, 0xE7B55F4Fu, 0x68FF1670u, 0xAD8C4339u, 0x4337EAC6u, 0x13A76EF2u, 0x07C5D1C4u, 0xB06CAB3Cu, 0x3A470C5Eu, 0xE91B487Cu, 0x6F94434Eu};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x80000000u, 0x80000000u, 0x80000000u, 0x80000000u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000001u, 0x12345678u, 0x00000001u, 0xFFFFFFFFu, 0x80000000u, 0xA5A5A5A5u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x00000001u, 0xCAFEBABEu};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x00000000u, 0x0000001Fu, 0x00000020u, 0x00000021u, 0x0000003Fu, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFE1u, 0x00000001u, 0x00000010u, 0x0000001Fu, 0x00000000u, 0x00000020u, 0x0000003Fu, 0xFFFFFFE0u, 0x00000005u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x80000000u, 0x80000000u, 0x80000000u, 0x80000000u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000001u, 0x12345678u, 0x00000001u, 0xFFFFFFFFu, 0x80000000u, 0xA5A5A5A5u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x00000001u, 0xCAFEBABEu};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x00000000u, 0x0000001Fu, 0x00000020u, 0x00000021u, 0x0000003Fu, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFE1u, 0x00000001u, 0x00000010u, 0x0000001Fu, 0x00000000u, 0x00000020u, 0x0000003Fu, 0xFFFFFFE0u, 0x00000005u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x06A989DFu, 0xBCD8C528u, 0x2221F065u, 0xDAC53F15u, 0x15004CB6u, 0x9138F2CCu, 0x2153EBA4u, 0x6A839EB9u, 0x8643EDD1u, 0x116CF743u, 0xC50BB1B0u, 0xD23B43FAu, 0x9EF5F072u, 0xD8DA618Du, 0x6ADA8009u, 0xAFF1B834u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x5FA45C85u, 0xDF6E67ABu, 0x946C2D24u, 0x590FD301u, 0xE101B5B4u, 0x17C699B4u, 0xDC2D4488u, 0x91C7CB4Eu, 0x57D27523u, 0x69B64E9Bu, 0x929F95E3u, 0x5C6C817Eu, 0xAB11557Cu, 0xADFAC38Eu, 0x6474F520u, 0xA27B5FA1u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0xB0B53837u, 0x82C0D5CBu, 0x01EAE276u, 0x40E51129u, 0x8F682707u, 0xCBD90B7Au, 0x8D2D52D7u, 0x9338A441u, 0x2F76FC8Fu, 0xE32E0639u, 0x7D3621B8u, 0xC0E99C33u, 0x4BD3270Fu, 0x010FD585u, 0x65AA89D0u, 0x91932D41u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xF65E56C1u, 0xC29702FFu, 0x4EE37336u, 0xA28B8A7Du, 0x896738E8u, 0x88A25E03u, 0xDBBC2563u, 0xF19E92AEu, 0xF8DD042Eu, 0x95E32C72u, 0x843C7BA5u, 0x04956791u, 0xC214E1C8u, 0x4566AE67u, 0x2CFE1705u, 0x496FC35Au};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x297CCD7Bu, 0xA7496224u, 0xB03C3E03u, 0x1787AA64u, 0x835163B9u, 0xF0481E3Eu, 0xBFB261B6u, 0xBAC1E95Cu, 0x1616C159u, 0x9EA26C19u, 0x0ABB8F00u, 0xA7946FCFu, 0xBC251649u, 0xCF7D39DDu, 0x77FE0909u, 0xED4375C5u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x5FAD55C4u, 0xC7F14364u, 0x0F4A229Du, 0x5454517Bu, 0x10A21388u, 0xFA1C7AB2u, 0x7771EDA7u, 0x9ED56159u, 0xDC65CEB2u, 0x2DD8BD62u, 0x9D6A2167u, 0xE7748208u, 0xF13F8251u, 0x96D5CD97u, 0x92952AD1u, 0x4BDB101Du};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x97DDFBE4u, 0x95201F14u, 0x7D329871u, 0x1F4FA845u, 0xCEDAECD9u, 0x0FBFAF39u, 0x9814E5D8u, 0x2500BE36u, 0x4B10CD06u, 0xA5A6387Du, 0x6B7E12FFu, 0xE5FEE445u, 0x8A0C535Au, 0xDF0758C1u, 0x62723050u, 0xA0512E2Eu};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x3FC8E2BCu, 0xC7C345E6u, 0x246A7C0Fu, 0xD218EB51u, 0x8B48BA3Au, 0xD86F8E48u, 0x83458A46u, 0xB4E20BAEu, 0x5D2A2F67u, 0x4FF1CAEEu, 0x9F1909E8u, 0x832A436Eu, 0x0DD6D9B9u, 0x34317080u, 0x1349F52Du, 0x8912AD25u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x1A49990Du, 0xBAD86175u, 0x578018D4u, 0xEEDE22F8u, 0x753151BEu, 0xEF873C03u, 0xD1512914u, 0xE885A7EDu, 0xD115E9C3u, 0x3EA4CF80u, 0x4A47E2B0u, 0x99F57302u, 0x0FCFBA9Bu, 0x3A6C757Cu, 0x4239B94Fu, 0x2F751B6Au};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x56769C53u, 0xF0E4C008u, 0x536E683Fu, 0x78EF7091u, 0x9DD39F8Du, 0xEA0C7C73u, 0xAA1A47EBu, 0x806D1424u, 0xFB7E4B1Eu, 0xC2671FEEu, 0x5976462Eu, 0x3A56C06Bu, 0xD25E8076u, 0xFB0ACBCDu, 0xAC0ABD6Du, 0x08D13A53u};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0x46FD7230u, 0x1510869Cu, 0xE8605F14u, 0x8F004560u, 0xF13623AEu, 0x45257FB9u, 0xA591F039u, 0x240EF664u, 0xE03BF0C4u, 0x2839C495u, 0x241CFC39u, 0xD2E08427u, 0x36477E6Du, 0x5F3FFAC8u, 0x0FA1C706u, 0xEDD55EF8u};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x5C5BD278u, 0x3A4CAFD4u, 0x82A64492u, 0x28A839D7u, 0x1ECD5F0Bu, 0x93B158C0u, 0x488BC160u, 0x0EC68B02u, 0xA6988AACu, 0x50DBFCF1u, 0xB2652B4Cu, 0xC43D3EFCu, 0x91319DC2u, 0x0E6A89D2u, 0x675D677Cu, 0x16CC4542u};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0xA0AF4856u, 0x8E82B2E1u, 0x58D40523u, 0x8AEBB4A6u, 0xE826CB63u, 0x207994D3u, 0x63B8BD1Au, 0x045BF86Cu, 0xAD86912Cu, 0xF5BEA25Eu, 0x8BF74E30u, 0x725BA943u, 0x63E97501u, 0xC1E595B9u, 0x2A96D074u, 0x9C49F52Fu};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0xC7140D30u, 0x501BC7B2u, 0x48C600AAu, 0xA2950FD1u, 0xB9FAF6DDu, 0xB855168Fu, 0xC5711700u, 0x233DCD8Bu, 0x474C5040u, 0x443AE1A8u, 0xCBE7093Au, 0x5912F535u, 0xB1FB1179u, 0xBA83E8CAu, 0x41813DB0u, 0x0E583C04u};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0x9B4D4959u, 0x6CD9B2A9u, 0x6A669299u, 0x9D0E2A87u, 0x613D685Cu, 0xDF9E2C25u, 0xE32BD4A2u, 0x973F8135u, 0xB97A7043u, 0xE61A7454u, 0xA017A384u, 0xFC759230u, 0xCB0D7422u, 0x32C6D147u, 0xA0FD5D03u, 0x4EBADCC9u};

int main(void)
{
    /* ---- CASE 01 [normal] tile 4x4, md=acc0 ms2=acc1 ms1=acc2, du lieu ngau nhien, vector hang 0 ---- */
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
      __asm__ volatile(".word 0xa45b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msra.w.mv.i acc0, acc1, acc2[0] */
    ct_dump(&ct_out[1]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] tile 4x4, gia tri de doc, md=acc3 ms2=acc2 ms1=acc0, vector hang 2 ---- */
    ct_set(6, d3);  /* ms2 */
    ct_set(4, d4);  /* ms1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0xa56a1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* msra.w.mv.i acc3, acc2, acc0[2] */
    ct_dump(&ct_out[129]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] tile M=2 N=3, vector la hang 3 (nam ngoai M - van hop le) ---- */
    ct_set(5, d5);  /* acc1 ngau nhien */
    ct_set(6, d6);  /* acc2 ngau nhien */
    ct_set(7, d7);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0xa5db1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* msra.w.mv.i acc3, acc1, acc2[3] */
    ct_dump(&ct_out[257]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] gia tri bien cua luong dich: 0, 31, 32, 33, 63, am, 0x80000000, vector hang 1 ---- */
    ct_set(5, d8);  /* ms2 */
    ct_set(6, d9);  /* ms1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0xa4db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msra.w.mv.i acc0, acc1, acc2[1] */
    ct_dump(&ct_out[385]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] vector la hang 3 cua ms1, cac gia tri bien ---- */
    ct_set(5, d10);  /* ms2 */
    ct_set(6, d11);  /* ms1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0xa5db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msra.w.mv.i acc0, acc1, acc2[3] */
    ct_dump(&ct_out[513]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] trung thanh ghi md = ms2 (ghi de len chinh nguon) ---- */
    ct_set(5, d12);  /* acc1 ngau nhien */
    ct_set(6, d13);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0xa45b1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msra.w.mv.i acc1, acc1, acc2[0] */
    ct_dump(&ct_out[641]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] trung thanh ghi md = ms1: hang vector 1 bi ghi de giua chung (phai dung gia tri cu) ---- */
    ct_set(5, d14);  /* acc1 ngau nhien */
    ct_set(6, d15);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0xa4db1b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msra.w.mv.i acc2, acc1, acc2[1] */
    ct_dump(&ct_out[769]);
    ct_out[0] = 7;

    /* ---- CASE 08 [edge] tile 1x1 (chi phan tu [0][0]) ---- */
    ct_set(4, d16);  /* acc0 ngau nhien */
    ct_set(7, d17);  /* acc3 ngau nhien */
    ct_set(5, d18);  /* acc1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0xa54b9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msra.w.mv.i acc1, acc0, acc3[2] */
    ct_dump(&ct_out[897]);
    ct_out[0] = 8;

    /* ---- CASE 09 [edge] tile rong mtilem = 0: lenh van phai hoan thanh ---- */
    ct_set(5, d19);  /* acc1 ngau nhien */
    ct_set(6, d20);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 0 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0xa45b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msra.w.mv.i acc0, acc1, acc2[0] */
    ct_dump(&ct_out[1025]);
    ct_out[0] = 9;

    /* ---- CASE 10 [edge] cau hinh vuot gioi han M=7 N=9 -> illegal, khong ghi md (proposal 5.5.1) ---- */
    ct_set(7, d21);  /* acc3 ngau nhien */
    ct_set(4, d22);  /* acc0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2003802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 7 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3004802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 9 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0xa47a1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msra.w.mv.i acc1, acc3, acc0[0] */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    /* ---- CASE 11 [edge] encoding sai kich thuoc (s_size = d_size = 00) -> phai bi bo qua, trang thai khong doi ---- */
    ct_set(5, d23);  /* acc1 ngau nhien */
    ct_set(6, d24);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0xa453122b" :: "r"(a_), "r"(b_) : "memory"); }  /* msra.w.mv.i (s_size = d_size = 00)  [phai bi tu choi] */
    ct_dump(&ct_out[1281]);
    ct_out[0] = 11;

    /* ---- CASE 12 [edge] imm3 = 4 vuot ROWNUM -> chi dung 2 bit thap -> hang 0 ---- */
    ct_set(5, d25);  /* acc1 ngau nhien */
    ct_set(6, d26);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0xa65b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msra.w.mv.i acc0, acc1, acc2[4] */
    ct_dump(&ct_out[1409]);
    ct_out[0] = 12;

    return 0;
}
