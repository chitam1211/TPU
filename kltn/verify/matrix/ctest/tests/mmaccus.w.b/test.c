/* =============================================================================
 * Test C lenh : mmaccus.w.b
 * Nhom lenh   : Matrix multiplication integer (int8 -> int32)
 * Cu phap     : mmaccus.w.b md, ms2, ms1
 * Ngu nghia   : md(acc) += ms1(A, MxK) * ms2(B chuyen vi, NxK)^T, tich luy 32-bit wrap (u8 x s8)
 * Danh sach case:
 *   01 [normal] tile day du M=4 N=4 K=16, A/B/C ngau nhien
 *   02 [normal] K=4, gia tri nho de doc, C = 0; byte ngoai K la rac (phai bi bo qua)
 *   03 [normal] tile chua day M=2 N=3 K=7
 *   04 [edge  ] moi byte = 0x80, K=16: tong tich lon nhat ve do lon
 *   05 [edge  ] moi byte = 0xFF, C = 0x7FFFFFF0 -> tran so 32-bit phai wrap
 *   06 [edge  ] K = 1, byte 0x7F / 0x80 xen ke
 *   07 [edge  ] K = 5: phan tu k=4 o word 1, byte 5..15 la rac
 *   08 [edge  ] ms1 = ms2 = tr1: C += A * A^T
 *   09 [edge  ] K = 0: tong rong -> C giu nguyen
 *   10 [edge  ] vuot gioi han M=9 N=6 K=20 -> illegal, khong ghi C
 *   11 [edge  ] bien the int4 (inst[25] = 1) chua ho tro -> phai bi bo qua
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

uint32_t ct_out[1409] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x8F1B7993u, 0x7EDDC754u, 0xB232AF51u, 0xE283971Cu, 0x112C0415u, 0x27409140u, 0x31A5F91Bu, 0x02AEBD9Du, 0xFA080959u, 0x2A4D7068u, 0x2148F9E2u, 0x94F840A3u, 0x435FFB7Eu, 0x7FFA9393u, 0x34A6B345u, 0x91B4446Du};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x7F226B98u, 0x7F930436u, 0x5DB2BE1Cu, 0xEEBD88CDu, 0xAB7F83FAu, 0x03096025u, 0x0634FB5Eu, 0x0366A0E1u, 0x0A2758BDu, 0x5FA5F5A0u, 0x085C5DD4u, 0xB8214C56u, 0x614B5FE1u, 0x03D34343u, 0x45B67624u, 0x56E21FCFu};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xEF5E8232u, 0xC6755841u, 0x1B91E7C5u, 0xA28DCAF0u, 0xD8EFA73Bu, 0x5BBE1FFAu, 0x166E501Cu, 0x3231F08Eu, 0xCF8FF3C9u, 0x52F93DA5u, 0x63B2360Au, 0x37B742CEu, 0x49AA9AA3u, 0xE6292156u, 0xF28B0A69u, 0x9597BF73u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x04030201u, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x08070605u, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x281E140Au, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x03020164u, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x7F7F7F7Fu};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000001u, 0x81818181u, 0x81818181u, 0x81818181u, 0x00000100u, 0x81818181u, 0x81818181u, 0x81818181u, 0x01010101u, 0x81818181u, 0x81818181u, 0x81818181u, 0xFB04FD02u, 0x81818181u, 0x81818181u, 0x81818181u};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x922C4040u, 0x7AE878E1u, 0x6ECABCE2u, 0x21873813u, 0x7E4E4F55u, 0xA986EAFEu, 0xF7C450B0u, 0x5D5BB0DDu, 0xAB01C8DCu, 0x17EC3916u, 0x37F47CBAu, 0x3F70FAFCu, 0x1F66D2B6u, 0xD6DCAF99u, 0x7C9A4EB5u, 0xB5F71BE5u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0xD6057C5Du, 0xD09AB413u, 0x54B711DBu, 0x1E5219A6u, 0xFCF90E8Eu, 0x6398D8D8u, 0xEAD97113u, 0x47C60144u, 0x6D52A1CDu, 0x37F7104Du, 0x6014A4CBu, 0x616051EBu, 0xFC0D8E3Fu, 0x825ACA4Fu, 0xC7ACD8B3u, 0x2472F3FCu};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0xC4B45347u, 0x0181EE19u, 0x64813DB5u, 0x9000DCF4u, 0xC64F1D25u, 0x3197CB32u, 0xD912F2BBu, 0xB6CC3243u, 0xF5E10D51u, 0x71641474u, 0x3A7EE845u, 0xC1A54B5Cu, 0x1799D310u, 0x12452F6Bu, 0xFFDDB3ECu, 0x255E92CCu};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x86E8C506u, 0xEF3FA627u, 0x14D1D147u, 0x341E2994u, 0x47C489F6u, 0xB01181BEu, 0x09A3C0B1u, 0x8A973740u, 0x56E7114Bu, 0x824AE891u, 0x702BCDD9u, 0x5A36E0EDu, 0xF7AEBC21u, 0xD7DC4F52u, 0x9524D61Au, 0x2DA95231u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x0430A502u, 0x7C41AA34u, 0xC1DC399Bu, 0xA8044983u, 0x973C7EFBu, 0x3C1C67A7u, 0xFD3E4067u, 0x2BBED211u, 0xFDCCB999u, 0x6ECF3926u, 0xE2A45698u, 0xC1363C1Bu, 0x5C98037Bu, 0x4EC54DDEu, 0x9DE73338u, 0x4C175155u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x5F762BECu, 0x6E86407Au, 0x8C96CE38u, 0x64F9DE33u, 0x96AC5031u, 0x86659659u, 0x82DC1FC0u, 0x60549B19u, 0x60B0291Bu, 0x2A172184u, 0x245C6366u, 0xEE82298Du, 0x01D2A46Eu, 0x74242DEAu, 0x832DA0E8u, 0xB8041FDAu};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0xF4A777DCu, 0xF42ACB1Fu, 0x22F86AA7u, 0xAFBA516Eu, 0xF80903DCu, 0xECAE761Bu, 0x481BBF22u, 0xFF526274u, 0xEEC9F380u, 0xDEB66C1Cu, 0x3CA2728Eu, 0x97D11D1Bu, 0xB0220285u, 0x6987406Bu, 0x28805785u, 0xA0A37AA4u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0xEE008750u, 0xC3808409u, 0x20D633F3u, 0xDA69246Du, 0xFF4EA161u, 0x73FE37DBu, 0x40EB6F77u, 0x1DDAD08Fu, 0x37D712DAu, 0x517D8FE3u, 0x40D91428u, 0x833FB0B2u, 0x7CEED6EAu, 0x216B9548u, 0xC8A18603u, 0xC3815F5Eu};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0xD78D3E36u, 0xC3CDFB98u, 0xDA610E85u, 0xE4268097u, 0x7E46C33Eu, 0x1B426E44u, 0xBD0B8014u, 0x4F45D2C4u, 0x7E30FEC3u, 0x5AF2BD1Au, 0xAF448F94u, 0x883FB7AEu, 0x6A4BDA07u, 0xC59A4535u, 0xB2EE441Bu, 0x7A8A0255u};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x66ED6E26u, 0xF2DE6C2Bu, 0x19AF73E1u, 0x786DCFB2u, 0x9DE889D0u, 0x5F9D598Fu, 0x100F7B95u, 0x14415B7Eu, 0x5B220664u, 0xE89585F9u, 0x32B2225Cu, 0xFAB42739u, 0xF6C56BF2u, 0xBD8029CFu, 0xD65EB24Eu, 0xD2ED4115u};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0x273C41F2u, 0xB3044572u, 0x7954AFA7u, 0x0DD0262Fu, 0x859F3F11u, 0x700E3174u, 0x3659AAD4u, 0x87E58218u, 0x92954E3Au, 0xC9DB451Eu, 0x3D168566u, 0xEA226FDEu, 0x494B6023u, 0xA5A6919Bu, 0x8E959843u, 0xF35B3072u};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0xA3D43D52u, 0x0046CD92u, 0x9183032Cu, 0xFE0D34D1u, 0x996FF3D6u, 0xEBDAFFE9u, 0xA73C42C8u, 0xC24507CFu, 0x4FF31649u, 0x57E0557Fu, 0x1EBCA6F3u, 0x8D1897C8u, 0xE45F754Bu, 0x9E538797u, 0xF7E9FFE9u, 0x7FCE93C9u};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0xD5D3D951u, 0x4B2E3611u, 0xAC9BCE2Au, 0x060F0907u, 0xB6B26E95u, 0xBDA01B84u, 0x9502BB42u, 0xF85B1E4Au, 0xB89ECD08u, 0xDD6957F6u, 0x9FF38D27u, 0x3B25F019u, 0x7536A4B7u, 0xC31EECE3u, 0xFD0723BCu, 0xB8A9A5F8u};
static const uint32_t d27[16] __attribute__((aligned(16))) = {0x52A247D8u, 0x69A9D621u, 0x67896530u, 0xF66E4197u, 0x9DC49C87u, 0xBC07C9B8u, 0x3320297Au, 0xBA6B1E9Cu, 0xC4E382EFu, 0x67E8A305u, 0xEEED27D0u, 0x6CC9882Fu, 0x01163334u, 0x3601662Au, 0xD57D9ECAu, 0x8ACA355Bu};
static const uint32_t d28[16] __attribute__((aligned(16))) = {0x1D607B01u, 0x08B8C58Eu, 0x60BA8842u, 0xFC28BEF5u, 0x33538058u, 0x2AA68F86u, 0x2152EEB2u, 0xEAA7487Au, 0x845885B1u, 0x87E36BB1u, 0x9F314C77u, 0x6D4481C9u, 0x5B227FA6u, 0x1B61432Bu, 0x3F66693Au, 0xD296D7C7u};

int main(void)
{
    /* ---- CASE 01 [normal] tile day du M=4 N=4 K=16, A/B/C ngau nhien ---- */
    ct_set(0, d0);  /* tr0 ngau nhien */
    ct_set(1, d1);  /* tr1 ngau nhien */
    ct_set(4, d2);  /* acc0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x18900a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccus.w.b acc0, tr1, tr0 */
    ct_dump(&ct_out[1]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] K=4, gia tri nho de doc, C = 0; byte ngoai K la rac (phai bi bo qua) ---- */
    ct_set(2, d3);  /* A, word 1..3 = rac */
    ct_set(3, d4);  /* B, word 1..3 = rac */
    ct_set(5, d5);  /* acc1 = 0x00000000 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x18b10aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccus.w.b acc1, tr3, tr2 */
    ct_dump(&ct_out[129]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] tile chua day M=2 N=3 K=7 ---- */
    ct_set(0, d6);  /* tr0 ngau nhien */
    ct_set(2, d7);  /* tr2 ngau nhien */
    ct_set(6, d8);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1003802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 7 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x18a00b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccus.w.b acc2, tr2, tr0 */
    ct_dump(&ct_out[257]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] moi byte = 0x80, K=16: tong tich lon nhat ve do lon ---- */
    ct_set(0, d9);  /* tr0 = 0x80808080 */
    ct_set(1, d10);  /* tr1 = 0x80808080 */
    ct_set(4, d11);  /* acc0 = 0x00000000 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x18900a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccus.w.b acc0, tr1, tr0 */
    ct_dump(&ct_out[385]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] moi byte = 0xFF, C = 0x7FFFFFF0 -> tran so 32-bit phai wrap ---- */
    ct_set(0, d12);  /* tr0 = 0xFFFFFFFF */
    ct_set(1, d13);  /* tr1 = 0xFFFFFFFF */
    ct_set(7, d14);  /* acc3 = 0x7FFFFFF0 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x18900bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccus.w.b acc3, tr1, tr0 */
    ct_dump(&ct_out[513]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] K = 1, byte 0x7F / 0x80 xen ke ---- */
    ct_set(0, d15);  /* tr0 = 0x807F807F */
    ct_set(1, d16);  /* tr1 = 0x7F807F80 */
    ct_set(5, d17);  /* acc1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x18900aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccus.w.b acc1, tr1, tr0 */
    ct_dump(&ct_out[641]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] K = 5: phan tu k=4 o word 1, byte 5..15 la rac ---- */
    ct_set(2, d18);  /* tr2 ngau nhien */
    ct_set(3, d19);  /* tr3 ngau nhien */
    ct_set(4, d20);  /* acc0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x18b10a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccus.w.b acc0, tr3, tr2 */
    ct_dump(&ct_out[769]);
    ct_out[0] = 7;

    /* ---- CASE 08 [edge] ms1 = ms2 = tr1: C += A * A^T ---- */
    ct_set(1, d21);  /* tr1 ngau nhien */
    ct_set(6, d22);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x18908b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccus.w.b acc2, tr1, tr1 */
    ct_dump(&ct_out[897]);
    ct_out[0] = 8;

    /* ---- CASE 09 [edge] K = 0: tong rong -> C giu nguyen ---- */
    ct_set(0, d23);  /* tr0 ngau nhien */
    ct_set(1, d24);  /* tr1 ngau nhien */
    ct_set(5, d25);  /* acc1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 0 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x18900aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccus.w.b acc1, tr1, tr0 */
    ct_dump(&ct_out[1025]);
    ct_out[0] = 9;

    /* ---- CASE 10 [edge] vuot gioi han M=9 N=6 K=20 -> illegal, khong ghi C ---- */
    ct_set(3, d26);  /* tr3 ngau nhien */
    ct_set(0, d27);  /* tr0 ngau nhien */
    ct_set(7, d28);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2004802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 9 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3003002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 6 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x100a002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 20 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x18818bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccus.w.b acc3, tr0, tr3 */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    /* ---- CASE 11 [edge] bien the int4 (inst[25] = 1) chua ho tro -> phai bi bo qua ---- */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1a900a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccus.w.b acc0, tr1, tr0 (int4)  [phai bi tu choi] */
    ct_dump(&ct_out[1281]);
    ct_out[0] = 11;

    return 0;
}
