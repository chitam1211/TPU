/* =============================================================================
 * Test C lenh : msettilem
 * Nhom lenh   : Configuration
 * Cu phap     : msettilem rs1
 * Ngu nghia   : mtilem = x[rs1] (giu nguyen gia tri, khong clamp); lenh dung tile kiem tra gioi han
 *               CSR khac va thanh ghi ma tran khong doi
 * Danh sach case:
 *   01 [normal] rs1 = 3 (0x3): gia tri hop le
 *   02 [normal] rs1 = 4 (0x4): gia tri lon nhat hop le
 *   03 [normal] rs1 = 1 (0x1): gia tri 1
 *   04 [edge  ] rs1 = 0 (0x0): gia tri 0 (tile rong)
 *   05 [edge  ] rs1 = 5 (0x5): vuot gioi han -> CSR giu 5, lenh dung tile la illegal
 *   06 [edge  ] rs1 = 4294967295 (0xFFFFFFFF): CSR giu du 32 bit khong dau
 *   07 [edge  ] rs1 = 2147483648 (0x80000000): CSR giu du 32 bit khong dau
 *   08 [edge  ] rs1 = 65538 (0x10002): CSR giu 65538, khong cat bit (neu cat -> 2 se ghi 2 hang)
 * Ghi chu     : CSR tile khong doc duoc tu CPU: sau lenh, msce32 acc0 / msae8 tr0 (probe) ghi so hang/cot
 *               dung theo CSR moi; gia tri > gioi han -> probe illegal, khong ghi gi.
 *               Trang thai dau moi case: M=2 N=3 K=5.
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

uint32_t ct_out[1281] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x7861AE80u, 0x9641AE7Cu, 0xBED5AF18u, 0x2E6B9A8Au, 0x845B6FC7u, 0x6731C3BCu, 0x37BD2FF3u, 0x9374F45Bu, 0x8886D141u, 0x0F931A23u, 0x9FAC2A16u, 0x73D355ADu, 0x09E418C3u, 0x6A05D775u, 0x2855D8EFu, 0xD065CD89u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x8AA8EC27u, 0xBCAC7417u, 0x247BB3E7u, 0x326754A4u, 0xA89049E0u, 0x1E784127u, 0xEA4075BEu, 0xD7A71939u, 0xF0F6F92Fu, 0x75B9FA72u, 0xB31CDA80u, 0x572FF348u, 0xBE9C2A49u, 0x7939BE8Cu, 0xBCE89DE3u, 0xA2D9A80Eu};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x03EA1033u, 0x7AA152EDu, 0x9660B900u, 0x2FB50BB6u, 0xFFA5C8C3u, 0x73963D02u, 0x4ACA32A9u, 0xEA98E33Eu, 0x1450591Eu, 0x92809926u, 0x7E2622C6u, 0xF4CC71DFu, 0x3A3D3D3Bu, 0x8CBFA29Bu, 0x98F34BEEu, 0xBD75554Bu};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0xA9AE11E2u, 0xC1A5A932u, 0xB65A0E79u, 0x15C3AFEDu, 0x3BD82872u, 0x503BA8B9u, 0x9D39A12Bu, 0x5CC37A74u, 0xB44DCB1Bu, 0xBF3B74A3u, 0xB2A498C4u, 0x434FCB8Cu, 0x24F890CAu, 0x51515789u, 0xEC648395u, 0x512E74E8u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0xF27CB479u, 0x7186A0A9u, 0xEF801292u, 0x3290AA74u, 0x454348DDu, 0x1694CB32u, 0x7E279D29u, 0xD239F410u, 0x50C00DD2u, 0xCAE0D1C0u, 0x46E24D78u, 0x5D2DC3AEu, 0x7F713BC2u, 0xC36B6742u, 0xA0C3D52Au, 0xEEEF4E5Cu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x34A23E74u, 0x0D9729C5u, 0xF4C7C6B2u, 0x4F09DB5Eu, 0xF9942E9Du, 0x2ED34058u, 0xA906E192u, 0xF56048FCu, 0xA427A3DBu, 0x7F951250u, 0x2BD63853u, 0x57605012u, 0x01D8C7C4u, 0x848D0C85u, 0x53076666u, 0xCCB386E9u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x92B58571u, 0xDB190D2Au, 0x0CFB3C7Au, 0xB25F161Fu, 0xEBAAC6AEu, 0x2B6DD7BAu, 0x15E3701Du, 0xE970868Bu, 0xB8B3A793u, 0x1D2BD7A9u, 0xD4E40473u, 0x4947FEFFu, 0xB80214A6u, 0x9D141E2Au, 0xB8EB0CE3u, 0x086AB3C9u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x27AF10D3u, 0xD2A72F32u, 0xEC447AE5u, 0x25B6A4C6u, 0x170676E7u, 0x44E5BCF3u, 0xB68D08DAu, 0xBCFD7E6Du, 0xA59F96F1u, 0xE0BDFE10u, 0xA96B0EF0u, 0xE8B7EFBFu, 0x86362721u, 0x7060DEC9u, 0xC203FC7Bu, 0x6C3F998Eu};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x2E8BAC9Bu, 0xBC477546u, 0xA4D13416u, 0x22B32030u, 0x869D1370u, 0x3BDB78C4u, 0x760BE294u, 0xA39EFE69u, 0xB6C46637u, 0x95BD5ACFu, 0x8213D268u, 0x07FB6B33u, 0x6F095306u, 0xFB06C329u, 0x494E9E94u, 0x5EC8D530u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0xB1FF964Du, 0xA7257A89u, 0xDAA64001u, 0x1F46F04Cu, 0x08BD4531u, 0x33AD8E75u, 0x5F9BF2CAu, 0x32A866ACu, 0x8A827088u, 0x17E03724u, 0x001CE798u, 0x3D6C4B92u, 0x46E966F3u, 0xA54260D9u, 0x2954B1FAu, 0x69B60E2Cu};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0xCD78828Cu, 0xC5E1161Bu, 0x0F409C2Cu, 0xEEC70F01u, 0x74ABA9C9u, 0x21E74301u, 0x0EB255CDu, 0x1528A5C7u, 0x117EA4A7u, 0xE8A5D855u, 0xC8D61F9Eu, 0x0F8F9206u, 0x85B72962u, 0x396B2790u, 0x8A9DFCD3u, 0x337A0357u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x0D9BCC33u, 0x0006B329u, 0xAABA3341u, 0x2C0542F9u, 0xDCE3B291u, 0xDA3D080Bu, 0x6F89E381u, 0x14AD185Au, 0xBEBDFBCFu, 0xB56330EBu, 0x7955AD68u, 0x1BC34AA4u, 0x5DAE36B2u, 0x6980AB72u, 0xD18B75ACu, 0x6E3D356Fu};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x34461E81u, 0x716DC4ABu, 0xEA61A48Du, 0x7EF90763u, 0x3618E3BDu, 0xD490890Eu, 0x3D9CFE00u, 0xC00612C3u, 0xEDC130C7u, 0xC36C0B99u, 0xCD7ECE62u, 0xCB387DEDu, 0x5D5C4B82u, 0xF17D740Bu, 0xA1E336DAu, 0x2D8F771Cu};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x1306E8C8u, 0xB44A2818u, 0xC1FAAF00u, 0x7CB6F596u, 0x59F7FD88u, 0xE2ECDC46u, 0x7391E853u, 0xE3545530u, 0xCF0E3E79u, 0x84001FECu, 0xB3513E68u, 0xD53AD264u, 0x5736C1A6u, 0x28986FF6u, 0x38FECF00u, 0x2CFBF769u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0xABDA0C3Eu, 0x8B06BA5Bu, 0xB89CEC32u, 0x446F4B13u, 0x0DE3EA9Bu, 0x2E4C9F93u, 0x78AAFB63u, 0x8C7B94EEu, 0xE410D344u, 0xB6445B2Cu, 0x1D45F3ACu, 0xDF574EA8u, 0x7A07FF03u, 0x1493D1C9u, 0xBF54202Fu, 0x3FD6D42Fu};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x8EE1F274u, 0xACDD4743u, 0xA0D7B233u, 0xD718E083u, 0x1108CEB2u, 0xFD36DFEEu, 0x621F4D33u, 0xDC48F05Fu, 0xDE51354Cu, 0x6BC0EF54u, 0x895DC5C5u, 0x6CB9AA15u, 0x6C85610Bu, 0x0770313Cu, 0x106EA831u, 0xE37CB82Eu};

int main(void)
{
    /* ---- CASE 01 [normal] rs1 = 3 (0x3): gia tri hop le ---- */
    ct_set(4, d0);  /* acc0 ngau nhien */
    ct_set(0, d1);  /* tr0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = 0x00000003u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilem t0 - t0 = 0x00000003 */
    ct_fill(&ct_out[1], 0xA5A5A5A5u, 16);
    ct_fill(&ct_out[17], 0xA5A5A5A5u, 16);
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 4u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - probe M x N */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 68u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - probe M x K */
    ct_dump(&ct_out[33]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] rs1 = 4 (0x4): gia tri lon nhat hop le ---- */
    ct_set(4, d2);  /* acc0 ngau nhien */
    ct_set(0, d3);  /* tr0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = 0x00000004u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilem t0 - t0 = 0x00000004 */
    ct_fill(&ct_out[161], 0xA5A5A5A5u, 16);
    ct_fill(&ct_out[177], 0xA5A5A5A5u, 16);
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 644u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - probe M x N */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 708u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - probe M x K */
    ct_dump(&ct_out[193]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] rs1 = 1 (0x1): gia tri 1 ---- */
    ct_set(4, d4);  /* acc0 ngau nhien */
    ct_set(0, d5);  /* tr0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = 0x00000001u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilem t0 - t0 = 0x00000001 */
    ct_fill(&ct_out[321], 0xA5A5A5A5u, 16);
    ct_fill(&ct_out[337], 0xA5A5A5A5u, 16);
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 1284u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - probe M x N */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 1348u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - probe M x K */
    ct_dump(&ct_out[353]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] rs1 = 0 (0x0): gia tri 0 (tile rong) ---- */
    ct_set(4, d6);  /* acc0 ngau nhien */
    ct_set(0, d7);  /* tr0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilem t0 - t0 = 0x00000000 */
    ct_fill(&ct_out[481], 0xA5A5A5A5u, 16);
    ct_fill(&ct_out[497], 0xA5A5A5A5u, 16);
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 1924u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - probe M x N */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 1988u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - probe M x K */
    ct_dump(&ct_out[513]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] rs1 = 5 (0x5): vuot gioi han -> CSR giu 5, lenh dung tile la illegal ---- */
    ct_set(4, d8);  /* acc0 ngau nhien */
    ct_set(0, d9);  /* tr0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = 0x00000005u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilem t0 - t0 = 0x00000005 */
    ct_fill(&ct_out[641], 0xA5A5A5A5u, 16);
    ct_fill(&ct_out[657], 0xA5A5A5A5u, 16);
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 2564u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - probe M x N */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 2628u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - probe M x K */
    ct_dump(&ct_out[673]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] rs1 = 4294967295 (0xFFFFFFFF): CSR giu du 32 bit khong dau ---- */
    ct_set(4, d10);  /* acc0 ngau nhien */
    ct_set(0, d11);  /* tr0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = 0xFFFFFFFFu; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilem t0 - t0 = 0xFFFFFFFF */
    ct_fill(&ct_out[801], 0xA5A5A5A5u, 16);
    ct_fill(&ct_out[817], 0xA5A5A5A5u, 16);
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 3204u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - probe M x N */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 3268u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - probe M x K */
    ct_dump(&ct_out[833]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] rs1 = 2147483648 (0x80000000): CSR giu du 32 bit khong dau ---- */
    ct_set(4, d12);  /* acc0 ngau nhien */
    ct_set(0, d13);  /* tr0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = 0x80000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilem t0 - t0 = 0x80000000 */
    ct_fill(&ct_out[961], 0xA5A5A5A5u, 16);
    ct_fill(&ct_out[977], 0xA5A5A5A5u, 16);
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 3844u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - probe M x N */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 3908u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - probe M x K */
    ct_dump(&ct_out[993]);
    ct_out[0] = 7;

    /* ---- CASE 08 [edge] rs1 = 65538 (0x10002): CSR giu 65538, khong cat bit (neu cat -> 2 se ghi 2 hang) ---- */
    ct_set(4, d14);  /* acc0 ngau nhien */
    ct_set(0, d15);  /* tr0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = 0x00010002u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilem t0 - t0 = 0x00010002 */
    ct_fill(&ct_out[1121], 0xA5A5A5A5u, 16);
    ct_fill(&ct_out[1137], 0xA5A5A5A5u, 16);
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 4484u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - probe M x N */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 4548u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - probe M x K */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 8;

    return 0;
}
