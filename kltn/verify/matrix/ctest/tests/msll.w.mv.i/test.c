/* =============================================================================
 * Test C lenh : msll.w.mv.i
 * Nhom lenh   : Element-wise integer (.w = 32-bit)
 * Cu phap     : msll.w.mv.i md, ms2, ms1[imm3]
 * Ngu nghia   : md[i][j] = ms2[i][j] << ms1[imm3][j][4:0]
 *               chi xet tile mtilem x mtilen; phan tu ngoai tile = agnostic
 * Danh sach case:
 *   01 [normal] tile 4x4, md=acc0 ms2=acc1 ms1=acc2, du lieu ngau nhien, vector hang 0
 *   02 [normal] tile 4x4, gia tri de doc, md=acc3 ms2=acc2 ms1=acc0, vector hang 2
 *   03 [normal] tile M=2 N=3, vector la hang 3 (nam ngoai M - van hop le)
 *   04 [edge  ] gia tri bien cua luong dich: 0, 31, 32, 33, 63, am, 0x80000000, vector hang 1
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x99454015u, 0x16363E73u, 0x1BA9909Bu, 0xF1F39483u, 0x0AC0C7F1u, 0x840A38BFu, 0x977C5708u, 0x3579D9EEu, 0xB8567231u, 0xD5B5BE92u, 0x0CD042FFu, 0x8BCED861u, 0x72AD6E1Au, 0xFE91DF0Eu, 0xE200527Cu, 0x1F0664FFu};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0xAAD542EFu, 0xB5A81B0Du, 0x3C5E2A01u, 0xE7094CE7u, 0x73CC3E00u, 0x8B6B0C60u, 0xC675DE21u, 0x5E47B9B4u, 0x7427F020u, 0x21E1A90Fu, 0x01D06814u, 0xA963CE94u, 0xB02F9319u, 0x7456995Bu, 0x5397C879u, 0x15B0A824u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x0753A794u, 0x84EB71D9u, 0xFAC279A6u, 0xF55E691Du, 0x94574DBAu, 0x961A406Cu, 0xB519B507u, 0x3E391CC1u, 0x17AF5628u, 0xF5AA078Du, 0xF9FD7CBEu, 0x033DAA36u, 0xC304D9FDu, 0x45DB755Fu, 0xC6338B5Au, 0x95227AB0u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x80000000u, 0x12345678u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0xF0F0F0F0u, 0x00000001u, 0x0000FFFFu, 0xFFFF0000u, 0x80000001u, 0xDEADBEEFu, 0x00000100u, 0x40000000u, 0xC0000000u, 0x0F0F0F0Fu, 0x00000003u, 0x87654321u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000000u, 0x00000001u, 0x00000002u, 0x00000003u, 0x00000004u, 0x00000005u, 0x00000008u, 0x00000010u, 0x0000001Fu, 0x00000001u, 0x00000007u, 0x0000000Cu, 0x00000003u, 0x0000001Eu, 0x00000000u, 0x0000000Fu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x7036D972u, 0x310F8177u, 0x178E122Au, 0x18C9270Bu, 0xBBC0DD7Eu, 0x94483AECu, 0x2C201098u, 0xCAE7366Fu, 0xBE49AD39u, 0x42045C3Au, 0x30756731u, 0x6A7DEDDBu, 0xE146A822u, 0xA1D98873u, 0xD5BDE42Bu, 0xF9623A5Eu};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x40A99C44u, 0x4479D1C3u, 0xD42426F4u, 0xAF176D65u, 0xA71D1A76u, 0x8377FC12u, 0xAB4245CBu, 0x9327EE41u, 0x91FBB768u, 0x6C082F6Du, 0x8D4FE658u, 0x31457C85u, 0xFF610749u, 0xFF6CE8F8u, 0x1B86BE85u, 0xAEF15860u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x9F2F5A3Au, 0x11ED23B8u, 0xF4000B02u, 0xB67B75FCu, 0xED8D68DEu, 0x0538BADBu, 0x387D8C7Bu, 0xB4E19EF0u, 0x74C2B82Fu, 0xE65D503Fu, 0x04870D35u, 0xA674449Fu, 0x38D62114u, 0xB5CD669Cu, 0x3E55DE91u, 0xA50242C4u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x80000000u, 0x80000000u, 0x80000000u, 0x80000000u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000001u, 0x12345678u, 0x00000001u, 0xFFFFFFFFu, 0x80000000u, 0xA5A5A5A5u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x00000001u, 0xCAFEBABEu};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x00000000u, 0x0000001Fu, 0x00000020u, 0x00000021u, 0x0000003Fu, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFE1u, 0x00000001u, 0x00000010u, 0x0000001Fu, 0x00000000u, 0x00000020u, 0x0000003Fu, 0xFFFFFFE0u, 0x00000005u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x80000000u, 0x80000000u, 0x80000000u, 0x80000000u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000001u, 0x12345678u, 0x00000001u, 0xFFFFFFFFu, 0x80000000u, 0xA5A5A5A5u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x00000001u, 0xCAFEBABEu};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x00000000u, 0x0000001Fu, 0x00000020u, 0x00000021u, 0x0000003Fu, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFE1u, 0x00000001u, 0x00000010u, 0x0000001Fu, 0x00000000u, 0x00000020u, 0x0000003Fu, 0xFFFFFFE0u, 0x00000005u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x11CE859Eu, 0x9AD16049u, 0x6CC414DAu, 0x94692929u, 0x7F3A3511u, 0x88E14154u, 0x8A46430Du, 0xDA4BCE35u, 0xB9755BC5u, 0xB369CD0Eu, 0xD9FD7C38u, 0x930E4B58u, 0x9529B66Fu, 0x2BD5A113u, 0x4D3F2E57u, 0x61C81F8Au};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x81122A24u, 0x17AA1304u, 0xC614571Du, 0x7743C6BDu, 0xFFCDFE90u, 0xD262B69Cu, 0x8D7FACE6u, 0x82BAAC1Cu, 0xD5460138u, 0x5B77A876u, 0xA16E0557u, 0x5E0764CDu, 0xE386E4E0u, 0xBEF7EFCDu, 0x6676F0A7u, 0x96E4020Bu};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x427AB839u, 0x37166E1Au, 0xEA507D8Bu, 0xEC97AAFFu, 0x8C919E0Bu, 0xE5D1CEBCu, 0xDC89D515u, 0x2A8CE2DCu, 0xA40B86DBu, 0xEBAEDB9Eu, 0x426CD601u, 0x938BF68Au, 0xA15A09C0u, 0xF13BAFDEu, 0xAEBB1AF1u, 0xD4A211DAu};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x3C537D06u, 0xA9CBDD8Du, 0x4AA27BE4u, 0x2ED78D34u, 0xD9DD7869u, 0x80BBDC1Fu, 0xABFECC6Bu, 0x5996DF62u, 0xC3EDDE78u, 0xC04F0A83u, 0xBCF800B7u, 0x17C03EADu, 0x880C55A5u, 0xCCC1C3C7u, 0xB5493C8Du, 0xDF120337u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x8BCC8590u, 0xC80BF6E8u, 0x531002BEu, 0x213AEB4Du, 0x177B9BCBu, 0x19AC23B4u, 0xC52AFC9Au, 0xD8F69A4Au, 0xDD821298u, 0x9C3ACA95u, 0x6884CEFFu, 0x71B3F5FAu, 0x5602A178u, 0x6BB434E6u, 0x1BE9CFCDu, 0xE9E3815Cu};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x3A0C577Du, 0x10C04E6Bu, 0xB83AC683u, 0x653397ACu, 0x8BEAF40Au, 0xDD646F44u, 0x3AE19C3Fu, 0x372C1B1Au, 0x0B82D7D5u, 0xF3FD1D27u, 0xCF45B630u, 0xD79C2235u, 0x0D36E4C4u, 0x0D51378Fu, 0x6FCC3C09u, 0x5C98DC70u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x0DE210D6u, 0x405114FEu, 0x6E0FBDD7u, 0xEAB265AAu, 0x2CB50E88u, 0xCCCE5284u, 0xCF61C0A8u, 0x1D44A2E5u, 0xDF7AA0A4u, 0xE090FE24u, 0x28185AE5u, 0xB9100259u, 0x74351B57u, 0xBCDE9B92u, 0xEDCA6863u, 0xBA5DC336u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0xF53BFB04u, 0xEA560E59u, 0xB5E6933Cu, 0x9A9C7808u, 0x8070500Du, 0x6CC089ECu, 0xC87F9F64u, 0x088E2206u, 0x5096915Au, 0xA902BB78u, 0x57A534ECu, 0x1572C506u, 0xAAA5011Eu, 0x0E16A827u, 0x94CD1B47u, 0xECBD24CEu};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x9EC861B3u, 0xF9C81BEDu, 0xFF1E1804u, 0xAFAD6E65u, 0xF47DEB73u, 0x2C077705u, 0x86CD2EEFu, 0x0BE39E8Au, 0x0364FF20u, 0xFF579B71u, 0xC1B61C80u, 0xD0DDBE35u, 0xD7907B25u, 0xBD2AD8E8u, 0xBBCDC892u, 0x9FE27526u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x7F4D4729u, 0xD959CB01u, 0xBF4DC289u, 0x884F1C2Bu, 0x7EEF34C5u, 0x55C1A778u, 0x9145F7AFu, 0xFD0735F7u, 0xE8531A38u, 0x819AECECu, 0x7513A7BFu, 0x8E562640u, 0xCC2389F9u, 0xF7192A93u, 0x3327510Fu, 0x1D10588Eu};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0x9C50989Du, 0xD4CFDF5Au, 0xF6FEB1FEu, 0x3D702BB4u, 0xAC40A90Cu, 0x2CA3B585u, 0x2B8314A7u, 0x1D99804Eu, 0x6EED4E8Eu, 0x776507ABu, 0xF33AD946u, 0x166E3FC4u, 0x6EEAF729u, 0xD16E2974u, 0xDBEFE14Fu, 0xA6522AACu};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0xFC2A1B5Eu, 0xB7582850u, 0x57AB955Bu, 0xB7A95109u, 0xA17CE081u, 0x9ADBB9D8u, 0x6584D512u, 0xFEB016C0u, 0x6A9CF1D8u, 0x92250695u, 0xE419496Eu, 0xE8787262u, 0x78AB3E70u, 0x438647BDu, 0xE5F316ABu, 0x959890AEu};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0xDF07E9A4u, 0xB14AFE11u, 0xBC332256u, 0x952132CAu, 0x1D285126u, 0x7F2A9D37u, 0x973D5570u, 0xD2D7D2B6u, 0x3600A9BAu, 0x8C58C045u, 0xCABAF0DCu, 0xC72819F6u, 0x08B55E70u, 0xA3FD453Eu, 0x0EEDD6FFu, 0x96A701C4u};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0xAF52D858u, 0x56BEB1EAu, 0x31401447u, 0x837E628Cu, 0x839DE1AFu, 0x766BAEFDu, 0xF7C0A144u, 0xA26A861Eu, 0x71453A4Au, 0xB2D404FCu, 0x1C3C17B9u, 0x177C4876u, 0x24F938DBu, 0x23B6ABFEu, 0x176A8992u, 0x044A38CAu};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0xD5336BB1u, 0x02D67D0Bu, 0x353FEB94u, 0xA8F2EFE9u, 0xC0C60A19u, 0xA2DF909Du, 0x2DBD2C09u, 0xECC798B7u, 0xEA5BD715u, 0xA19EE07Du, 0x358A3D45u, 0xDEBC6C9Au, 0x1306B74Bu, 0xE1E9E685u, 0x842CF4B3u, 0xBCBC79E7u};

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
      __asm__ volatile(".word 0x945b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msll.w.mv.i acc0, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x956a1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* msll.w.mv.i acc3, acc2, acc0[2] */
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
      __asm__ volatile(".word 0x95db1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* msll.w.mv.i acc3, acc1, acc2[3] */
    ct_dump(&ct_out[257]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] gia tri bien cua luong dich: 0, 31, 32, 33, 63, am, 0x80000000, vector hang 1 ---- */
    ct_set(5, d8);  /* ms2 */
    ct_set(6, d9);  /* ms1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x94db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msll.w.mv.i acc0, acc1, acc2[1] */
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
      __asm__ volatile(".word 0x95db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msll.w.mv.i acc0, acc1, acc2[3] */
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
      __asm__ volatile(".word 0x945b1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msll.w.mv.i acc1, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x94db1b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msll.w.mv.i acc2, acc1, acc2[1] */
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
      __asm__ volatile(".word 0x954b9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msll.w.mv.i acc1, acc0, acc3[2] */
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
      __asm__ volatile(".word 0x945b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msll.w.mv.i acc0, acc1, acc2[0] */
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
      __asm__ volatile(".word 0x947a1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* msll.w.mv.i acc1, acc3, acc0[0] */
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
      __asm__ volatile(".word 0x9453122b" :: "r"(a_), "r"(b_) : "memory"); }  /* msll.w.mv.i (s_size = d_size = 00)  [phai bi tu choi] */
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
      __asm__ volatile(".word 0x965b1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msll.w.mv.i acc0, acc1, acc2[4] */
    ct_dump(&ct_out[1409]);
    ct_out[0] = 12;

    return 0;
}
