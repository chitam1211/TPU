/* =============================================================================
 * Test C lenh : msettileki
 * Nhom lenh   : Configuration
 * Cu phap     : msettileki uimm10
 * Ngu nghia   : mtilek = uimm10 (giu nguyen gia tri, khong clamp); lenh dung tile kiem tra gioi han
 *               CSR khac va thanh ghi ma tran khong doi
 * Danh sach case:
 *   01 [normal] imm = 16 (0x10): gia tri lon nhat hop le
 *   02 [normal] imm = 2 (0x2): gia tri 2
 *   03 [normal] imm = 1 (0x1): gia tri 1
 *   04 [edge  ] imm = 0 (0x0): gia tri 0 (tile rong)
 *   05 [edge  ] imm = 17 (0x11): vuot gioi han -> CSR giu 17, lenh dung tile la illegal
 *   06 [edge  ] imm = 1023 (0x3FF): uimm10 lon nhat (1023)
 *   07 [edge  ] imm = 15 (0xF): gia tri 15 (vuot gioi han)
 * Ghi chu     : CSR tile khong doc duoc tu CPU: sau lenh, msce32 acc0 / msae8 tr0 (probe) ghi so hang/cot
 *               dung theo CSR moi; gia tri > gioi han -> probe illegal, khong ghi gi.
 *               Trang thai dau moi case: M=2 N=3 K=5.
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

uint32_t ct_out[1121] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x29B0F976u, 0xF9D0EFA4u, 0x6EFB658Eu, 0x75BC04D3u, 0x3B859757u, 0xAF2BBD83u, 0xC8A8E869u, 0x1EEFA65Bu, 0xC557A053u, 0x2ACF2773u, 0xE5037093u, 0x8E3EF279u, 0x2581FC1Fu, 0x0648D996u, 0x9EFDC849u, 0x49541821u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0xC19F360Eu, 0xE621357Du, 0x4A2C2ADEu, 0x21C1FA2Du, 0xBFB3B5AEu, 0x1A0FC2FDu, 0x331F4AF7u, 0x7CFA8BB0u, 0x8809F081u, 0xE73C9208u, 0x2EA4FF3Au, 0x6F90D07Du, 0xAF863AECu, 0x06FBD0A0u, 0xAC49DC76u, 0xD8B92BABu};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xC4EDB793u, 0xD6DAD07Cu, 0x978F0434u, 0xB6E99E83u, 0x2BDD8899u, 0x87ADF6D8u, 0x63D21807u, 0xAECAC83Eu, 0x82BCE82Au, 0x8679E086u, 0x07C567A5u, 0xA60D194Eu, 0x6A96BFDEu, 0x76A8AFC1u, 0xFC99F775u, 0x711FE693u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x5DB22E8Au, 0x1D1DB73Du, 0xE51FC25Eu, 0xCBF4024Fu, 0xBDF55AC7u, 0x00C7C01Du, 0x67D3B982u, 0xA5FC28A6u, 0xD674A240u, 0x27D4A5AEu, 0xDB502D47u, 0xE4AAFCD3u, 0x978CD04Fu, 0x3D9A9857u, 0x8C94C37Du, 0x311892F1u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x071549F7u, 0x970CB91Du, 0x7C594735u, 0xC20ED3FEu, 0x72D7D6ABu, 0x9C8D04D7u, 0x7A7E08F3u, 0x63D0A4B2u, 0xE82795CBu, 0x56D58DD3u, 0x04EF444Du, 0x8A9CE8A3u, 0x95F3056Du, 0x751AC54Eu, 0x444F581Bu, 0x9E35E276u};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x5C8C1723u, 0x250AD00Fu, 0x0FDDEB7Eu, 0xDB0BF58Cu, 0xC244022Fu, 0xD8206D1Fu, 0xF3C3AC01u, 0x067535C6u, 0xC71C64E9u, 0xAA81B5F3u, 0x23DE2240u, 0x35C511E6u, 0x3E41DDA9u, 0x6579B6D3u, 0x9306404Fu, 0x06A2F7B4u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x3935BC0Au, 0xD1EFB4A1u, 0x31166F7Bu, 0xA21086DAu, 0xBE496557u, 0xFEC438AAu, 0x5D088616u, 0xE4F1BAEFu, 0xA42CCEA8u, 0x0A13C452u, 0x454845C7u, 0x3D846DA1u, 0x62580F79u, 0x3B09666Bu, 0x0680C31Cu, 0x676190D9u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x1381DBC0u, 0xE7D0830Du, 0xCD744ABCu, 0xD7EC23D4u, 0x2240961Au, 0xFE38657Fu, 0x59033C0Cu, 0xC9BCDA19u, 0x97FD5D47u, 0x1ECDC63Fu, 0x45EC6CC6u, 0x6423B8FFu, 0x7E6B44ECu, 0x54ECC015u, 0xA3D31E7Eu, 0x9CB0F2D7u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x4623BD1Au, 0x1FE1608Eu, 0x413EB133u, 0x4564ACF8u, 0x8C78BB55u, 0xCA50AFB8u, 0x81324B3Du, 0x24DCC1BFu, 0xEEBA77CDu, 0x689F36A1u, 0x1D9AAF08u, 0x1108B36Au, 0xA6DADC94u, 0xA758703Fu, 0xBE734C95u, 0x31596BFFu};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x13A9220Eu, 0x38DE1DFAu, 0x3FC56B31u, 0x6FFBF7E5u, 0x105A666Fu, 0x976CF1D7u, 0xADB8FC03u, 0x4E8AB2B2u, 0x180DF189u, 0xB94BD9A0u, 0x1D405D04u, 0xC9B6AEA7u, 0x156B6F94u, 0x2C670A1Cu, 0x98B4FADDu, 0x3035C0BEu};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x683491CBu, 0xE57FD234u, 0x026DE491u, 0xA7712599u, 0xF4F948B7u, 0x39A83C84u, 0xDD6F7AEFu, 0x97846AA0u, 0x014EEBFAu, 0xAB5D8870u, 0x051251EAu, 0x464DE7DDu, 0x3DED0C9Bu, 0x6695931Cu, 0x9E4A5E71u, 0x8E3F2E28u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x1BC5E40Au, 0x2952AD28u, 0x6BC9B2F5u, 0xF2C2F29Eu, 0x01268CD1u, 0x961FF572u, 0x8ACDC8FAu, 0x49C31FB4u, 0xF0B030B1u, 0x2641C6FAu, 0x95AA41BDu, 0x9607EF1Fu, 0xE7E0F2C9u, 0x022978A9u, 0x9E907235u, 0x7AC59740u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xDAAE1B5Fu, 0xB1CC2E0Bu, 0xB964C2E0u, 0x22DD4EF4u, 0x70F2C3F2u, 0x3B82EDD0u, 0x26BC72F2u, 0xFB9142B7u, 0xC91AE82Bu, 0xA991581Cu, 0x57B39EA0u, 0x8A5BD294u, 0x07619CECu, 0x356AAC61u, 0xE495D8E7u, 0x77F1D01Bu};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0xA6E1F319u, 0x16FF151Bu, 0x520495F2u, 0xC18F7130u, 0x6D1D8DD9u, 0x00C72974u, 0x2F26C888u, 0xE74B3E98u, 0xED8DEB54u, 0x1F2DC516u, 0x520616C9u, 0x7617311Du, 0x9CE6D619u, 0xCF0B6C2Au, 0xB559A09Cu, 0xC6E8E04Eu};

int main(void)
{
    /* ---- CASE 01 [normal] imm = 16 (0x10): gia tri lon nhat hop le ---- */
    ct_set(4, d0);  /* acc0 ngau nhien */
    ct_set(0, d1);  /* tr0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    ct_fill(&ct_out[1], 0xA5A5A5A5u, 16);
    ct_fill(&ct_out[17], 0xA5A5A5A5u, 16);
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 4u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - probe M x N */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 68u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - probe M x K */
    ct_dump(&ct_out[33]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] imm = 2 (0x2): gia tri 2 ---- */
    ct_set(4, d2);  /* acc0 ngau nhien */
    ct_set(0, d3);  /* tr0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 2 */
    ct_fill(&ct_out[161], 0xA5A5A5A5u, 16);
    ct_fill(&ct_out[177], 0xA5A5A5A5u, 16);
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 644u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - probe M x N */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 708u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - probe M x K */
    ct_dump(&ct_out[193]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] imm = 1 (0x1): gia tri 1 ---- */
    ct_set(4, d4);  /* acc0 ngau nhien */
    ct_set(0, d5);  /* tr0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    ct_fill(&ct_out[321], 0xA5A5A5A5u, 16);
    ct_fill(&ct_out[337], 0xA5A5A5A5u, 16);
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 1284u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - probe M x N */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 1348u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - probe M x K */
    ct_dump(&ct_out[353]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] imm = 0 (0x0): gia tri 0 (tile rong) ---- */
    ct_set(4, d6);  /* acc0 ngau nhien */
    ct_set(0, d7);  /* tr0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 0 */
    ct_fill(&ct_out[481], 0xA5A5A5A5u, 16);
    ct_fill(&ct_out[497], 0xA5A5A5A5u, 16);
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 1924u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - probe M x N */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 1988u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - probe M x K */
    ct_dump(&ct_out[513]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] imm = 17 (0x11): vuot gioi han -> CSR giu 17, lenh dung tile la illegal ---- */
    ct_set(4, d8);  /* acc0 ngau nhien */
    ct_set(0, d9);  /* tr0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 17 */
    ct_fill(&ct_out[641], 0xA5A5A5A5u, 16);
    ct_fill(&ct_out[657], 0xA5A5A5A5u, 16);
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 2564u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - probe M x N */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 2628u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - probe M x K */
    ct_dump(&ct_out[673]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] imm = 1023 (0x3FF): uimm10 lon nhat (1023) ---- */
    ct_set(4, d10);  /* acc0 ngau nhien */
    ct_set(0, d11);  /* tr0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x11ff802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1023 */
    ct_fill(&ct_out[801], 0xA5A5A5A5u, 16);
    ct_fill(&ct_out[817], 0xA5A5A5A5u, 16);
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 3204u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - probe M x N */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 3268u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - probe M x K */
    ct_dump(&ct_out[833]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] imm = 15 (0xF): gia tri 15 (vuot gioi han) ---- */
    ct_set(4, d12);  /* acc0 ngau nhien */
    ct_set(0, d13);  /* tr0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1007802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 15 */
    ct_fill(&ct_out[961], 0xA5A5A5A5u, 16);
    ct_fill(&ct_out[977], 0xA5A5A5A5u, 16);
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 3844u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - probe M x N */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 3908u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - probe M x K */
    ct_dump(&ct_out[993]);
    ct_out[0] = 7;

    return 0;
}
