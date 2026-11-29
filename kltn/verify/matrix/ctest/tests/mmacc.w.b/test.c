/* =============================================================================
 * Test C lenh : mmacc.w.b
 * Nhom lenh   : Matrix multiplication integer (int8 -> int32)
 * Cu phap     : mmacc.w.b md, ms2, ms1
 * Ngu nghia   : md(acc) += ms1(A, MxK) * ms2(B chuyen vi, NxK)^T, tich luy 32-bit wrap (s8 x s8)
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x18FFBF63u, 0xA440591Au, 0x04A57907u, 0xA522E03Au, 0x6DE8261Eu, 0xAA22BD25u, 0x57918375u, 0xB4019038u, 0x96515AB1u, 0xB37C2263u, 0xFA796F67u, 0xCFBDFB99u, 0x8EA53DACu, 0x59C66ACDu, 0x1AAC5A11u, 0x8335277Cu};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0xF7A2F70Du, 0x3A670F65u, 0x1C00CF6Eu, 0x9A45B9BDu, 0xFB68F8E6u, 0x872C7A71u, 0x21B98EB8u, 0x8A3FA999u, 0x654B69EAu, 0x995CA733u, 0xBE539E7Eu, 0x00796490u, 0x327D8486u, 0x122AD4FAu, 0xFAE10C56u, 0xC4832D69u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xAE40EDB3u, 0x8AC164A8u, 0x4DADEF90u, 0xF3DEB272u, 0x00F7B40Cu, 0xCE03E580u, 0xCA19FBB5u, 0xAC347340u, 0x415840D2u, 0x22A2C3BDu, 0xA090B330u, 0xCC68E559u, 0x2CC17A04u, 0xA78C8DAEu, 0x58E6BBB9u, 0x34C36B21u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x04030201u, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x08070605u, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x281E140Au, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x03FE019Cu, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x7F7F7F7Fu};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000001u, 0x81818181u, 0x81818181u, 0x81818181u, 0x00000100u, 0x81818181u, 0x81818181u, 0x81818181u, 0x01010101u, 0x81818181u, 0x81818181u, 0x81818181u, 0xFB04FD02u, 0x81818181u, 0x81818181u, 0x81818181u};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0xF24E9A7Eu, 0xFDB7DBBDu, 0x04744C70u, 0x7921F26Cu, 0xDA4224B1u, 0x235895BAu, 0xCAA9E423u, 0xC9A38375u, 0x85915690u, 0x37E1BC95u, 0x26999CE0u, 0xBB182316u, 0x0703C649u, 0x66608EADu, 0xA6EDA4BCu, 0x899D8EC0u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x9444F45Bu, 0x830A903Eu, 0x3CCE7506u, 0xC3969867u, 0xF07958E2u, 0xDFE5497Bu, 0x0AC01D06u, 0xBB7D702Au, 0x6D483A57u, 0x59884BBFu, 0x2FBDAD6Du, 0x3DFECBFAu, 0x47BB8A51u, 0xF6A7C62Eu, 0x9EAD49CEu, 0x266FF017u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x447B3820u, 0xEC5EB5E0u, 0x1FD7E000u, 0x883DDE6Fu, 0x2CA3CC10u, 0x2118E305u, 0x8DA49ADAu, 0x6733B524u, 0x5D1307EFu, 0x25CC1F62u, 0x8CD03705u, 0xA1B8FABAu, 0x4CBBD8B0u, 0x34662CB2u, 0xBEFB589Du, 0x1DE4233Cu};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0xD5341E8Cu, 0x730F22A4u, 0x02C4F25Eu, 0x0F10191Cu, 0x1F9B1752u, 0x3D674C61u, 0xE7B535F1u, 0x7D2E311Du, 0xB7E925CCu, 0xB2FDB0A6u, 0x8170B149u, 0xF104BBD0u, 0xFFFFF86Bu, 0xC07AA36Eu, 0xF33F3AF2u, 0xA8143C80u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x15A361BBu, 0x98EE6B4Au, 0x29659AF6u, 0x97C7C653u, 0x98B9A778u, 0x6155EABAu, 0xFE9C4C5Fu, 0xEBAABB58u, 0x4D09A242u, 0xF0112FD4u, 0xB89022DBu, 0x7A931BE4u, 0x118D1D8Bu, 0xE3AF4122u, 0x0AB1131Au, 0xF62B4017u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x19F0C603u, 0xC370020Fu, 0xC1381B33u, 0x197B7DF4u, 0x8BBC8D0Au, 0x154BD0B1u, 0x33D921D1u, 0x7135D344u, 0xCA1C4710u, 0x73178BE9u, 0xF94D10E0u, 0xA57D9838u, 0x27BB5F9Du, 0xFFEA74B8u, 0x7EFAE1A1u, 0x38F3EC84u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x58C722D6u, 0xC56D836Eu, 0xA0D9ED11u, 0x5CED7885u, 0x04C2FB2Fu, 0xC39C6A13u, 0x53D7E3F2u, 0x5A76A649u, 0xBB851E52u, 0xCEDE07E4u, 0xDD0AD7F4u, 0x4346D247u, 0xE18F0C57u, 0x8EEA1C5Du, 0x83B3F4C4u, 0x1A8CDD32u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0xD271F25Du, 0x732A8D1Eu, 0xD1BBDD58u, 0x8FC3FFF0u, 0x16835784u, 0x1A874024u, 0x282676C7u, 0x96AF6167u, 0x176AA1DFu, 0x78B720CFu, 0xC8487308u, 0x23159CE5u, 0x7CE22993u, 0x0E1C4592u, 0xA281FEA2u, 0xA82AA2E4u};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0xD0C37900u, 0xDBF39D8Eu, 0x09B478CFu, 0xFFF230E4u, 0x7AE9077Du, 0xDEC4905Du, 0x8CB46FA4u, 0xC37405DEu, 0xE9B1282Eu, 0xA99A8013u, 0x02ECAB89u, 0xF2C832F4u, 0x80122219u, 0xD2193EDDu, 0x618A37A5u, 0x868A142Eu};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x9E940D4Bu, 0x9C9016C6u, 0x09EC776Du, 0x403DF205u, 0x798E7663u, 0x957E97D1u, 0xF00D3134u, 0x73696D36u, 0x92C7ACDEu, 0x06A6B1DEu, 0x575F64DDu, 0xAB3D6AFCu, 0x7B549EB6u, 0x53EA34D2u, 0x8A6699B1u, 0xE30E8BFAu};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0x8311D30Du, 0xC5C277C2u, 0xFD56C959u, 0xC88E9B9Eu, 0xE54363BEu, 0xEFDB106Cu, 0x0450E095u, 0xEDFCE9E8u, 0xBBC3BE1Bu, 0xEE582C82u, 0x586E045Eu, 0xC3A3352Au, 0x3B9D164Cu, 0xB115CADFu, 0x32E08E1Bu, 0x220364F2u};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0xD1FB8E25u, 0x866E748Bu, 0x378A39E4u, 0x07A9F0E2u, 0x37FD3DF0u, 0x01B39411u, 0x2BF2D344u, 0x5116FA88u, 0xFDC8CC24u, 0x8E140A81u, 0x8311F68Du, 0xFEEE03DBu, 0x7E263170u, 0xE5021DBBu, 0x6992EBAEu, 0x083BD54Eu};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0x18181D45u, 0xFABEE6E4u, 0x78CB84B9u, 0x2204B995u, 0x2BB26447u, 0x2DD1668Eu, 0x0BB086C6u, 0x4D4E1883u, 0x9BF37830u, 0x38AADB8Au, 0xF57005AFu, 0x4A2A96F3u, 0x2E52F9E2u, 0x65376261u, 0xD332956Au, 0x88D01DABu};
static const uint32_t d27[16] __attribute__((aligned(16))) = {0x7F037BB3u, 0x77013F52u, 0xF121CBADu, 0x34606DABu, 0xDB3FCB05u, 0xF7E04FF8u, 0xBAAC3B62u, 0x5281BF9Fu, 0xAEF78BD3u, 0xAAE4B2D5u, 0x5A1BBCC5u, 0x7A59726Du, 0xB3FED664u, 0xAD0FC85Cu, 0x2F2DBDBDu, 0x783097A5u};
static const uint32_t d28[16] __attribute__((aligned(16))) = {0x2AE2E2F0u, 0x41A369F9u, 0xC053FA51u, 0x9228F2FBu, 0xAE95D7E4u, 0x06EDDF7Fu, 0x14412EE4u, 0x760C8E1Du, 0x0098FB01u, 0xCDDF3CCAu, 0xEEDA214Fu, 0x2D0FA16Eu, 0xBF83CD40u, 0x7FA0F254u, 0xD46DCF76u, 0xAC23DC86u};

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
      __asm__ volatile(".word 0x19900a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmacc.w.b acc0, tr1, tr0 */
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
      __asm__ volatile(".word 0x19b10aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmacc.w.b acc1, tr3, tr2 */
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
      __asm__ volatile(".word 0x19a00b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmacc.w.b acc2, tr2, tr0 */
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
      __asm__ volatile(".word 0x19900a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmacc.w.b acc0, tr1, tr0 */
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
      __asm__ volatile(".word 0x19900bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmacc.w.b acc3, tr1, tr0 */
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
      __asm__ volatile(".word 0x19900aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmacc.w.b acc1, tr1, tr0 */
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
      __asm__ volatile(".word 0x19b10a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmacc.w.b acc0, tr3, tr2 */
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
      __asm__ volatile(".word 0x19908b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmacc.w.b acc2, tr1, tr1 */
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
      __asm__ volatile(".word 0x19900aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmacc.w.b acc1, tr1, tr0 */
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
      __asm__ volatile(".word 0x19818bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmacc.w.b acc3, tr0, tr3 */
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
      __asm__ volatile(".word 0x1b900a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmacc.w.b acc0, tr1, tr0 (int4)  [phai bi tu choi] */
    ct_dump(&ct_out[1281]);
    ct_out[0] = 11;

    return 0;
}
