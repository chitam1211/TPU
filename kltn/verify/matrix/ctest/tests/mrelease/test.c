/* =============================================================================
 * Test C lenh : mrelease
 * Nhom lenh   : Configuration
 * Cu phap     : mrelease
 * Ngu nghia   : bao du lieu thanh ghi ma tran co the bo (mstatus.MS = initial)
 *               RTL chua co mstatus.MS -> lenh phai hoan thanh, khong doi CSR tile / thanh ghi ma tran
 * Danh sach case:
 *   01 [normal] ngay sau reset (CSR = 0, thanh ghi = 0): probe khong ghi gi
 *   02 [normal] sau khi nap du lieu va cau hinh M=3 N=2 K=7: khong gi thay doi
 *   03 [edge  ] 2 lenh mrelease lien tiep
 *   04 [edge  ] mrelease voi t0 = t1 = 0xFFFFFFFF (lenh khong doc rs1)
 * Ghi chu     : CSR tile kiem tra gian tiep bang probe msce32 / msae8 (xem test msettile*).
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

uint32_t ct_out[641] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0xDDDEF54Bu, 0x4A2A8884u, 0xDC4FE673u, 0xAF36C08Cu, 0x2278A2EAu, 0xB0D2E228u, 0x622ED06Fu, 0xC248ABE6u, 0x650FD531u, 0xC046F93Bu, 0xD0464F99u, 0x127ECF3Du, 0xDA5E2A65u, 0x2C889C71u, 0x6700006Eu, 0x64ACEB71u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x9A35C66Cu, 0xBC0A2937u, 0x916096BEu, 0xEE1A055Cu, 0xD28423A7u, 0xB6CF2205u, 0x2CFD1936u, 0x2A9DA904u, 0xA7EB69BBu, 0x30ECC8C0u, 0x40564124u, 0xEA2486EAu, 0x77840B4Fu, 0x51D9F7D8u, 0x01FAC112u, 0x840B0922u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x898ABEE1u, 0x37C259B2u, 0x4CDCA032u, 0xF3E0FE45u, 0xDB814914u, 0x83D46549u, 0x6C7CD2D9u, 0x55644236u, 0xCE596C75u, 0x4BB7F78Cu, 0xAA5EFC6Bu, 0x655B056Cu, 0x4F8A4285u, 0x143D317Du, 0x3B558090u, 0x12B869ABu};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0xB11512A6u, 0x7ECE8CAEu, 0xF1161681u, 0xBEB73A22u, 0xADDFF3FFu, 0xA4CBBD75u, 0x7F3512E4u, 0xEBB7C2D3u, 0x3FA4E756u, 0x1D62BD77u, 0x089A8754u, 0x848AD085u, 0xF2B404B8u, 0xBD5ACB6Du, 0x89FC748Bu, 0xEAAEE34Au};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0xB400EFB9u, 0xDBDC8207u, 0x2C7EC415u, 0x9C879EBEu, 0x84BEEEC0u, 0x3E986053u, 0x27E19D2Eu, 0x3904E7ACu, 0xC6DAC5C6u, 0x76C0CFE6u, 0xB7CB8571u, 0x21A00A17u, 0x5A20BD18u, 0x5B5BEE34u, 0x02726189u, 0x2C6A432Bu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x58CB97E6u, 0x1927501Cu, 0x7EA707AFu, 0xE0EB7719u, 0x35F7CA78u, 0xA77FD3EFu, 0xDDF02DFDu, 0xED76997Bu, 0x43EAED25u, 0xED53DB3Fu, 0xC31EA84Du, 0x8F98D1D6u, 0xCA95E480u, 0x4249AD30u, 0x13FE9F52u, 0xA9B00931u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x41C4413Cu, 0xC02071C9u, 0xFD9FF568u, 0x64DAF64Eu, 0x4CA65072u, 0x07C83118u, 0x57A24651u, 0x333A2E0Au, 0xB3805724u, 0x7991D3E2u, 0x67B48A34u, 0x33126258u, 0xBF977519u, 0x96FCE87Eu, 0x44F2C0C2u, 0x78150486u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0xA6BA2788u, 0xD5882A7Au, 0x6C2AB34Au, 0x242483F1u, 0x415C9641u, 0xC59E0822u, 0x63B5DB1Du, 0xF423A076u, 0xE5E4A611u, 0xF800436Cu, 0xB57029F4u, 0xC4E0521Fu, 0x5A83AB00u, 0x6977A50Fu, 0x521DDF49u, 0xCA5E5B67u};

int main(void)
{
    /* ---- CASE 01 [normal] ngay sau reset (CSR = 0, thanh ghi = 0): probe khong ghi gi ---- */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x0000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* mrelease */
    ct_fill(&ct_out[1], 0xA5A5A5A5u, 16);
    ct_fill(&ct_out[17], 0xA5A5A5A5u, 16);
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 4u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - probe M x N */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 68u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - probe M x K */
    ct_dump(&ct_out[33]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] sau khi nap du lieu va cau hinh M=3 N=2 K=7: khong gi thay doi ---- */
    ct_set(0, d0);  /* tr0 ngau nhien */
    ct_set(1, d1);  /* tr1 ngau nhien */
    ct_set(2, d2);  /* tr2 ngau nhien */
    ct_set(3, d3);  /* tr3 ngau nhien */
    ct_set(4, d4);  /* acc0 ngau nhien */
    ct_set(5, d5);  /* acc1 ngau nhien */
    ct_set(6, d6);  /* acc2 ngau nhien */
    ct_set(7, d7);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1003802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 7 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x0000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* mrelease */
    ct_fill(&ct_out[161], 0xA5A5A5A5u, 16);
    ct_fill(&ct_out[177], 0xA5A5A5A5u, 16);
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 644u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - probe M x N */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 708u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - probe M x K */
    ct_dump(&ct_out[193]);
    ct_out[0] = 2;

    /* ---- CASE 03 [edge] 2 lenh mrelease lien tiep ---- */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1003802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 7 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x0000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* mrelease */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x0000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* mrelease */
    ct_fill(&ct_out[321], 0xA5A5A5A5u, 16);
    ct_fill(&ct_out[337], 0xA5A5A5A5u, 16);
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 1284u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - probe M x N */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 1348u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - probe M x K */
    ct_dump(&ct_out[353]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] mrelease voi t0 = t1 = 0xFFFFFFFF (lenh khong doc rs1) ---- */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1003802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 7 */
    { register uint32_t a_ asm("t0") = 0xFFFFFFFFu; register uint32_t b_ asm("t1") = 0xFFFFFFFFu;
      __asm__ volatile(".word 0x0000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* mrelease */
    ct_fill(&ct_out[481], 0xA5A5A5A5u, 16);
    ct_fill(&ct_out[497], 0xA5A5A5A5u, 16);
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 1924u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - probe M x N */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 1988u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - probe M x K */
    ct_dump(&ct_out[513]);
    ct_out[0] = 4;

    return 0;
}
