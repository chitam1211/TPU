/* =============================================================================
 * Test C lenh : msrl.w.mv.i
 * Nhom lenh   : Element-wise integer (.w = 32-bit)
 * Cu phap     : msrl.w.mv.i md, ms2, ms1[imm3]
 * Ngu nghia   : md[i][j] = ms2[i][j] >> ms1[imm3][j][4:0]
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x79B284DBu, 0x8CD1C3A8u, 0x2B75B642u, 0x93F66D2Au, 0x989C7A20u, 0xA8042428u, 0x45B3D684u, 0xEA4452E4u, 0xF305BE74u, 0xD26AB628u, 0x34A53243u, 0x3374AFB9u, 0x417AC938u, 0x01EC4DB5u, 0x7787E95Du, 0x81962ECFu};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x9F2F4C6Bu, 0xA09A0508u, 0x01765793u, 0x2F7AFE3Au, 0x65CB5006u, 0x44810813u, 0x6E1C6064u, 0xBA75660Bu, 0x4BADFE1Bu, 0xB1240069u, 0x914F6EF1u, 0xBAF8A9C6u, 0x4DE9A723u, 0x814D5ECEu, 0xB1DAC4EDu, 0x0763509Cu};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xBEA68160u, 0x35F31B3Cu, 0xDEB8A5A0u, 0x9A0048EEu, 0x875FF9D7u, 0x8599490Bu, 0x65E71E56u, 0x3EF7A125u, 0x4C8ECB3Bu, 0x1629BF8Eu, 0x748F5877u, 0x9B30F21Du, 0x1AD0FD8Au, 0x09AE8201u, 0x5EE4F0F2u, 0xD5EE419Bu};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x80000000u, 0x12345678u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0xF0F0F0F0u, 0x00000001u, 0x0000FFFFu, 0xFFFF0000u, 0x80000001u, 0xDEADBEEFu, 0x00000100u, 0x40000000u, 0xC0000000u, 0x0F0F0F0Fu, 0x00000003u, 0x87654321u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000000u, 0x00000001u, 0x00000002u, 0x00000003u, 0x00000004u, 0x00000005u, 0x00000008u, 0x00000010u, 0x0000001Fu, 0x00000001u, 0x00000007u, 0x0000000Cu, 0x00000003u, 0x0000001Eu, 0x00000000u, 0x0000000Fu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x7923742Au, 0xD7854223u, 0x3E653DF3u, 0xFE55B3A5u, 0xD73AF3B7u, 0x2E0E6E8Bu, 0xB844F691u, 0x7317D7B5u, 0x17100A44u, 0x3C9F3E67u, 0xDB60D7E6u, 0xB9D86462u, 0x57D48DC6u, 0x2EA809D5u, 0xDC152DC7u, 0x9D077177u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x74FA3974u, 0xDB1CB064u, 0x07EB33C5u, 0xE68EDE0Au, 0x6FDAA9B8u, 0x3E159093u, 0xBB0530BEu, 0x6759E19Du, 0x50FE74F7u, 0xD93069A3u, 0x0B81CCDCu, 0x19E8A7F9u, 0x9ABF1BF8u, 0x67AE2004u, 0xBAED2F54u, 0xA7EA220Fu};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x42D4930Au, 0xDF424511u, 0x6BC33807u, 0x1D8FCBEDu, 0x847D42E0u, 0x489687FDu, 0x9807D106u, 0xD1304C6Eu, 0x19C86F1Bu, 0x490C119Bu, 0xA2728831u, 0x8B950B32u, 0xF69ADA63u, 0x2AB665B8u, 0x4380D080u, 0x71240DA5u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x80000000u, 0x80000000u, 0x80000000u, 0x80000000u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000001u, 0x12345678u, 0x00000001u, 0xFFFFFFFFu, 0x80000000u, 0xA5A5A5A5u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x00000001u, 0xCAFEBABEu};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x00000000u, 0x0000001Fu, 0x00000020u, 0x00000021u, 0x0000003Fu, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFE1u, 0x00000001u, 0x00000010u, 0x0000001Fu, 0x00000000u, 0x00000020u, 0x0000003Fu, 0xFFFFFFE0u, 0x00000005u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x80000000u, 0x80000000u, 0x80000000u, 0x80000000u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000001u, 0x12345678u, 0x00000001u, 0xFFFFFFFFu, 0x80000000u, 0xA5A5A5A5u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x00000001u, 0xCAFEBABEu};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x00000000u, 0x0000001Fu, 0x00000020u, 0x00000021u, 0x0000003Fu, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFE1u, 0x00000001u, 0x00000010u, 0x0000001Fu, 0x00000000u, 0x00000020u, 0x0000003Fu, 0xFFFFFFE0u, 0x00000005u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x45AC23A5u, 0x93BE1C08u, 0x25AA7BC9u, 0x28E44F5Eu, 0x5290669Au, 0x24510C1Eu, 0xC3865279u, 0xC02B7122u, 0x81AAF888u, 0xB56380A3u, 0x76695408u, 0x3C313BD7u, 0x669739F7u, 0x6EBCB913u, 0xF65C2C2Fu, 0x969FBD10u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x88121A7Eu, 0xC11E84A1u, 0xA715AEC9u, 0xCDBCAD2Bu, 0x5DA144B6u, 0xF14DC88Du, 0x6F257AFBu, 0x54C956C2u, 0x535ECE4Fu, 0x30E80F63u, 0xA2B00F18u, 0x219632CCu, 0x905FD430u, 0x9BC64045u, 0x65F0E17Au, 0x4645E285u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0xA8E04239u, 0x355B95ABu, 0x5DAEBAD4u, 0xD24BCF99u, 0xC8292E2Eu, 0x1B5E29DAu, 0xB5BBA497u, 0xF763D0DAu, 0xAC41EFF0u, 0x695774E3u, 0xE92B5E35u, 0x5323B655u, 0xE35D3465u, 0x233CAD75u, 0xC84A355Bu, 0x2FB08035u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x157F8130u, 0x97A5BB37u, 0xC6C39EACu, 0xF819FD99u, 0x9452985Cu, 0xA55B4AE5u, 0x9FFA00B6u, 0x6E7DEA69u, 0x214A93E9u, 0x910A2678u, 0x0B4A29B4u, 0xA1B20E04u, 0x0A0E09D9u, 0x49C6DA1Eu, 0xF3330F8Eu, 0x63A17E08u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x9FB48D41u, 0x3B9B224Eu, 0x15C33B6Au, 0x5A37CD30u, 0x1BBC19C5u, 0xC29BCD5Du, 0x183BEFC0u, 0xDA8B8B33u, 0x2C90F5C1u, 0xC05A65DFu, 0x99EB4312u, 0x5EFE69B7u, 0x88F63B2Du, 0x18EE57AEu, 0xC75DB74Fu, 0x7003A621u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x0F526A69u, 0x8A36901Bu, 0x8759190Eu, 0x3C6B2C4Fu, 0x0C629A47u, 0x6123802Au, 0x838E2B9Eu, 0x8299914Eu, 0x8E39BA19u, 0xED9937FEu, 0x4605AEDAu, 0xEC269E3Bu, 0x83C8C9C5u, 0x965C967Fu, 0xCFA47899u, 0x9B13049Du};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0xD11EDE1Fu, 0x695EDFF1u, 0x348D4783u, 0x1353D5B8u, 0x1DF7EBAFu, 0xD75596B9u, 0xDA2F0D93u, 0xFDBE6103u, 0x5B8FCBADu, 0x26C88A37u, 0xB2998649u, 0xEC463171u, 0x119E06B7u, 0x14BA7664u, 0x2F92FF00u, 0xC3AB0A88u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x6E5938DBu, 0x1565BFEDu, 0xAF6537C3u, 0xBD921865u, 0xD0A2BB64u, 0x6F77A441u, 0x621ADE8Fu, 0xC41613FDu, 0x215BB613u, 0x37ACF82Bu, 0xD296632Du, 0xFD684A64u, 0x6D58CD23u, 0x3B41DFC5u, 0x48E5DC4Eu, 0x4DB01EFEu};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x6253FD58u, 0xDAC1104Eu, 0xE6DB8C7Bu, 0x567A471Eu, 0x166F431Du, 0x8AE1D3FBu, 0xFBEEA651u, 0xD3D6ABD2u, 0x09926416u, 0x1FDC0E0Au, 0x7385D58Au, 0x8851C297u, 0xBFF836EBu, 0xDA8D5EC0u, 0x7DD0DF18u, 0xAFA67E41u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0xD91F31E8u, 0xF05E63E5u, 0xCF4DE41Eu, 0x52517612u, 0x74DB7D82u, 0xAB7D47A9u, 0x4A5A5662u, 0x2F60809Eu, 0x232AFF36u, 0x0231ECE8u, 0xD3E20B9Eu, 0xF6C508F6u, 0x794C6926u, 0x0BE34B90u, 0x3EA78507u, 0xD327C14Bu};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0x2BAD3DBAu, 0xFBBBF3C8u, 0xA49EE00Fu, 0x13CF0889u, 0x866B611Eu, 0xB323A911u, 0x856CE989u, 0xE61B88E8u, 0xDA8D242Fu, 0x2D38B0B7u, 0xDA362604u, 0x8F7B3B25u, 0xF434130Bu, 0xFF87401Fu, 0x0DD1BEDBu, 0x16722503u};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0xC6607580u, 0xDC6D6A1Au, 0xA6E95A2Bu, 0xF47AB8C1u, 0xC17CCF3Du, 0x0B20C6A2u, 0x0D940BEDu, 0x84AF3543u, 0x0F38E2DDu, 0xD84895ECu, 0xBBD67ED2u, 0xAE6FC9C7u, 0xAB437456u, 0xC98F1801u, 0x9642E952u, 0xD427D8BEu};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0x903FFD8Fu, 0x2E753BC1u, 0xCD957802u, 0x1B0CF608u, 0x1B3AC35Fu, 0x1E93C316u, 0x88AA74D0u, 0x5F5B68F6u, 0x124065BAu, 0x3981A35Au, 0xDC148E1Du, 0x9360DF1Cu, 0xF657D435u, 0x01234D0Cu, 0xEA441019u, 0x388CBEB6u};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0xAF6252D2u, 0x9365EDBFu, 0x7387F81Du, 0xD3EDAEEEu, 0x66F4F87Bu, 0x9C146187u, 0x801DF7D5u, 0xBB6EFC22u, 0x5FB5F986u, 0x4C26FE84u, 0xC09DA2FFu, 0xD9ED5979u, 0x9D87EE60u, 0x6D67524Eu, 0x9EE7E786u, 0x7604A548u};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0x25EB4C78u, 0x80863744u, 0xFE7FFA58u, 0x2F2C36C1u, 0x6B109BB2u, 0xF4BF6BA4u, 0x71CD4799u, 0x653C85E3u, 0x6D491BA6u, 0xCCAEFA2Fu, 0xB7B817F9u, 0x2D5F6141u, 0x8E8BF5EFu, 0x4D7E488Cu, 0xA4207163u, 0xAB8E38C2u};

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
      __asm__ volatile(".word 0x845b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msrl.w.mv.i acc0, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x856a1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* msrl.w.mv.i acc3, acc2, acc0[2] */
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
      __asm__ volatile(".word 0x85db1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* msrl.w.mv.i acc3, acc1, acc2[3] */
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
      __asm__ volatile(".word 0x84db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msrl.w.mv.i acc0, acc1, acc2[1] */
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
      __asm__ volatile(".word 0x85db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msrl.w.mv.i acc0, acc1, acc2[3] */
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
      __asm__ volatile(".word 0x845b1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msrl.w.mv.i acc1, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x84db1b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msrl.w.mv.i acc2, acc1, acc2[1] */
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
      __asm__ volatile(".word 0x854b9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msrl.w.mv.i acc1, acc0, acc3[2] */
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
      __asm__ volatile(".word 0x845b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msrl.w.mv.i acc0, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x847a1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msrl.w.mv.i acc1, acc3, acc0[0] */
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
      __asm__ volatile(".word 0x8453122b" :: "r"(a_), "r"(b_) : "memory"); }  /* msrl.w.mv.i (s_size = d_size = 00)  [phai bi tu choi] */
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
      __asm__ volatile(".word 0x865b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msrl.w.mv.i acc0, acc1, acc2[4] */
    ct_dump(&ct_out[1409]);
    ct_out[0] = 12;

    return 0;
}
