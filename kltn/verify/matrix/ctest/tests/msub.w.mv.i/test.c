/* =============================================================================
 * Test C lenh : msub.w.mv.i
 * Nhom lenh   : Element-wise integer (.w = 32-bit)
 * Cu phap     : msub.w.mv.i md, ms2, ms1[imm3]
 * Ngu nghia   : md[i][j] = ms1[imm3][j] - ms2[i][j] (32-bit, wrap; proposal: src1 - src2)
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x7C4685C6u, 0x01462253u, 0xACC6D018u, 0x0E9688B6u, 0x63F342BBu, 0x3E9E551Au, 0xE8841258u, 0x62C2B153u, 0xCEEFCFB7u, 0x1414BB1Du, 0xD21EFADFu, 0x1986598Cu, 0x96FAADDFu, 0x9B64CBC8u, 0xB2016621u, 0x81E77B77u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x86CBFA0Du, 0xEA3F871Du, 0xE0B3E133u, 0x51265B38u, 0xB467E767u, 0x98A63823u, 0x6A5BEDC3u, 0xF3BFAFC9u, 0x0564596Du, 0x3848E713u, 0xA9E7650Du, 0xE6210827u, 0xC5A10A48u, 0x1CB1034Bu, 0x2A0C1DF7u, 0xC917CF9Cu};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x1A72EC2Fu, 0x3309E5C8u, 0x740C4822u, 0x61EE0A39u, 0xAB1315C5u, 0x1CB6F911u, 0x760A62AAu, 0x1ADE489Eu, 0xCA7271AFu, 0xC970515Cu, 0x6FFB87A4u, 0xD9053A98u, 0x79D06208u, 0x5CC6B7AAu, 0xA02B105Bu, 0x6D196A34u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x0000000Au, 0x00000014u, 0x0000001Eu, 0x00000028u, 0xFFFFFFFBu, 0xFFFFFFF1u, 0x00000019u, 0x00000023u, 0x000003E8u, 0xFFFFF830u, 0x00000BB8u, 0xFFFFF060u, 0x00000007u, 0x00000000u, 0xFFFFFFFFu, 0x0001E240u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000001u, 0x00000002u, 0x00000003u, 0x00000004u, 0x00000005u, 0xFFFFFFFAu, 0x00000007u, 0xFFFFFFF8u, 0x00000064u, 0x000000C8u, 0xFFFFFED4u, 0x00000190u, 0xFFFFFFF9u, 0x00000009u, 0x00000001u, 0xFFF6040Fu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x1355142Bu, 0xFB75AD54u, 0x765A4F2Fu, 0xA0C444D8u, 0x7EA0A31Cu, 0xC30803C1u, 0x777E613Eu, 0xDD3CB5D5u, 0xBF3CA666u, 0x973D32FCu, 0x595B56F5u, 0x8E39A0FBu, 0xA1C7485Fu, 0x091480BAu, 0x7558E7ADu, 0xAC959F54u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0xBA540AD7u, 0x46C400CCu, 0xA901E3F3u, 0x8CC9A142u, 0x37A13C01u, 0xAF980BEEu, 0xF2428BD1u, 0x35291CC5u, 0x85148C71u, 0x4FB583B8u, 0x3D660B55u, 0x654FBE4Eu, 0x7EA7B911u, 0xD3E72A85u, 0xAD7F6200u, 0x0F277D2Cu};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x346035A3u, 0xC8F5E7DDu, 0x783227B6u, 0xB26DE86Fu, 0xCC72474Bu, 0x881404F6u, 0x079FA02Bu, 0x402396F9u, 0x6B07FA4Au, 0x2A8EB4ABu, 0xCD08ACD2u, 0xA6A441B2u, 0x2DA8F17Cu, 0x1F6BCD3Au, 0xF25AE7B0u, 0x726D1643u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xEE962114u, 0x5FD90EE3u, 0xEA13C4DCu, 0xA32C3623u, 0x36FDC412u, 0x22A7F25Bu, 0x1AC7F3D9u, 0x125ECF80u, 0x3DB97E3Du, 0x1DE20A4Du, 0xE8830B70u, 0xE3C50099u, 0x47A1144Du, 0x0DB59E3Bu, 0xD86DD4E4u, 0x09267F70u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x57C0A11Du, 0x65FE2099u, 0xFEE34750u, 0x546BFDB7u, 0x69D695B5u, 0x94ABD62Cu, 0xFE0EFD03u, 0x34592A73u, 0xD0F4D374u, 0x5915EA9Au, 0x9E0F637Bu, 0xC45B05ABu, 0x64D10EDCu, 0xC2BDC134u, 0x984AA93Fu, 0x1B623034u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x36CF5527u, 0x1B1DAB0Bu, 0x9870632Cu, 0x891AFE36u, 0x6BCC2846u, 0x8F2674B6u, 0xAC08799Fu, 0xD2BCF24Bu, 0x567A128Fu, 0x329AFBD9u, 0x3E5046DDu, 0x715234FCu, 0x8A72B9CDu, 0x42F1A6A9u, 0xEA3B5473u, 0x8E93EF4Eu};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xC86208F3u, 0xB7DA3BBEu, 0xA19282EBu, 0x1DCD8493u, 0xA185A521u, 0x3B047FDBu, 0x88433259u, 0x3026EA40u, 0xB2F1754Cu, 0xDCD8B4BDu, 0x68F8A20Bu, 0x5CDD6CECu, 0xD7E2EB65u, 0xEFBAD4B2u, 0x93C50EC3u, 0x2503903Au};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0xB8AFB2B1u, 0x624B299Cu, 0xFAE80AA4u, 0x1DE0F608u, 0xE363456Eu, 0xEEEC8035u, 0x196D5DB6u, 0x728C697Eu, 0x9292D249u, 0xBA29F3EAu, 0xDD284F07u, 0x7321227Fu, 0x60F68A04u, 0x525BBCD0u, 0xC7B285B1u, 0xA0F93F4Cu};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x3C74FD5Au, 0xCC5C1DD5u, 0xC97576E6u, 0xD2F0DBFCu, 0x48EC7D19u, 0x76A40184u, 0x6A85E4CAu, 0xDDF54B01u, 0xA1027C05u, 0x416BE666u, 0x8552D8FCu, 0xFFC5A738u, 0x55134E51u, 0xCC0E3961u, 0xE916BFF0u, 0xFCDBDB62u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0xA6956C6Du, 0x95AED167u, 0x8D93A3EBu, 0xD386D6E1u, 0xDEDA71F1u, 0x07FE2D08u, 0x31ADF8CEu, 0xDA7AFDA8u, 0x0771DDE4u, 0x28C93609u, 0x8A14EB25u, 0xA8EDA57Eu, 0xF0A72FAFu, 0x9CECEF77u, 0x864C5A7Au, 0x4513B221u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0xEFA2EA6Cu, 0x675CF5E3u, 0x395263D4u, 0x7686F6D6u, 0x5AB11E0Du, 0x058BDA91u, 0xEF79A41Du, 0x3D718113u, 0x1215ED73u, 0x55F5D0A1u, 0x4D038721u, 0xE42DC184u, 0x3C7B7C68u, 0x7F8B0788u, 0x9DA12BB1u, 0x88A4E150u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x43F457E2u, 0x051E7C2Bu, 0x6DEF4E46u, 0x8D5C818Du, 0x7AD82B8Eu, 0x59CDDB47u, 0x389076EBu, 0x77AE9EB1u, 0xBCD6D658u, 0x9BC1C16Fu, 0x61D986C0u, 0xA909BFCEu, 0x43593197u, 0xFF2DE30Fu, 0x4DB7320Bu, 0x5E1484D0u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x77ED2E29u, 0x144C4B30u, 0xC25C94F1u, 0x6CEC6F93u, 0x2C8D860Cu, 0x62C9EBDAu, 0x955A6D41u, 0x4DBF2C78u, 0x0590038Fu, 0xBF1E454Bu, 0x4837B242u, 0x30F18F73u, 0x578BD538u, 0xB9E0A22Eu, 0x11D7944Fu, 0x0BE9AD83u};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0x9E904BE4u, 0xAC3B5E76u, 0x983F7AA4u, 0x32265A52u, 0x14AD8302u, 0x3E5F6247u, 0x2FED170Fu, 0x284BC010u, 0x043AC05Fu, 0x0E66DF32u, 0x2EF19A34u, 0xD0D1B441u, 0xAA04B35Cu, 0x449EA324u, 0xB42D0EA4u, 0x239F4542u};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x40319DD9u, 0xAEECF305u, 0x4E7C6822u, 0x7732B7DAu, 0xFFC5130Bu, 0x4546727Eu, 0x1212F54Bu, 0x55B82D93u, 0xB5C38877u, 0x754932BEu, 0x33625C4Cu, 0x4DAA2429u, 0x11C91D8Bu, 0x1F712932u, 0x03B9BF73u, 0x6158FF53u};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0x4D4824D9u, 0x5C7E2C2Bu, 0xADD3B5C8u, 0xCF24DFC0u, 0x9D4AB066u, 0xA70F6228u, 0x91971650u, 0x298DB0BAu, 0x24558D51u, 0xA0E9FBC1u, 0x491CB68Bu, 0xBB27241Eu, 0x69D565FFu, 0x13771C78u, 0x623FD00Au, 0x1B83DA6Bu};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0x02DD23DCu, 0x7C9CF5BCu, 0xE9DD39E6u, 0x9B9A9961u, 0xD60DFE5Bu, 0x8580FC2Eu, 0xBBD09622u, 0x5B6627C1u, 0xBB20E1DDu, 0xECF2DC3Bu, 0xE86CCD45u, 0xE93A771Fu, 0x6F0B9E95u, 0x462F997Au, 0x65061058u, 0x57E10191u};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0xB0C44209u, 0x586CC622u, 0x43F4C440u, 0xD6BFF847u, 0x4902C096u, 0x43C179D8u, 0xD8D1B2B5u, 0x69B648FFu, 0xB00BA2D4u, 0x6CAC5D60u, 0x963EAA08u, 0x2966280Bu, 0xC470032Eu, 0xC3061A38u, 0x5D32AAC7u, 0x4FDBE184u};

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
      __asm__ volatile(".word 0x145b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msub.w.mv.i acc0, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x156a1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* msub.w.mv.i acc3, acc2, acc0[2] */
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
      __asm__ volatile(".word 0x15db1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* msub.w.mv.i acc3, acc1, acc2[3] */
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
      __asm__ volatile(".word 0x14db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msub.w.mv.i acc0, acc1, acc2[1] */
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
      __asm__ volatile(".word 0x15db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msub.w.mv.i acc0, acc1, acc2[3] */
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
      __asm__ volatile(".word 0x145b1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msub.w.mv.i acc1, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x14db1b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msub.w.mv.i acc2, acc1, acc2[1] */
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
      __asm__ volatile(".word 0x154b9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msub.w.mv.i acc1, acc0, acc3[2] */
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
      __asm__ volatile(".word 0x145b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msub.w.mv.i acc0, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x147a1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msub.w.mv.i acc1, acc3, acc0[0] */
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
      __asm__ volatile(".word 0x1453122b" :: "r"(a_), "r"(b_) : "memory"); }  /* msub.w.mv.i (s_size = d_size = 00)  [phai bi tu choi] */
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
      __asm__ volatile(".word 0x165b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msub.w.mv.i acc0, acc1, acc2[4] */
    ct_dump(&ct_out[1409]);
    ct_out[0] = 12;

    return 0;
}
