/* =============================================================================
 * Test C lenh : msae8
 * Nhom lenh   : Load/Store tile (store, ma tran A, e8)
 * Cu phap     : msae8 ms3, (rs1), rs2
 * Ngu nghia   : mem[base + r*stride ...] <- reg[r][...]; rs1 = base, rs2 = stride hang (byte)
 *               so hang = M, so cot = K (e8), toi da 16 byte / hang
 * Danh sach case:
 *   01 [normal] tile day du: M=4, K=16, base=+0x100, stride=16
 *   02 [normal] stride = 32 (giua cac hang co khoang trong), base=+0x200
 *   03 [normal] tile chua day: M=3, K=8, base=+0x340, stride=24
 *   04 [edge  ] K=5: hang co 1 word day + 1 byte le
 *   05 [edge  ] K=3: chi 3 byte dau moi hang
 *   06 [edge  ] stride = 0: moi hang dung chung 1 dia chi (hang sau ghi de)
 *   07 [edge  ] base o cuoi vung 2 KB: +0x7C0..+0x7FF
 *   08 [edge  ] M = 0: tile rong -> khong truyen du lieu
 *   09 [edge  ] K = 0: hang rong -> khong truyen du lieu
 *   10 [edge  ] vuot gioi han M=9, K=20 -> illegal, khong truyen du lieu
 *   11 [edge  ] thanh ghi chi so lon nhat tr3, thanh ghi khac giu nguyen
 *   12 [edge  ] do rong e16 (d_size = 01) chua ho tro -> phai bi bo qua
 * Ghi chu     : Vung nho 2 KB: moi case 1 vung trong ct_out, lap day 0xA5 truoc lenh, kiem tra ca 2 KB.
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

uint32_t ct_out[7681] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x2FC1F0ACu, 0xD0199330u, 0xE7B587D4u, 0xBD879CA3u, 0x7D3BE721u, 0x61C13526u, 0xBAF5D97Fu, 0x0CEA5D9Cu, 0xD34AF7C4u, 0x01568FB4u, 0x157094D5u, 0xD9BB31B9u, 0xFA2C87A9u, 0x3DF51E02u, 0xFF050F72u, 0xEFBB27D0u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0xD23A5999u, 0xCB4DEAEBu, 0x07710394u, 0x923DDC8Fu, 0x9C83BEB8u, 0x76CC3305u, 0xB35734D2u, 0xA85EDC21u, 0x9A6A4218u, 0xFF500E7Du, 0x55CEDDE1u, 0x40DF6137u, 0x6CF9E592u, 0x9AAD4FBAu, 0xA46B392Fu, 0xB4886C98u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xB617D829u, 0x5BA251D6u, 0x582A214Eu, 0xAB4356CDu, 0x329A9C96u, 0x8781DFF5u, 0x406F1AA3u, 0xE0FFBA36u, 0x868EB84Au, 0x4842415Du, 0x3EEC671Cu, 0xE0548445u, 0xFE9AD4F5u, 0xFD6D0EBDu, 0x121AE126u, 0xFC6EE916u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x0E87176Cu, 0x9A766EA4u, 0x15AAB376u, 0x84ABF971u, 0xDB1191D5u, 0x9126A91Au, 0xDCF8F099u, 0x975DBCE0u, 0xBF7DD8DFu, 0x1F3802DFu, 0xBCE934DDu, 0xAD46DFADu, 0xD2E4CBD3u, 0xE80A1AA2u, 0xF7025BE2u, 0x65B876ABu};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x4FB563C1u, 0x08DEC14Eu, 0xDE834C8Bu, 0x53A4250Bu, 0x29DEC5EEu, 0xA7A9F1ACu, 0x6971966Fu, 0x6DFEC890u, 0x17B69E29u, 0x2543AB2Fu, 0x18E92625u, 0xF14B9C92u, 0x513C1D10u, 0x8CB57869u, 0x815FED02u, 0x22CDDD0Fu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x3BBDCE6Bu, 0x7023E093u, 0x30D2674Du, 0x9DD72C95u, 0xD8B059C3u, 0x6A62783Du, 0xDF92C9C9u, 0xAE9375D7u, 0x2301BE2Au, 0x3623601Eu, 0x6E4E5E7Du, 0xB8E1C018u, 0xBD8849E5u, 0x82F966ADu, 0x9A313788u, 0x3EE31AFAu};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0xFD8144EBu, 0x3EB99025u, 0xF4A55B70u, 0xADBC6E4Eu, 0x9319C6F8u, 0x714D42ECu, 0x42598875u, 0x2EAE92A4u, 0x43092A49u, 0x1BF926E4u, 0x7060FAE9u, 0xC710A2FCu, 0x1161C31Bu, 0x6EFEFF74u, 0x2A9A27FCu, 0x4645B3F9u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x14A37452u, 0x3D793AF1u, 0x1D0B4E82u, 0xDDD35FD7u, 0x4E1A6251u, 0xD3212924u, 0x1CDEF987u, 0x3698E79Au, 0xC8C2B1F1u, 0x4D6DE683u, 0x7CAF9C61u, 0x94D661BAu, 0x9E53A13Bu, 0xBD9875E0u, 0x7D9A4F8Au, 0xE5AD7F38u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0xC8713A80u, 0x1E9312B5u, 0xA3C9EF75u, 0xA12F9D5Au, 0x3B4896A5u, 0x643C63CAu, 0x489CDAF5u, 0x315BA3F1u, 0xE124FB2Au, 0x6C8168AEu, 0x77549BD7u, 0x62D7EAC0u, 0x16AE4725u, 0xD61A1647u, 0x80EA3AD2u, 0xA0E1ABDAu};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x8F79CC4Au, 0x87A8246Bu, 0x41B21BDDu, 0xF1F26E7Eu, 0x344CC5F5u, 0xE2A06B82u, 0x4B3B0719u, 0xA6BD2BDAu, 0xAF6318DFu, 0x5D5DDEAFu, 0x11FC7F09u, 0xA75D45E9u, 0xB55CF51Au, 0x24FF64BCu, 0x3272AA15u, 0xD30800C9u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x610AE75Bu, 0x81A85322u, 0x344EA511u, 0x855E8720u, 0xF65471F2u, 0x649740CDu, 0x76BB66E5u, 0xEE330094u, 0x6CBF1201u, 0x6A07E307u, 0x5D224469u, 0x73479493u, 0x9A05B4D4u, 0x6933C09Cu, 0x8B035165u, 0xEBEA3E21u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0xF12AB490u, 0xA12D7385u, 0x3642B4F4u, 0x4061957Du, 0x3AD0D721u, 0x18DBE61Bu, 0xADA09C89u, 0xE81B9CDCu, 0xEEEB9B76u, 0xBE0AFED4u, 0x82DA4E36u, 0xA1260158u, 0xDF3D250Bu, 0xFDB0C404u, 0x6801E17Fu, 0x8E26BF67u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xE081B577u, 0xB21AD52Eu, 0x3CBE78DBu, 0x4D7F1370u, 0x9A810450u, 0x993958FCu, 0x832A3F47u, 0xC7E2AF40u, 0xBB947B9Du, 0xF92F998Fu, 0x262D7970u, 0x082A3C39u, 0xB315247Au, 0xF73A18BEu, 0xC940350Du, 0x507CEA1Bu};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x57760B81u, 0x8F187645u, 0x5A5914DEu, 0x7F8D772Fu, 0x0EE8D5E7u, 0xAB425C04u, 0x44456321u, 0x7D175167u, 0x9822A912u, 0xFA85CCABu, 0xFBC7C09Bu, 0xB2DCB5DFu, 0x9E00AC04u, 0xC17E9C0Au, 0x2670849Fu, 0x496746BAu};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x431F900Du, 0x15753519u, 0x79319EE2u, 0x6FF93868u, 0x44ACC855u, 0xAC9ACF84u, 0x0C72BEC4u, 0xB89F86B2u, 0xBCFD92A6u, 0xE9317CDAu, 0x1C6B6FFAu, 0xAB7A79EDu, 0xE428946Bu, 0xCA058E1Du, 0xAC27631Cu, 0x7A40C6E4u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x64D7EBDAu, 0xC6AA1FABu, 0x03926909u, 0xEBC4132Fu, 0xA93AE720u, 0x74A33C0Au, 0xAB0D62ADu, 0xA035BF2Du, 0x7A806366u, 0x8A06899Au, 0xCD293AE1u, 0x13F0A24Au, 0x8F430539u, 0x0EABF3F5u, 0x18B80D42u, 0x931D26C1u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x26D50D82u, 0x989EC0F7u, 0xF891E35Fu, 0x00336366u, 0x43F8FDD4u, 0x014EF702u, 0x660D9A32u, 0xFDA5647Eu, 0xC3BA1364u, 0x1B9B1941u, 0xB823A7AEu, 0xD011B646u, 0xF30648B6u, 0x9E1B07C6u, 0xD0E92F45u, 0x4B34B06Bu};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x406F3063u, 0x026D6B12u, 0xA9A17A60u, 0xE6161520u, 0x9FFD5732u, 0xCF1CED88u, 0xBB26ECFFu, 0xEDFA11C4u, 0x71364A4Fu, 0xCF51BED5u, 0x5CFF88F0u, 0x38B7AC75u, 0xBA4CB9FAu, 0x366E7075u, 0x3AC5582Eu, 0xB36842D5u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0xFCB86EB4u, 0x5A2590C5u, 0x96096312u, 0xAC1BDBEEu, 0xC07D30FEu, 0x535FAB16u, 0xDB81602Au, 0x8C5C9E77u, 0x7F12E33Au, 0x7A3A0FB1u, 0xB12B3001u, 0xD36C8F0Eu, 0x16D064E1u, 0x1FCB2D3Eu, 0x74FEFBA6u, 0x88B8AAB6u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0xBE8587EEu, 0xCFBE75E9u, 0x79DDEE3Cu, 0x59F18D52u, 0xD806920Du, 0xA4F19363u, 0xBE09CA29u, 0xF7CFB150u, 0x04D01852u, 0x9BE2FD65u, 0xE0826B23u, 0xEDF10122u, 0xE8A6E282u, 0x360D542Du, 0x1A3C448Cu, 0x297914AEu};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x4F273568u, 0x326509C9u, 0x76DCCDC4u, 0xBBC2EFC8u, 0xE56301EAu, 0xFC9E89ABu, 0xB62AAC17u, 0x508DF7B8u, 0xE3DB5B64u, 0x21206159u, 0xB4E16EC2u, 0x5271BF0Bu, 0x0017F1C8u, 0x639BFA3Fu, 0x26D916D6u, 0x04793772u};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0xC84A03FEu, 0x1FFD05EEu, 0xF4FB4AC4u, 0xEBBEA401u, 0x2D152C72u, 0xC6827BC0u, 0x97B31CF3u, 0x85819193u, 0x439FA09Au, 0x1C106C22u, 0x257238EBu, 0x8C99BDDBu, 0x98D66A40u, 0x522BD45Bu, 0x70524789u, 0xFB6CBFCEu};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0x577A622Eu, 0x3A96363Fu, 0xC792BD76u, 0x35621D58u, 0xDA839272u, 0x4672B638u, 0xB3787A5Cu, 0x7E158E7Au, 0xBCC9044Au, 0xD02A0143u, 0x20D1BA3Eu, 0x92A85B04u, 0x39554FC2u, 0x313865D0u, 0x90E2D879u, 0x43B97EAAu};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x4B3AD2B9u, 0xCB73DDDDu, 0x993F2139u, 0xAE91D51Cu, 0x7DD63D89u, 0xD22562F8u, 0xE3812DBBu, 0xE2D1B86Au, 0x04F16CF3u, 0x79A63ECAu, 0xDB4A84FEu, 0xEBBDE8F0u, 0x3FB04D86u, 0xA3332F4Eu, 0x027FA74Cu, 0x50D0EE68u};

int main(void)
{
    /* ---- CASE 01 [normal] tile day du: M=4, K=16, base=+0x100, stride=16 ---- */
    ct_set(0, d0);  /* tr0 ngau nhien */
    ct_set(3, d1);  /* tr3 ngau nhien */
    ct_fill(&ct_out[1], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 260u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[513]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] stride = 32 (giua cac hang co khoang trong), base=+0x200 ---- */
    ct_set(0, d2);  /* tr0 ngau nhien */
    ct_set(3, d3);  /* tr3 ngau nhien */
    ct_fill(&ct_out[641], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 3076u; register uint32_t b_ asm("t1") = 0x00000020u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - base +0x200, stride 32 */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] tile chua day: M=3, K=8, base=+0x340, stride=24 ---- */
    ct_set(0, d4);  /* tr0 ngau nhien */
    ct_set(3, d5);  /* tr3 ngau nhien */
    ct_fill(&ct_out[1281], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1004002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 8 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 5956u; register uint32_t b_ asm("t1") = 0x00000018u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - base +0x340, stride 24 */
    ct_dump(&ct_out[1793]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] K=5: hang co 1 word day + 1 byte le ---- */
    ct_set(0, d6);  /* tr0 ngau nhien */
    ct_set(3, d7);  /* tr3 ngau nhien */
    ct_fill(&ct_out[1921], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 8708u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - base +0x400, stride 16 */
    ct_dump(&ct_out[2433]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] K=3: chi 3 byte dau moi hang ---- */
    ct_set(0, d8);  /* tr0 ngau nhien */
    ct_set(3, d9);  /* tr3 ngau nhien */
    ct_fill(&ct_out[2561], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 3 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 11396u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - base +0x480, stride 16 */
    ct_dump(&ct_out[3073]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] stride = 0: moi hang dung chung 1 dia chi (hang sau ghi de) ---- */
    ct_set(0, d10);  /* tr0 ngau nhien */
    ct_set(3, d11);  /* tr3 ngau nhien */
    ct_fill(&ct_out[3201], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 14084u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - base +0x500, stride 0 */
    ct_dump(&ct_out[3713]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] base o cuoi vung 2 KB: +0x7C0..+0x7FF ---- */
    ct_set(0, d12);  /* tr0 ngau nhien */
    ct_set(3, d13);  /* tr3 ngau nhien */
    ct_fill(&ct_out[3841], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 17348u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - base +0x7C0, stride 16 */
    ct_dump(&ct_out[4353]);
    ct_out[0] = 7;

    /* ---- CASE 08 [edge] M = 0: tile rong -> khong truyen du lieu ---- */
    ct_set(0, d14);  /* tr0 ngau nhien */
    ct_set(3, d15);  /* tr3 ngau nhien */
    ct_fill(&ct_out[4481], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 0 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 18180u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[4993]);
    ct_out[0] = 8;

    /* ---- CASE 09 [edge] K = 0: hang rong -> khong truyen du lieu ---- */
    ct_set(0, d16);  /* tr0 ngau nhien */
    ct_set(3, d17);  /* tr3 ngau nhien */
    ct_fill(&ct_out[5121], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 0 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 20740u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[5633]);
    ct_out[0] = 9;

    /* ---- CASE 10 [edge] vuot gioi han M=9, K=20 -> illegal, khong truyen du lieu ---- */
    ct_set(0, d18);  /* tr0 ngau nhien */
    ct_set(3, d19);  /* tr3 ngau nhien */
    ct_fill(&ct_out[5761], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2004802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 9 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x100a002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 20 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 24580u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 - base +0x600, stride 16 */
    ct_dump(&ct_out[6273]);
    ct_out[0] = 10;

    /* ---- CASE 11 [edge] thanh ghi chi so lon nhat tr3, thanh ghi khac giu nguyen ---- */
    ct_set(0, d20);  /* tr0 ngau nhien */
    ct_set(3, d21);  /* tr3 ngau nhien */
    ct_fill(&ct_out[6401], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 27396u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x066281ab" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr3, (t0), t1 - base +0x700, stride 16 */
    ct_dump(&ct_out[6913]);
    ct_out[0] = 11;

    /* ---- CASE 12 [edge] do rong e16 (d_size = 01) chua ho tro -> phai bi bo qua ---- */
    ct_set(0, d22);  /* tr0 ngau nhien */
    ct_set(3, d23);  /* tr3 ngau nhien */
    ct_fill(&ct_out[7041], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 28420u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0662842b" :: "r"(a_), "r"(b_) : "memory"); }  /* msae8 tr0, (t0), t1 [d_size=1] - base +0x100, stride 16 */
    ct_dump(&ct_out[7553]);
    ct_out[0] = 12;

    return 0;
}
