/* =============================================================================
 * Test C lenh : msettilen
 * Nhom lenh   : Configuration
 * Cu phap     : msettilen rs1
 * Ngu nghia   : mtilen = x[rs1] (giu nguyen gia tri, khong clamp); lenh dung tile kiem tra gioi han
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x339E01BDu, 0x1BD47F14u, 0x3AE5F1C4u, 0x15C6F5FFu, 0xC9E1FCDCu, 0xE6444552u, 0x6C5E7046u, 0x44F0649Cu, 0x2B6CD1FEu, 0x13E05B30u, 0xCFC02AACu, 0xB0FF1040u, 0xEA22BE21u, 0x5A45C9FEu, 0x928FC6C6u, 0x42CED78Cu};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0xFEB7D3FCu, 0x09A37409u, 0x6BE8B104u, 0xEA7221B8u, 0x79DED3BCu, 0xADF3CF20u, 0x5A108C91u, 0x62A6F5C9u, 0x87639B3Au, 0x15C433CBu, 0x1F686FCFu, 0x7CD60691u, 0x10E8C0B7u, 0x61C5677Fu, 0x7FC11AFFu, 0xF845A366u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x71418B3Du, 0xA536B286u, 0xACACD2EDu, 0xC1E1B5A2u, 0x872FDA0Eu, 0x608BE29Eu, 0x341FE893u, 0x68AB675Du, 0x7FA91AB6u, 0x4986DD04u, 0x35C5968Bu, 0xBA2C48F2u, 0x656BE4E4u, 0xA0AE9531u, 0x6DCE0C10u, 0x28DCD39Au};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0xBFBEF4D5u, 0xC61498A9u, 0x9A472A12u, 0xE29CDA68u, 0x03789075u, 0x1202B81Fu, 0xFE262975u, 0x153618F2u, 0x009A7329u, 0xD841B346u, 0x5C028D68u, 0xF2900E9Au, 0xFAE6BB10u, 0x99233EF4u, 0xC507276Au, 0x2D023BA1u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x7022CD51u, 0xB406431Fu, 0x36149F4Eu, 0x34E12A12u, 0xC4084DB6u, 0x8B78E814u, 0xFAB13AE3u, 0x4D841B8Eu, 0x447FD454u, 0x8A9BC75Au, 0x18DC6314u, 0x3DDCB407u, 0x0BECAB29u, 0xFD875862u, 0xEE3DAB9Du, 0xDA120A4Au};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x42BEEED7u, 0xF7E55DF4u, 0x4A13A420u, 0xC73D54ABu, 0xC53148C6u, 0x9284A971u, 0xC4C0C6FFu, 0x11B917DAu, 0x8BD1C95Cu, 0x685C1384u, 0xC71D9C60u, 0x8FF403FEu, 0xD9FFF1BEu, 0xF36A9416u, 0x9E75B9A4u, 0xAB63C534u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x17CBC36Eu, 0x4A3DFC9Eu, 0x3CE6ED25u, 0x28220125u, 0xBBD5CDE1u, 0xF36AE56Fu, 0x4F87233Eu, 0x446428B1u, 0x845E40A2u, 0x1C9CAF8Fu, 0x6D180344u, 0x87BAC11Fu, 0x99B1CA48u, 0xEE39AE39u, 0x5F15C8BDu, 0x8F1F72A7u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0xA4C0DDDDu, 0xBAD681EDu, 0x35AA0784u, 0xDD26476Bu, 0xC7BBC70Cu, 0xA387ED9Au, 0xBDF33961u, 0x010EF2D1u, 0x24B067E0u, 0xF7CEBC58u, 0xE5BAE200u, 0x97652F42u, 0xD2AD5E5Fu, 0x03776D01u, 0x6B75FD0Cu, 0x5D1A4077u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0xA880EA85u, 0x52491500u, 0x6529A8E8u, 0x13FBF16Du, 0x1B67A45Du, 0x02C35843u, 0xC389A846u, 0xE7327C37u, 0x91276603u, 0x5F65EE1Bu, 0x7833B632u, 0xCA946F9Fu, 0x1C0CB557u, 0x96E7F78Fu, 0xCF88DE03u, 0x6CB94875u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x39B50F94u, 0x1B93CBF3u, 0x12AF9636u, 0xF857B914u, 0x306AA4A5u, 0xB521BA0Eu, 0x715E54D1u, 0xD7813AE1u, 0x82B5DEB5u, 0x603228DDu, 0x556E8C73u, 0xCF538724u, 0x835FE2D0u, 0x276ACD40u, 0x1BDD198Bu, 0x22E1A557u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x313EC45Du, 0xBEA2FF37u, 0x920C71E9u, 0xE892CCDFu, 0x18F28594u, 0xC5B2DCE4u, 0xBEAEE0EDu, 0x90D00A3Bu, 0xADFFACC6u, 0xF5DB0671u, 0xA540BE67u, 0x1EE5CE33u, 0x52A7A931u, 0x8E10B089u, 0x38AB399Au, 0xB8732D78u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x6394606Cu, 0x4E648234u, 0x7E66256Au, 0xECCF3F2Bu, 0xB06128EDu, 0x06A81CC7u, 0x822B2FC0u, 0x10C6811Au, 0xC0E81C73u, 0x796FD54Eu, 0x363FB603u, 0xDC1B3626u, 0x98951C75u, 0x887AD447u, 0x0EDF2205u, 0x608DF11Eu};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x94681053u, 0xD116C71Au, 0xF130286Cu, 0xF2B80F65u, 0xBC3DA21Fu, 0x6296693Eu, 0xA44E9746u, 0x84576E76u, 0xCB791E41u, 0x4DBEEB0Au, 0xCF2A2BF8u, 0x3AECE960u, 0xDD2CC4F1u, 0x6A62E44Fu, 0xCCE05ED5u, 0x7A9B117Du};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x135ED819u, 0x7720BC8Cu, 0x3C740B8Bu, 0x5C2D3522u, 0x1B969B64u, 0x30A81721u, 0x40A8A933u, 0x0D9E02FAu, 0x7ECDE054u, 0xF4E98A5Du, 0x8BD8F88Eu, 0xC54D24E8u, 0xCF69B0A2u, 0x1CF96571u, 0xB0D2261Cu, 0x9A13B216u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x723B2483u, 0x83FDE400u, 0x29154439u, 0x83983B0Au, 0xDD1FCB5Du, 0xDA15B786u, 0x52348AF9u, 0xF532C13Au, 0xA8A73970u, 0x2BAB98B5u, 0xE0472D58u, 0x75C1316Au, 0xC11DA4ECu, 0xA62ED1B1u, 0x4AFCBE03u, 0x60015102u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x605FFBE0u, 0x02826A35u, 0x57FDFC16u, 0x8965A299u, 0x3D84937Fu, 0x539BB17Cu, 0x71F4CF46u, 0x4F8575F5u, 0x5B0443BCu, 0x367F33E6u, 0x116AB895u, 0xE2B0B9B2u, 0x3E1ECF74u, 0x1213EEE6u, 0xF0E1FA71u, 0x1A4E5BB9u};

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
      __asm__ volatile(".word 0x3202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilen t0 - t0 = 0x00000003 */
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
      __asm__ volatile(".word 0x3202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilen t0 - t0 = 0x00000004 */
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
      __asm__ volatile(".word 0x3202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilen t0 - t0 = 0x00000001 */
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
      __asm__ volatile(".word 0x3202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilen t0 - t0 = 0x00000000 */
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
      __asm__ volatile(".word 0x3202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilen t0 - t0 = 0x00000005 */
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
      __asm__ volatile(".word 0x3202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilen t0 - t0 = 0xFFFFFFFF */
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
      __asm__ volatile(".word 0x3202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilen t0 - t0 = 0x80000000 */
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
      __asm__ volatile(".word 0x3202802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilen t0 - t0 = 0x00010002 */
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
