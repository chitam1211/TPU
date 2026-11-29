/* =============================================================================
 * Test C lenh : msettilek
 * Nhom lenh   : Configuration
 * Cu phap     : msettilek rs1
 * Ngu nghia   : mtilek = x[rs1] (giu nguyen gia tri, khong clamp); lenh dung tile kiem tra gioi han
 *               CSR khac va thanh ghi ma tran khong doi
 * Danh sach case:
 *   01 [normal] rs1 = 3 (0x3): gia tri hop le
 *   02 [normal] rs1 = 16 (0x10): gia tri lon nhat hop le
 *   03 [normal] rs1 = 1 (0x1): gia tri 1
 *   04 [edge  ] rs1 = 0 (0x0): gia tri 0 (tile rong)
 *   05 [edge  ] rs1 = 17 (0x11): vuot gioi han -> CSR giu 17, lenh dung tile la illegal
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0xB699ABECu, 0xF18CBD04u, 0xE56449C7u, 0x48696FAFu, 0x20021CF7u, 0x984E4BE5u, 0xFDBE0F76u, 0x1B0E57D1u, 0x186C104Bu, 0x48170A32u, 0xBDAA6A86u, 0xFBD758D0u, 0x0B7F7702u, 0xBE71DD48u, 0x4913846Bu, 0x3A0F0183u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0xFF24B611u, 0x1A6E5757u, 0x8C104C87u, 0x3CF91F2Bu, 0x5D0BB654u, 0x6571344Eu, 0x7A38EB82u, 0xCF8FC501u, 0x6CD2F170u, 0x5C20A79Eu, 0xEFE9D571u, 0xE9713B92u, 0x479D2731u, 0x0F1273C3u, 0x41DFF86Cu, 0xE2371BCBu};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x5B936A15u, 0xB9CF0C14u, 0xA5BF29D8u, 0x4DEA180Au, 0xFA89CEADu, 0xDA615E1Bu, 0xA05CE4E2u, 0x9C32444Du, 0x2023A5EFu, 0xFA6D2CBCu, 0xAFDAD87Cu, 0xDDDF7550u, 0x22E548F5u, 0x1C13F956u, 0x479F96B0u, 0x672B49B0u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x92867863u, 0xA643BDC8u, 0x2A389566u, 0xBA1DAD6Bu, 0x07BD1251u, 0xBBB93021u, 0x726EEB1Cu, 0xE05D64A1u, 0x88760281u, 0x2DF7B80Au, 0x468530ADu, 0x5F655409u, 0x459E4718u, 0x6C60089Au, 0x964A8F2Au, 0x564924CAu};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0xE94298B9u, 0xB5F17AEAu, 0xA70DC988u, 0xAFB4D20Fu, 0x93B5F9D4u, 0xDBE25D3Du, 0x437F465Fu, 0xD06BFF91u, 0xC0438974u, 0x2B10AE79u, 0xA837CA99u, 0xE3EFC67Fu, 0xCD4D1F1Cu, 0x5F294C14u, 0x526482B6u, 0x19374621u};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0xAE891CEFu, 0x1CE91D78u, 0xD0C519E0u, 0x83511FCFu, 0x6851A575u, 0x77758808u, 0xAFE7D730u, 0x3A1926AAu, 0x9118D008u, 0xE6E6932Cu, 0x4A956888u, 0xD721AB2Au, 0x59F73035u, 0xFB7588E5u, 0x83430166u, 0xBD3BA863u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x04A92FA1u, 0xD8C70E4Au, 0x9325C143u, 0x738B43B8u, 0x5D85AE9Bu, 0xA3FD7DB8u, 0x65C1990Eu, 0xFB764700u, 0xE49D2433u, 0x34887E93u, 0x67B46F3Fu, 0xBF5BA92Bu, 0x4BB0D267u, 0xAD603AA3u, 0x8A6E5FF2u, 0x940B8052u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x4A17C67Fu, 0xA4D7E906u, 0xA18389A2u, 0x0B6FCD7Au, 0x462B7F3Eu, 0x001416D9u, 0x004823C3u, 0x16E23676u, 0x8F5461F0u, 0xAB8F3A07u, 0xD99489C6u, 0xDE4738F4u, 0x6971442Eu, 0xBAA0ABE3u, 0xC9565396u, 0x3ABBE9AAu};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x8CE65CDCu, 0x8E32645Bu, 0x49FC4246u, 0x567C7725u, 0xDD01255Bu, 0x801E481Eu, 0xA6BF5DCCu, 0xA2B15587u, 0x1C0BA513u, 0xB0FEF519u, 0xDB776980u, 0x24CAAE37u, 0xD9ADF7A1u, 0x9769C443u, 0x098F94AAu, 0x97C6388Bu};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x0B3CCA81u, 0x8A3FF598u, 0xC5ADF1F7u, 0x69C289CDu, 0x8BAAB678u, 0xF602C139u, 0xB3B2E47Bu, 0x725CD37Cu, 0x488131FCu, 0x7C4D093Fu, 0x76D379D2u, 0x8F696586u, 0x59B01A0Eu, 0xB8BEC18Du, 0xAE0A0F5Au, 0xCF78B34Au};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x18C25BF5u, 0x428FA974u, 0xA8FF20FDu, 0x39694DAAu, 0x8A10014Du, 0xF208A438u, 0x317579C7u, 0x19BBF696u, 0x80201B37u, 0xA19AEB8Bu, 0x4BF3B808u, 0x109BC427u, 0x003CD4AEu, 0x60AE8B73u, 0x9EF1284Bu, 0xA82ADB20u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x5EF3A89Bu, 0x97C34808u, 0x6E75446Fu, 0xA26AACFCu, 0x3A368D35u, 0xDC56AE4Du, 0x7757024Fu, 0xF8EE7BC5u, 0x2999F938u, 0x0D8BDAC3u, 0xEFACD270u, 0x3DC9F112u, 0x7C61523Fu, 0xFF2809E1u, 0xBD0FC678u, 0x3BC11738u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xA3C34EDCu, 0x9A5A8FA3u, 0x63125B8Cu, 0x418EB70Du, 0x4D512B2Fu, 0xCD5B77A9u, 0x36787F43u, 0x2DE6140Bu, 0xB83A1404u, 0xB59962EAu, 0x80CCACEAu, 0x860D348Fu, 0x88B6E26Bu, 0x92B10070u, 0x08A02FDDu, 0x82990090u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x3B5E3BD9u, 0x634EC894u, 0x97636E55u, 0x7D00B694u, 0xAD1C083Fu, 0x74A3AEEDu, 0xBBCCA083u, 0x39F9CDD7u, 0xD77B6AF9u, 0xB3B0E0AEu, 0x03F93FCBu, 0x78A6DC18u, 0x925E887Fu, 0x66C7CCDEu, 0x1243D93Cu, 0x958582DCu};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x1DFD7D62u, 0xCEA08313u, 0x0A25690Fu, 0xD37A00DDu, 0x5C95383Bu, 0xAA5940CAu, 0xCFBE612Eu, 0x813AD5EDu, 0x84F7017Au, 0x0F275A0Fu, 0xE19E07A5u, 0x7770D06Cu, 0x3CBCF672u, 0x010BA332u, 0xFC3989B0u, 0xC2EC7EEAu};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x48E0E527u, 0xD6DA3068u, 0x31A506A9u, 0x29E2E9F1u, 0x933609CAu, 0xA28E675Cu, 0x5D3CAA49u, 0x8AEE2DC6u, 0x9319C91Fu, 0x2EC66B50u, 0xD04FCF4Eu, 0x414DED3Eu, 0x694E0BA0u, 0x837FE567u, 0x9BB4CF88u, 0x78CDDFEAu};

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
      __asm__ volatile(".word 0x1202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilek t0 - t0 = 0x00000003 */
    ct_fill(&ct_out[1], 0xA5A5A5A5u, 16);
    ct_fill(&ct_out[17], 0xA5A5A5A5u, 16);
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 4u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - probe M x N */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 68u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - probe M x K */
    ct_dump(&ct_out[33]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] rs1 = 16 (0x10): gia tri lon nhat hop le ---- */
    ct_set(4, d2);  /* acc0 ngau nhien */
    ct_set(0, d3);  /* tr0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = 0x00000010u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilek t0 - t0 = 0x00000010 */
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
      __asm__ volatile(".word 0x1202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilek t0 - t0 = 0x00000001 */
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
      __asm__ volatile(".word 0x1202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilek t0 - t0 = 0x00000000 */
    ct_fill(&ct_out[481], 0xA5A5A5A5u, 16);
    ct_fill(&ct_out[497], 0xA5A5A5A5u, 16);
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 1924u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - probe M x N */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 1988u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - probe M x K */
    ct_dump(&ct_out[513]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] rs1 = 17 (0x11): vuot gioi han -> CSR giu 17, lenh dung tile la illegal ---- */
    ct_set(4, d8);  /* acc0 ngau nhien */
    ct_set(0, d9);  /* tr0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = 0x00000011u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilek t0 - t0 = 0x00000011 */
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
      __asm__ volatile(".word 0x1202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilek t0 - t0 = 0xFFFFFFFF */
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
      __asm__ volatile(".word 0x1202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilek t0 - t0 = 0x80000000 */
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
      __asm__ volatile(".word 0x1202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilek t0 - t0 = 0x00010002 */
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
