/* =============================================================================
 * Test C lenh : msettileni
 * Nhom lenh   : Configuration
 * Cu phap     : msettileni uimm10
 * Ngu nghia   : mtilen = uimm10 (giu nguyen gia tri, khong clamp); lenh dung tile kiem tra gioi han
 *               CSR khac va thanh ghi ma tran khong doi
 * Danh sach case:
 *   01 [normal] imm = 4 (0x4): gia tri lon nhat hop le
 *   02 [normal] imm = 2 (0x2): gia tri 2
 *   03 [normal] imm = 1 (0x1): gia tri 1
 *   04 [edge  ] imm = 0 (0x0): gia tri 0 (tile rong)
 *   05 [edge  ] imm = 5 (0x5): vuot gioi han -> CSR giu 5, lenh dung tile la illegal
 *   06 [edge  ] imm = 1023 (0x3FF): uimm10 lon nhat (1023)
 *   07 [edge  ] imm = 7 (0x7): gia tri 7 (vuot gioi han)
 * Ghi chu     : CSR tile khong doc duoc tu CPU: sau lenh, msce32 acc0 / msae8 tr0 (probe) ghi so hang/cot
 *               dung theo CSR moi; gia tri > gioi han -> probe illegal, khong ghi gi.
 *               Trang thai dau moi case: M=2 N=3 K=5.
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

uint32_t ct_out[1121] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x4CA28434u, 0xA71D0692u, 0xEBB97AECu, 0xD62207C5u, 0x362E3F88u, 0x4E9577ACu, 0x5FDC92FDu, 0x8F5BAF64u, 0x6D1D5EACu, 0xDB6FBDBFu, 0x90CEB62Du, 0xBC221865u, 0x2B10CA21u, 0xE7CC7911u, 0xF76B617Du, 0x1604491Eu};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0xFA1ED59Fu, 0xD8F57A42u, 0x62DCE905u, 0x6B821063u, 0xFA15B0C7u, 0x016B15C6u, 0x5B2CA598u, 0xCA00CE14u, 0x7872BFF5u, 0x1CEBEBE8u, 0x42EA54BDu, 0x82DD16C6u, 0x828F8406u, 0x753134C6u, 0x1AD10A49u, 0x4BAED05Cu};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xECDA9475u, 0xF5D8B314u, 0x7DE79A71u, 0x376CA616u, 0xB7A59C18u, 0xC3EC1997u, 0x80977D25u, 0x06FA9257u, 0x317F4ABFu, 0xD29125B0u, 0xAA1D58E6u, 0x7F2DAE9Cu, 0xACCEA303u, 0x5079BD4Eu, 0xBAF92B26u, 0xC4CEA0FBu};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x6112020Fu, 0x83A017FBu, 0x7CB6C1C7u, 0x18A8400Eu, 0xC720850Cu, 0x1D4BE543u, 0xC534E164u, 0xA0064C87u, 0x69478926u, 0x6349EFB6u, 0x98488923u, 0xA5C8F245u, 0xBD75956Eu, 0x2D035413u, 0xE9C6B56Fu, 0x52D877E4u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0xBFFB4928u, 0x865E493Cu, 0x3F14CEEDu, 0x8F3B71A6u, 0xA9A094B1u, 0xA14FEFABu, 0x62021F9Cu, 0x420C0B7Eu, 0x7247A478u, 0x24AB5C76u, 0x9860252Bu, 0xEEC56C22u, 0xB436645Du, 0x6D624FA3u, 0x64624C2Eu, 0x0D60F9D7u};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x138E5F8Eu, 0x5319D385u, 0x0E0197B4u, 0x5E765736u, 0xB6D1A293u, 0x8A834AB9u, 0xF195DEB4u, 0xBFE84890u, 0x18E61B5Du, 0x3C12EE1Du, 0x25123991u, 0x60B39206u, 0x5B39685Au, 0x0568B8F2u, 0x2709DAC7u, 0x6FD44E1Cu};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0xE6A740DEu, 0xA23FDE7Eu, 0x74D44767u, 0x816BBA08u, 0x8C5391F0u, 0xDD7DFE83u, 0xFC128B25u, 0x5F3DE790u, 0x0DD4C5E0u, 0x47FF647Bu, 0xCABF5E87u, 0x3DDDC768u, 0x214CCA4Fu, 0xE2404564u, 0x6526FEBEu, 0x6F7CB417u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x08954D3Eu, 0xCBBA8583u, 0x3FABF722u, 0xC300BF4Cu, 0xD91D9703u, 0xD00D477Au, 0x19416227u, 0xF8EE9C8Bu, 0x5A278F0Au, 0x3E514D52u, 0x55B29C75u, 0x5B6D2765u, 0xD548B044u, 0x47880037u, 0x5D74DA12u, 0x983772CBu};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0xBD7D6668u, 0x08BF50DDu, 0x2F8B88A2u, 0x29D07DE5u, 0x740B3C14u, 0x4D14C741u, 0xB113A9EBu, 0xE515187Fu, 0x3E60B82Bu, 0x7BE7CFC7u, 0xCCD31630u, 0x996C01A1u, 0xEB4150E4u, 0x7CCE1E99u, 0xB02E66CEu, 0x80E2A8CDu};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0xE4217462u, 0x94231125u, 0x8C94F905u, 0x662D5C15u, 0xB8C69D01u, 0x156CB29Fu, 0x90DA6846u, 0x7F3B825Cu, 0xD74B467Bu, 0x0774037Du, 0x95E06C50u, 0x2CD4C694u, 0x07D22944u, 0x6ACF095Du, 0xACDCD8BBu, 0x1F640345u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x07489D00u, 0x80CD032Bu, 0x2229A77Bu, 0x6379C6FEu, 0xB2ADA776u, 0xFD3FB845u, 0xE3A0312Bu, 0x446A43F6u, 0x98EA087Cu, 0x8239D9AFu, 0xE1C20A4Cu, 0xF58AEF51u, 0x83C322D8u, 0xFCC2665Bu, 0x50FD887Cu, 0x970870DDu};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0xF40EEABFu, 0xC8EFCE22u, 0x23C688A6u, 0xD5DA016Du, 0x490FB83Bu, 0x0667B991u, 0xE7EEF7A4u, 0x9F4D9529u, 0xBE912AAFu, 0x31638E06u, 0xB9117E6Au, 0x47BEA431u, 0xFCBF1D73u, 0x2D700B7Cu, 0x1F3CA891u, 0xFAE3248Cu};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xF99C60A9u, 0x0F148333u, 0x1BFDCACCu, 0x6D55A2ADu, 0xA466BEA1u, 0x6C624766u, 0x93B60634u, 0x9DA1C97Au, 0x0C85F617u, 0xC5362B85u, 0x22A01A2Eu, 0x48A59E84u, 0x8DEECB79u, 0x2096D354u, 0x3B7803E6u, 0x73E12797u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x9923BBE0u, 0x73C777C9u, 0x33FD6E35u, 0x2FB9E644u, 0x64ECAB8Cu, 0x0497A56Eu, 0x5148B154u, 0x79AA4988u, 0x77FCF282u, 0x1877E7E0u, 0xF3063D3Au, 0x042005F7u, 0x07D1ACF2u, 0x8273CF7Eu, 0x882020F2u, 0xC6111E6Fu};

int main(void)
{
    /* ---- CASE 01 [normal] imm = 4 (0x4): gia tri lon nhat hop le ---- */
    ct_set(4, d0);  /* acc0 ngau nhien */
    ct_set(0, d1);  /* tr0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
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
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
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
      __asm__ volatile(".word 0x3000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 1 */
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
      __asm__ volatile(".word 0x3000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 0 */
    ct_fill(&ct_out[481], 0xA5A5A5A5u, 16);
    ct_fill(&ct_out[497], 0xA5A5A5A5u, 16);
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 1924u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - probe M x N */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 1988u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - probe M x K */
    ct_dump(&ct_out[513]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] imm = 5 (0x5): vuot gioi han -> CSR giu 5, lenh dung tile la illegal ---- */
    ct_set(4, d8);  /* acc0 ngau nhien */
    ct_set(0, d9);  /* tr0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 5 */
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
      __asm__ volatile(".word 0x31ff802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 1023 */
    ct_fill(&ct_out[801], 0xA5A5A5A5u, 16);
    ct_fill(&ct_out[817], 0xA5A5A5A5u, 16);
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 3204u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - probe M x N */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 3268u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - probe M x K */
    ct_dump(&ct_out[833]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] imm = 7 (0x7): gia tri 7 (vuot gioi han) ---- */
    ct_set(4, d12);  /* acc0 ngau nhien */
    ct_set(0, d13);  /* tr0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3003802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 7 */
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
