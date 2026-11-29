/* =============================================================================
 * Test C lenh : msettilemi
 * Nhom lenh   : Configuration
 * Cu phap     : msettilemi uimm10
 * Ngu nghia   : mtilem = uimm10 (giu nguyen gia tri, khong clamp); lenh dung tile kiem tra gioi han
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0xEA109850u, 0xE8040BE4u, 0x538430BEu, 0x56198155u, 0x3B59AB46u, 0xDD22F07Fu, 0xCB533076u, 0x287D4D85u, 0xF4DC90F7u, 0x2D006204u, 0xAC0D77DEu, 0x95680DD4u, 0xC0A939C8u, 0x14094BABu, 0xC2765AACu, 0x2AB766C7u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x82FAE57Bu, 0x6B69E544u, 0x061C722Eu, 0x42713261u, 0xAEF47F1Fu, 0xF18432B8u, 0x97BD8399u, 0x2325F7F5u, 0x0C73DECCu, 0x6CE1FD42u, 0x0E4F6B2Bu, 0x23636CB8u, 0x27775B79u, 0xECE07D14u, 0x3FE13670u, 0x9D20B086u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x3DA0EFFFu, 0x57C6A2C1u, 0x06C90766u, 0x8FC4B829u, 0x67F00CBBu, 0x53FF55EBu, 0xCAE54C2Eu, 0xF5FD6290u, 0x16F2AE4Eu, 0xD709053Au, 0xC979AD9Du, 0xD6C65924u, 0x2F5ACC22u, 0xA61A2A7Bu, 0x8F187192u, 0xA0CACF9Du};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x7F268733u, 0xC65D4E7Bu, 0x48ADC12Eu, 0x706B0205u, 0xE7A7C4F2u, 0x0451E807u, 0x35578A65u, 0x4672A87Cu, 0x7E0DFDDEu, 0xB0182786u, 0x968964E8u, 0xB81407BAu, 0x1EC0D46Eu, 0xAA536E0Bu, 0x3AD7D13Du, 0x8F77B0DBu};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x0443A7BCu, 0x713D462Fu, 0x83B5DDF1u, 0x9BAB9011u, 0x535B7F13u, 0x4577C2B7u, 0xBFB831A2u, 0xC0C4FC3Eu, 0x7BDAFCFAu, 0xB4D0B066u, 0x6C4627A5u, 0x9E8FD643u, 0x54C32363u, 0xFC570B10u, 0xB6C3EBD0u, 0x77E9E133u};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0xA2920520u, 0xDED23E46u, 0x3E1C1B2Eu, 0xA875695Bu, 0xC6B25096u, 0x5B61AAAFu, 0xCF4EC58Bu, 0xFBD08315u, 0x5595858Cu, 0xCD0E95E4u, 0x3291225Cu, 0xF481E9F8u, 0xD4CB3970u, 0x1B23231Cu, 0x40F22ED2u, 0x8837F6D3u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0xE66335A9u, 0x06E3C109u, 0x32754F61u, 0x90AF92E3u, 0x30F5A336u, 0x456E353Fu, 0x5EFBF712u, 0x4AFCD65Au, 0xC50878BFu, 0xCDEDBCE8u, 0x74C1721Au, 0x9AF6DF58u, 0x2FF51D7Bu, 0x4D7CA87Cu, 0xA9B2AD39u, 0x3F769537u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0xC09B4285u, 0x22A6541Eu, 0xEB28AD42u, 0x229A5DB9u, 0x43C75F81u, 0x629E9B0Bu, 0xEAD92A68u, 0x1A6B1F17u, 0xC92365F2u, 0x498F130Eu, 0x063A8F4Fu, 0x1D5C98BEu, 0x47E1BEC7u, 0xA7A2A83Bu, 0xE87FA642u, 0x612A7529u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x22206BB8u, 0xC0D56FA5u, 0x44C17A15u, 0xB595FC9Bu, 0x2BB14C2Fu, 0x913D0CDBu, 0x74DB6942u, 0x25EFB809u, 0xDBC7A36Bu, 0x8FE8C0AFu, 0xC04FB0EEu, 0x0BF83362u, 0x378A549Au, 0xE04E9AD0u, 0xDD99C6B8u, 0xB63276D0u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x0A51416Du, 0x7EE0AC9Eu, 0x28C6A8F9u, 0x7BDCD024u, 0x01B94B29u, 0x4A5173B9u, 0x2C60918Au, 0x08F12C7Au, 0x37A40DE6u, 0x5BC79499u, 0x08FB9683u, 0x2BB89740u, 0x63FFC014u, 0xB34E3438u, 0x954A909Du, 0xE25D823Eu};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x6D7AEEB8u, 0x3570AAAAu, 0x5B88FB2Au, 0xA20758F6u, 0x533F6469u, 0x1BC64FCCu, 0x24773AD1u, 0x2ED41F15u, 0x7A8F0787u, 0xFEA23507u, 0x3654955Bu, 0x661579FFu, 0x071E7DBDu, 0x0C509572u, 0x27A9A75Cu, 0x454C4A82u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x6DF6E96Du, 0xCED022D2u, 0xB43386F5u, 0x81F65304u, 0x4CFD2901u, 0x1A87CE56u, 0x484CFFA5u, 0x5E89EEA3u, 0xA0F616F9u, 0x16724623u, 0x7E6C9D8Eu, 0x1058D610u, 0x91C53B4Cu, 0x0703D52Eu, 0xE30C0637u, 0xDA887B21u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x38919230u, 0x648779BDu, 0xF57CA01Bu, 0x81FC6AD7u, 0x164467E2u, 0x87303860u, 0xEADD6737u, 0xE6DC02D8u, 0x75176E66u, 0x8FC82F52u, 0x40788F71u, 0x951D73F2u, 0x0BBC850Au, 0xDE63C105u, 0x2D5FE758u, 0x1841D685u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x522E0CAAu, 0xBA04E7FEu, 0x5E5F6F09u, 0x55E2E152u, 0x9505DC10u, 0xC96790E2u, 0x9FB313BEu, 0x3F1C7D2Au, 0xC23244C5u, 0x120356A4u, 0xE2A042E8u, 0x28988AD0u, 0x0D1713D7u, 0x8AA584A7u, 0x78541875u, 0xC28CFF8Bu};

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
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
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
      __asm__ volatile(".word 0x2001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 2 */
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
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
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
      __asm__ volatile(".word 0x2000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 0 */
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
      __asm__ volatile(".word 0x2002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 5 */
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
      __asm__ volatile(".word 0x21ff802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1023 */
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
      __asm__ volatile(".word 0x2003802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 7 */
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
