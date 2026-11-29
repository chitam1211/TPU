/* =============================================================================
 * Test C lenh : mmaccsu.w.b
 * Nhom lenh   : Matrix multiplication integer (int8 -> int32)
 * Cu phap     : mmaccsu.w.b md, ms2, ms1
 * Ngu nghia   : md(acc) += ms1(A, MxK) * ms2(B chuyen vi, NxK)^T, tich luy 32-bit wrap (s8 x u8)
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
static const uint32_t d0[16] __attribute__((aligned(16))) = {0xF93A388Fu, 0x942C7FEAu, 0x0FB2566Eu, 0xFA7BE552u, 0x2416E5A5u, 0x47A5B7F4u, 0x6CB55E53u, 0x61BD7FF1u, 0xF10C891Cu, 0xB59D563Du, 0xF65446E5u, 0xB70E96D5u, 0xEEE02A52u, 0x374228EEu, 0x4FD0C72Fu, 0x46B434F2u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x0EAC5E3Eu, 0xEF2DF972u, 0xF1618824u, 0xED7A374Fu, 0x17CA1533u, 0x6DE449D4u, 0x39DDE0BAu, 0xF12BAADCu, 0xD414F1DBu, 0x2EEB1DD2u, 0xDC1C7A53u, 0xEB2F4D44u, 0xEA9C516Fu, 0x1892A5F0u, 0xF683F682u, 0x3991CB97u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x6CF440C8u, 0x80BB3BA5u, 0xE7D9058Au, 0x38D88876u, 0x9820EE49u, 0x95C89B0Bu, 0xEFB4105Cu, 0x177777D8u, 0x0CCEE083u, 0xC34D1A39u, 0x1AC15D48u, 0x05C12037u, 0xCDE7C111u, 0x637F29C6u, 0x77D9CFD6u, 0xC161C85Du};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x04030201u, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x08070605u, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x281E140Au, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x03FE019Cu, 0x7F7F7F7Fu, 0x7F7F7F7Fu, 0x7F7F7F7Fu};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000001u, 0x81818181u, 0x81818181u, 0x81818181u, 0x00000100u, 0x81818181u, 0x81818181u, 0x81818181u, 0x01010101u, 0x81818181u, 0x81818181u, 0x81818181u, 0x05040302u, 0x81818181u, 0x81818181u, 0x81818181u};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0xD35841F1u, 0x7333F6D8u, 0x4ED2678Fu, 0xAC3FC230u, 0xEB3BA0A9u, 0x1ED129B7u, 0x4060ACD3u, 0x67DB8EA7u, 0x654C3FDDu, 0x1D3C5C8Du, 0x7DFCEC30u, 0x87B7819Du, 0x0CD150E4u, 0x5825213Eu, 0xE911A5A8u, 0xE9C5EDDAu};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x737600C3u, 0x5DE72F9Bu, 0x42367394u, 0x8E29E3FFu, 0xD96D2F38u, 0xA990B7F2u, 0x58731327u, 0x385DA3D6u, 0x67172554u, 0xAFC6056Eu, 0x62B806AEu, 0xF003E1CBu, 0x46E65804u, 0xDFD7C4F9u, 0x6A81F143u, 0x36480DFDu};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0xB4F62883u, 0xD95636B3u, 0x3AD3DEF8u, 0xCDE53756u, 0x32F9050Fu, 0x73127EEBu, 0x96CB76EDu, 0x0841A50Au, 0xA815CB6Cu, 0x6AA9FE02u, 0x4B454A27u, 0xD08D9D4Du, 0xC9334E97u, 0xBC967729u, 0x70CFDC40u, 0x4D3D880Eu};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u, 0x80808080u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u, 0x7FFFFFF0u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu, 0x807F807Fu};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u, 0x7F807F80u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x4A08461Fu, 0xCD1C9520u, 0x4EE25ADEu, 0xF9B6B2C4u, 0x0FFC5E8Bu, 0x2B133FA1u, 0xF4EBE203u, 0x75843D73u, 0xD77FE5D5u, 0x5F9CFF8Au, 0x43317736u, 0xC15F2494u, 0xFC0D92F3u, 0xD6EA86C6u, 0xBB11F481u, 0xC0CFA8E7u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x3C0B0B1Cu, 0x6A31F66Bu, 0x9386920Fu, 0x9B0BA2A1u, 0x445B50F4u, 0x5C1BAF2Bu, 0x918B2F5Fu, 0xD65AF1B6u, 0x2DBD6E4Fu, 0x3BBF0695u, 0xE9E3E066u, 0x72850FF2u, 0xD3973049u, 0xE1D06C04u, 0x2EF9FEE2u, 0x4AD729D7u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x40E4F8E5u, 0x0F99A28Eu, 0x5CF6B426u, 0xB63D74A6u, 0xA8E14B18u, 0x888039ECu, 0x44D97BEAu, 0xA9BFB412u, 0x1EF0C53Fu, 0x4DEC6798u, 0x3273847Du, 0x27720B5Du, 0x2DD67920u, 0xCCCB23DEu, 0x6CD26F2Bu, 0x5DF303A2u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0xD6971DF0u, 0x8DBE288Fu, 0x657D50AEu, 0xF72713D4u, 0x0655F33Cu, 0x3F465466u, 0x97E23142u, 0xDD5C2470u, 0xC6D0103Cu, 0x8B825889u, 0xEC613E73u, 0xFE7BCE5Cu, 0x9EA0045Bu, 0x50A91A68u, 0x94B04DF3u, 0xEA9B8215u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x36C56CBCu, 0x99A45840u, 0x6588FA69u, 0xC65B8B2Du, 0x08C2BA00u, 0x1D30E090u, 0x8642900Eu, 0xADDF51E4u, 0x9B19E39Du, 0x57F69C4Au, 0x4D3F57A7u, 0xD156452Au, 0x96BD83D6u, 0x23BB8A9Eu, 0xB6E47245u, 0xB576A8F1u};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0xC7A4CE66u, 0x436BC2B9u, 0x6A179373u, 0xB89B9C7Bu, 0xA9D7541Au, 0x72DEFE4Cu, 0xB777698Du, 0x348A01EFu, 0xF3D49397u, 0xFE173E18u, 0x08DDA073u, 0xA3CD731Eu, 0x63DA7BBDu, 0x71411A1Au, 0xAD9C4608u, 0x69DC9F6Cu};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0xBBB509BFu, 0xDC996E6Eu, 0xEA224E54u, 0xDA067A0Cu, 0xB606A099u, 0xC69EF7A0u, 0x42017390u, 0x3526A811u, 0xEB4B6907u, 0xF193446Cu, 0x260E5425u, 0x1CBCA116u, 0xACA8DEEAu, 0xD7C9D11Eu, 0xEB2871A1u, 0xD29E1346u};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0xAE51BFE2u, 0x783BDE81u, 0x227DD551u, 0x5BAC3830u, 0x7F2E2F43u, 0x563DDA55u, 0xE0B255D5u, 0xE573B704u, 0x2F9E808Fu, 0xFEBBD7C9u, 0xBF35D73Cu, 0x6C9DF8F3u, 0xF86BE5CEu, 0xAC46ECA1u, 0x2B734FC3u, 0xE210AFAAu};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0x916073B7u, 0x494D6801u, 0x7B7A9898u, 0x792529ADu, 0xFD3C5B58u, 0x6ED3B4A6u, 0x2B231AA3u, 0xF9C54DE7u, 0x01353EA9u, 0x0C25B060u, 0xF5C5111Eu, 0x08D91319u, 0x7FCEBD6Eu, 0x22C79218u, 0x935FA624u, 0xC9D0DCEBu};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0x95D4333Cu, 0xAE6A173Du, 0xADABF393u, 0xBDEB2F41u, 0xB77E35E2u, 0xFF1DA1B1u, 0x90BF69ABu, 0x58A92E36u, 0x1D170553u, 0xD8DDE62Du, 0x0224E615u, 0x1919D5F6u, 0xD2EF3AF6u, 0x04008125u, 0x554E79CCu, 0x05D93508u};
static const uint32_t d27[16] __attribute__((aligned(16))) = {0xE74DBCC8u, 0x41328C48u, 0x6F7E80AAu, 0xC117749Bu, 0x913884F7u, 0xCCB00E1Cu, 0x28EA8461u, 0xD9C51CFCu, 0x871630B7u, 0x9C0DD6BEu, 0x557EBA42u, 0xD68B1B52u, 0xE842EC4Cu, 0xE812D042u, 0xE5145E6Eu, 0xFFE1332Fu};
static const uint32_t d28[16] __attribute__((aligned(16))) = {0x74AEDCDAu, 0x954A9678u, 0x9B155123u, 0x05B82623u, 0xAB44AE4Au, 0x034C769Eu, 0x26157019u, 0x7C4E7564u, 0x8B0008F7u, 0xCC34F52Bu, 0x143BC1F5u, 0x3D22C1E0u, 0x0394C34Cu, 0xDE8CA494u, 0xE901506Du, 0xB34B9EDEu};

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
      __asm__ volatile(".word 0x19100a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccsu.w.b acc0, tr1, tr0 */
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
      __asm__ volatile(".word 0x19310aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccsu.w.b acc1, tr3, tr2 */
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
      __asm__ volatile(".word 0x19200b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccsu.w.b acc2, tr2, tr0 */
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
      __asm__ volatile(".word 0x19100a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccsu.w.b acc0, tr1, tr0 */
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
      __asm__ volatile(".word 0x19100bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccsu.w.b acc3, tr1, tr0 */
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
      __asm__ volatile(".word 0x19100aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccsu.w.b acc1, tr1, tr0 */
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
      __asm__ volatile(".word 0x19310a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccsu.w.b acc0, tr3, tr2 */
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
      __asm__ volatile(".word 0x19108b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccsu.w.b acc2, tr1, tr1 */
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
      __asm__ volatile(".word 0x19100aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccsu.w.b acc1, tr1, tr0 */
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
      __asm__ volatile(".word 0x19018bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccsu.w.b acc3, tr0, tr3 */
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
      __asm__ volatile(".word 0x1b100a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmaccsu.w.b acc0, tr1, tr0 (int4)  [phai bi tu choi] */
    ct_dump(&ct_out[1281]);
    ct_out[0] = 11;

    return 0;
}
