/* =============================================================================
 * Test C lenh : mmul.w.mv.i
 * Nhom lenh   : Element-wise integer (.w = 32-bit)
 * Cu phap     : mmul.w.mv.i md, ms2, ms1[imm3]
 * Ngu nghia   : md[i][j] = low32(ms2[i][j] * ms1[imm3][j])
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0xE02068FCu, 0xFF5402BBu, 0xACCB8E97u, 0x82677D68u, 0x250A86C1u, 0xE3F03652u, 0x2E7EB382u, 0x72726977u, 0x29D07859u, 0x5F263071u, 0x6CBB285Bu, 0x8A76E8A9u, 0xBB1D1DC0u, 0x248EAB41u, 0xBF78301Au, 0x65319CAAu};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x61F8B758u, 0x279BF8E7u, 0xE4C26808u, 0x3C3CEB10u, 0x3E8EFBE7u, 0x2C87CC0Cu, 0xC84FD3D2u, 0x8E02B440u, 0x901CD586u, 0xED862D5Du, 0x6F8B8AE0u, 0xEF27F609u, 0x2C67D153u, 0x90AAE7E5u, 0xFF375883u, 0xDE110150u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x93E01F62u, 0x98E1DEC2u, 0x6FEE6B89u, 0xD7561238u, 0x966CE390u, 0x16601CACu, 0xE1319282u, 0xD7EBCE61u, 0x87E1DE30u, 0x66D6F81Eu, 0x3C9BAFEFu, 0x046EFAE8u, 0x852D7A4Cu, 0x55689DC1u, 0x448F7AA7u, 0x2A777A08u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x0000000Au, 0x00000014u, 0x0000001Eu, 0x00000028u, 0xFFFFFFFBu, 0xFFFFFFF1u, 0x00000019u, 0x00000023u, 0x000003E8u, 0xFFFFF830u, 0x00000BB8u, 0xFFFFF060u, 0x00000007u, 0x00000000u, 0xFFFFFFFFu, 0x0001E240u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000001u, 0x00000002u, 0x00000003u, 0x00000004u, 0x00000005u, 0xFFFFFFFAu, 0x00000007u, 0xFFFFFFF8u, 0x00000064u, 0x000000C8u, 0xFFFFFED4u, 0x00000190u, 0xFFFFFFF9u, 0x00000009u, 0x00000001u, 0xFFF6040Fu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0xE76B4119u, 0xDC09A47Eu, 0x6EFFBE6Eu, 0xE8B4F474u, 0x5266A151u, 0xD5EE2085u, 0x928077AFu, 0x355586A3u, 0xAA25E87Cu, 0x21C0D119u, 0x95D2CE56u, 0xFF3C48DCu, 0xAEF3C798u, 0xAE276DA1u, 0x2A355A9Du, 0x5DEB84E6u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0xCB4AD2CBu, 0xE2964763u, 0x6EB65EDEu, 0x8837E441u, 0x7FBF73F2u, 0x708EE2EEu, 0x00D2B417u, 0x4E06913Bu, 0x7F2EB94Bu, 0x66EC8C7Fu, 0x89292E50u, 0xA7ADC1D0u, 0x8FDA71E4u, 0x772323F4u, 0xFC92EAC5u, 0x89042C93u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x03AA5D59u, 0x7A66E858u, 0x8E5F3A44u, 0xDD3F3C5Cu, 0x329A8DF3u, 0xEAA16C9Cu, 0x8BFF381Du, 0x4EBEEA09u, 0x91751A4Eu, 0xAC56F95Cu, 0x479679F8u, 0x8737FEDDu, 0x82BB7A5Fu, 0x0E3C70D7u, 0x55288FCBu, 0x77F098F7u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xF3C16AC7u, 0x55C2CF7Au, 0xAF8BAB37u, 0x6D070794u, 0x53A59FE5u, 0xCB59503Cu, 0x4087596Bu, 0x5AF68A22u, 0xF48621E6u, 0x33C84BACu, 0xAD143DD9u, 0xC931CABBu, 0xDA6D3555u, 0xF80080BEu, 0x33FFA1B3u, 0x61DAB5E4u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x02AD7577u, 0x709EE31Eu, 0xFFDEEBD2u, 0x39918F6Du, 0xA5E9639Fu, 0xEAE788FDu, 0xB6D09B46u, 0x59D23E8Bu, 0x66772FD4u, 0x8ED56C9Fu, 0x97D9080Du, 0xC3754CA2u, 0x2A78EF2Au, 0xF2A91A9Du, 0xE4F420E9u, 0x3647E1C9u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x8CE290B4u, 0x0648875Fu, 0xEF591AD2u, 0xB4FD2B5Eu, 0x5EC18629u, 0x4864AA91u, 0x0EE0D1DDu, 0x4EEF1EA7u, 0x57BC4702u, 0x67BE206Bu, 0x76759356u, 0xB9984C07u, 0xB8F5167Bu, 0xD9B44D25u, 0x6EEE6841u, 0x619A895Cu};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x8F999F5Fu, 0xEEAA950Cu, 0x47A9F6DFu, 0x6D52C90Au, 0x3DDAAE63u, 0x05C5D457u, 0x63824319u, 0x5B9CE1A1u, 0x58E5ACBBu, 0xF762E60Du, 0xA86DF927u, 0x7B4A308Fu, 0x60593CD8u, 0x1A5DEA88u, 0xF0577D27u, 0xB93AEAECu};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x4A342296u, 0x5D7DAF79u, 0xDB5E183Eu, 0xA162651Au, 0x5221D25Fu, 0x53380509u, 0x27AD6594u, 0x0947455Fu, 0x3AA13DA6u, 0x1D1A0742u, 0x04F23DDFu, 0xBD369090u, 0xB16B43F6u, 0xE0484EDFu, 0x252D3172u, 0x603F0146u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x7C5E5C95u, 0xAE9E0F38u, 0x26DFAE3Eu, 0xCFF9AF3Fu, 0xBEEF4B51u, 0x58128C17u, 0x3657EF3Au, 0xB87F6945u, 0x21E9C2B4u, 0x47BCC8CFu, 0x0B8FC76Eu, 0x0982F75Fu, 0x6F9E6948u, 0x51579CDCu, 0xFB17B1B3u, 0xD74F9E8Fu};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x952FA9CDu, 0x9AB11D61u, 0x36BF7AD5u, 0xFA412000u, 0x6AEFFC43u, 0x60533E6Eu, 0xE9FA1F42u, 0xEFC6072Bu, 0x432B21D8u, 0x3E071329u, 0x34B6F1EFu, 0xB75243CBu, 0x063533C6u, 0xE52F976Cu, 0x0C1C140Cu, 0x6E3D08E5u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x4DB70826u, 0x90E3E2D6u, 0x43748C21u, 0xB7E17B26u, 0x22A4B286u, 0x80943178u, 0xC0480220u, 0x2CBBAEB1u, 0x40AB5ACBu, 0xE25541C4u, 0x29D5313Fu, 0x1B03E704u, 0xD3604D31u, 0x4D47C858u, 0x0A985F99u, 0x9D508A16u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x9D8DD734u, 0x8391DF46u, 0xEBEE8EFAu, 0x9C02030Bu, 0x3DA80037u, 0x313AB166u, 0x7944AD69u, 0x89F8BAECu, 0x875FEC7Eu, 0xA88D522Eu, 0x2C62B409u, 0x495ACD89u, 0x75F722E9u, 0xCE996895u, 0xD67DD543u, 0xA070142Au};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x312A33D2u, 0xBB8FCCADu, 0xA12E3F13u, 0xA15B6A7Bu, 0x6F710EB0u, 0x74F890FBu, 0x0053F96Bu, 0xF9E9D787u, 0x086DD1AAu, 0xD7AE159Eu, 0x5EDBE85Au, 0x5E539F27u, 0xD6D2F7DCu, 0x3C49A52Fu, 0xFF90686Cu, 0xA64B715Du};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0xC2DEB098u, 0x85D3260Au, 0xF5101454u, 0x8D8911BCu, 0x7FB7B2D6u, 0x744CBFBFu, 0x23FA2A14u, 0xA9EBB672u, 0x32C7A4FCu, 0x45052FD9u, 0xD8681F9Au, 0x7D13A2F8u, 0x1A131252u, 0xE3F64038u, 0x9EBA8735u, 0x07483AC5u};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x267FBFFDu, 0x52F895F2u, 0x51DA4855u, 0x353F3086u, 0xB89FFA95u, 0xAC49B7F9u, 0x56F6DAEBu, 0x3F5B35A7u, 0x2E9A2A78u, 0xB5B24E16u, 0x0273343Au, 0x272574C9u, 0x48655EC4u, 0x562ED62Fu, 0xDCF4F68Cu, 0x95ED97B7u};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0xEA752610u, 0x80EC0E5Fu, 0x6A20360Bu, 0x57577656u, 0x3FDE8AEAu, 0x64329728u, 0x537E8271u, 0x6125FE83u, 0x97B791F0u, 0xC3F208EAu, 0xDA2B5E6Eu, 0xB14BBC60u, 0x23D8E33Au, 0x286C0762u, 0xC587B33Fu, 0x8EFB9A1Fu};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0x4C5483AFu, 0x4684F272u, 0x024A091Eu, 0x9A6A4132u, 0xFECCB487u, 0x6096AFB6u, 0x5CFC05F8u, 0x79A1A36Du, 0x0AE7F804u, 0xBEF3F6D9u, 0xF82B6CB6u, 0xE2237071u, 0xA9D3DA8Fu, 0x9B9B6073u, 0x906A028Eu, 0x92495785u};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0x48407D69u, 0x9A318C60u, 0x64005E96u, 0x9E7153D7u, 0x5BE7C318u, 0x9B4C582Au, 0x6C0B45E9u, 0x2B60D7CAu, 0x3D2DFC1Au, 0x1830CC01u, 0xFC062ECCu, 0xB0E4CDAAu, 0xB0559C2Au, 0x4D820F55u, 0x1730BD04u, 0xA1CFFFCAu};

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
      __asm__ volatile(".word 0x245b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmul.w.mv.i acc0, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x256a1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmul.w.mv.i acc3, acc2, acc0[2] */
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
      __asm__ volatile(".word 0x25db1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmul.w.mv.i acc3, acc1, acc2[3] */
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
      __asm__ volatile(".word 0x24db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmul.w.mv.i acc0, acc1, acc2[1] */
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
      __asm__ volatile(".word 0x25db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmul.w.mv.i acc0, acc1, acc2[3] */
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
      __asm__ volatile(".word 0x245b1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmul.w.mv.i acc1, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x24db1b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmul.w.mv.i acc2, acc1, acc2[1] */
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
      __asm__ volatile(".word 0x254b9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmul.w.mv.i acc1, acc0, acc3[2] */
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
      __asm__ volatile(".word 0x245b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmul.w.mv.i acc0, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x247a1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmul.w.mv.i acc1, acc3, acc0[0] */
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
      __asm__ volatile(".word 0x2453122b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmul.w.mv.i (s_size = d_size = 00)  [phai bi tu choi] */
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
      __asm__ volatile(".word 0x265b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmul.w.mv.i acc0, acc1, acc2[4] */
    ct_dump(&ct_out[1409]);
    ct_out[0] = 12;

    return 0;
}
