/* =============================================================================
 * Test C lenh : madd.w.mv.i
 * Nhom lenh   : Element-wise integer (.w = 32-bit)
 * Cu phap     : madd.w.mv.i md, ms2, ms1[imm3]
 * Ngu nghia   : md[i][j] = ms2[i][j] + ms1[imm3][j] (32-bit, wrap)
 *               chi xet tile mtilem x mtilen; phan tu ngoai tile = agnostic
 * Danh sach case:
 *   01 [normal] tile 4x4, md=acc0 ms2=acc1 ms1=acc2, du lieu ngau nhien, vector hang 0
 *   02 [normal] tile 4x4, gia tri de doc, md=acc3 ms2=acc2 ms1=acc0, vector hang 2
 *   03 [normal] tile M=2 N=3, vector la hang 3 (nam ngoai M - van hop le)
 *   04 [edge  ] gia tri bien: INT32_MAX/MIN, -1, 0, tran so, vector hang 1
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0xE268FA24u, 0x8990C9F4u, 0x1357D4FFu, 0xF8F299DFu, 0xE7CC061Au, 0xA3D6B962u, 0xFB7A8CB9u, 0x74F2E915u, 0xCBF30BA0u, 0x8FCBF5FEu, 0x2A83A347u, 0x275AB8C8u, 0x2F7DCDE0u, 0x57CEC7A6u, 0xFC08A567u, 0x835B3ACBu};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x0EC40804u, 0x1A819295u, 0x4422A100u, 0xD1C46EADu, 0x02FBBF8Cu, 0x78193A73u, 0x056D4CF6u, 0x68CA47F5u, 0x63A4BD66u, 0x041151E2u, 0x99A0DF8Bu, 0x418A22BCu, 0xB0FEDEA6u, 0x4B01F57Fu, 0x15C66616u, 0xFDFEFBE2u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xFF7D3EBDu, 0x076E5004u, 0x77AB8150u, 0xD31E27A2u, 0x152321AFu, 0x019D0770u, 0x9FA56A41u, 0x57C6EB08u, 0x3375E613u, 0x30B0CE8Au, 0x7E79E249u, 0x9046ECA8u, 0x0D9923C1u, 0xB5CFB89Eu, 0x9AE816AAu, 0x1F6795ADu};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x0000000Au, 0x00000014u, 0x0000001Eu, 0x00000028u, 0xFFFFFFFBu, 0xFFFFFFF1u, 0x00000019u, 0x00000023u, 0x000003E8u, 0xFFFFF830u, 0x00000BB8u, 0xFFFFF060u, 0x00000007u, 0x00000000u, 0xFFFFFFFFu, 0x0001E240u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000001u, 0x00000002u, 0x00000003u, 0x00000004u, 0x00000005u, 0xFFFFFFFAu, 0x00000007u, 0xFFFFFFF8u, 0x00000064u, 0x000000C8u, 0xFFFFFED4u, 0x00000190u, 0xFFFFFFF9u, 0x00000009u, 0x00000001u, 0xFFF6040Fu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x653FD816u, 0xEB170696u, 0xEA92E560u, 0xDE07A784u, 0x6F661243u, 0x93D99D87u, 0xF889A818u, 0x7E6C3738u, 0xAE409268u, 0x9BB5F38Au, 0xC76B33CCu, 0x8AC35F6Du, 0xA31FDB89u, 0xF06CB5C4u, 0x75059377u, 0x9ED9A4D0u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x52DE4D96u, 0xF330C4D9u, 0xA00FC4A8u, 0xD35D40D3u, 0xA64957D3u, 0xB3B11E16u, 0x91E1F8E4u, 0x5B0FA64Du, 0x05D2EEBDu, 0x2B48D6D9u, 0x4CB37C73u, 0x72C76646u, 0xC1EC6483u, 0xCCD0108Bu, 0x1229339Cu, 0x777EFCB6u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x41DFF7F4u, 0xCE206573u, 0x3355BA75u, 0xBBC252A5u, 0xAEDA8B90u, 0xC7D996AAu, 0xB1CBA8E3u, 0x69A5086Du, 0x8F5628AEu, 0xC04337FAu, 0x9A5F3F42u, 0x28E27D6Bu, 0xF1985010u, 0xAECA0CF3u, 0xE195F13Au, 0x8355141Fu};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x83C32D8Au, 0x55E37C1Du, 0xF4787E3Au, 0x78D9DA62u, 0x5755B31Cu, 0xDD93AB7Fu, 0x83694A34u, 0x444C69D5u, 0x23A661C3u, 0xEBD4E61Bu, 0x3521F66Fu, 0xCA4D4E1Du, 0xCBF51D15u, 0x3111A681u, 0xBE79FE42u, 0xA5B4E87Eu};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x6FA0FF3Eu, 0xCDA855B9u, 0x8F20DC52u, 0x65E3C30Cu, 0xBAA0EBDBu, 0x66A63CCAu, 0xB9A0D10Bu, 0x32DFEA81u, 0xAF39C687u, 0x6E307C1Du, 0x11D9A161u, 0x817D1047u, 0xB63E970Eu, 0xAA033DA6u, 0xA9E773C4u, 0xEBA2371Eu};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0xBFBBBF9Bu, 0x79EBCCDAu, 0x9121A653u, 0x7722F0E3u, 0x00757B46u, 0x775548A2u, 0x5FBAC2F3u, 0x02C500B9u, 0xF3F2B00Cu, 0x538C80EAu, 0x9C275A5Fu, 0x46CB5CDDu, 0xA4AA32F2u, 0xA7439C75u, 0x87B84BA3u, 0x966B5A46u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xD8905B9Bu, 0x7C38C38Bu, 0x59F386FFu, 0x837B94FCu, 0x9E2A8AD8u, 0x8B3F0CB7u, 0xA3E15151u, 0xC1036FC7u, 0x811F88E9u, 0x4B49D1E7u, 0x98CA77DFu, 0x4BCAC77Fu, 0xD894DACBu, 0x84A4BEFAu, 0xEA3688B6u, 0x64A32488u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x45FAF878u, 0x9C8D9A67u, 0xDBEBAACEu, 0xB1AB688Cu, 0xCAA7AF7Fu, 0xD341A034u, 0x527B4ADEu, 0xDA871580u, 0x778FEF91u, 0x7440E490u, 0xC99631E5u, 0xF509DECDu, 0xD74A2683u, 0xB1978E53u, 0x02E30F18u, 0x17A187CDu};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x1C140D1Au, 0xA81C801Eu, 0x9EEF1A56u, 0x8463988Cu, 0x99935DBAu, 0x6FE4EC5Fu, 0x4D009D83u, 0xC042D26Au, 0xE12922D5u, 0x16DE6A9Cu, 0x5830643Cu, 0xFBB7B14Eu, 0xF2C2164Du, 0x1E1E1FBEu, 0x7A447C46u, 0xFC3447BCu};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0xF1768EB6u, 0xA6DC9919u, 0x4558DEF6u, 0x1C6E80AFu, 0xB84155B6u, 0x55A99885u, 0x38449789u, 0x55D4B37Bu, 0xE6B8927Fu, 0xC29FFED4u, 0x6765F5F9u, 0x6434B491u, 0x74DD3B2Du, 0x11DE2E55u, 0xE63766B8u, 0x61232F61u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x9E918CA5u, 0xCE42E81Bu, 0x36653A22u, 0xEDE06309u, 0x579FA76Eu, 0xB85A69C6u, 0xCC40C8A0u, 0xC5D628F0u, 0x511F42E8u, 0xC0994809u, 0xD290B088u, 0xFC907C31u, 0x35D8CEC4u, 0xEE0C1089u, 0xD3AE4962u, 0x0AAE3772u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x351262BDu, 0x92CEC36Du, 0x3BCE07D3u, 0xE876AE0Au, 0x7C959148u, 0x051CABA1u, 0x3BF3CF0Du, 0xEDC5D25Fu, 0x7F21FD27u, 0x80037C18u, 0xB1E97545u, 0xDA412C53u, 0x780E6549u, 0xAE65A6EFu, 0xC11CBD91u, 0x33515543u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x55DE2947u, 0xB63BB1F0u, 0x0335DDD7u, 0xB962C7A5u, 0x2B986897u, 0x4CF1CDADu, 0x7EFB7070u, 0x17EC172Au, 0xC5223905u, 0xEB094E7Cu, 0x9D5D4CD8u, 0x6139B158u, 0x324620D8u, 0x44074C04u, 0xD873720Fu, 0x2590FEE2u};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0xE635DC2Du, 0xE4F96F2Cu, 0x71B68E49u, 0xF8FE8BFCu, 0x74512555u, 0x738A4AD9u, 0xDB7125BCu, 0xCFF3D4C8u, 0x2E6580F2u, 0x1979B15Eu, 0x495E5784u, 0x336598E7u, 0x7F6B6637u, 0xF883C298u, 0x01B7DDFFu, 0x9358AB6Du};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x93653ECDu, 0x88A56C97u, 0x205597BBu, 0xCE5BB103u, 0xC59E5D2Fu, 0xECB3763Au, 0x4247D40Eu, 0x9C0E97F3u, 0xF3625138u, 0x50F0579Eu, 0xB773ABAAu, 0x8CC6C6ACu, 0xB7796D80u, 0x40E37005u, 0xAE88F44Eu, 0xB8B82B2Au};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0x95E520A2u, 0x2F8C0CA1u, 0xD2440C79u, 0xEC7829E0u, 0x73419F84u, 0x62A2ED2Cu, 0xEB9CAA32u, 0xB2D03076u, 0xF99BAB7Fu, 0x2F02E36Eu, 0xC63E4875u, 0x5BAD5839u, 0x6775E777u, 0x63C12D07u, 0xE81D4077u, 0x26F1F14Eu};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0xD228ACDDu, 0x08AB65BFu, 0x5C5A4E6Du, 0xCD893DE0u, 0x74A65751u, 0xE78E2EEEu, 0x1DD0B05Au, 0xE7463FE9u, 0xA79A7BD5u, 0xA8229760u, 0x4C261714u, 0x222BEB1Eu, 0xD414698Eu, 0x9625F2C5u, 0xF7E23F4Eu, 0x6C781AC6u};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0x1C8954DBu, 0x3F944CC5u, 0x5166BF2Fu, 0xDC7444DFu, 0x7F534B15u, 0xDD005CCDu, 0x9853477Fu, 0x57ACF7F4u, 0x92EFB2EAu, 0x29B2F869u, 0x448CCA7Bu, 0x3E14A6E1u, 0xBC701B41u, 0x8EE8F2C3u, 0x9DF0236Cu, 0xAD0BE90Fu};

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
      __asm__ volatile(".word 0x045b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* madd.w.mv.i acc0, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x056a1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* madd.w.mv.i acc3, acc2, acc0[2] */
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
      __asm__ volatile(".word 0x05db1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* madd.w.mv.i acc3, acc1, acc2[3] */
    ct_dump(&ct_out[257]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] gia tri bien: INT32_MAX/MIN, -1, 0, tran so, vector hang 1 ---- */
    ct_set(5, d8);  /* ms2 */
    ct_set(6, d9);  /* ms1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x04db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* madd.w.mv.i acc0, acc1, acc2[1] */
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
      __asm__ volatile(".word 0x05db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* madd.w.mv.i acc0, acc1, acc2[3] */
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
      __asm__ volatile(".word 0x045b1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* madd.w.mv.i acc1, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x04db1b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* madd.w.mv.i acc2, acc1, acc2[1] */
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
      __asm__ volatile(".word 0x054b9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* madd.w.mv.i acc1, acc0, acc3[2] */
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
      __asm__ volatile(".word 0x045b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* madd.w.mv.i acc0, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x047a1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* madd.w.mv.i acc1, acc3, acc0[0] */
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
      __asm__ volatile(".word 0x0453122b" :: "r"(a_), "r"(b_) : "memory"); }  /* madd.w.mv.i (s_size = d_size = 00)  [phai bi tu choi] */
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
      __asm__ volatile(".word 0x065b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* madd.w.mv.i acc0, acc1, acc2[4] */
    ct_dump(&ct_out[1409]);
    ct_out[0] = 12;

    return 0;
}
