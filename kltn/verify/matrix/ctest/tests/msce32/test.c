/* =============================================================================
 * Test C lenh : msce32
 * Nhom lenh   : Load/Store tile (store, ma tran C, e32)
 * Cu phap     : msce32 ms3, (rs1), rs2
 * Ngu nghia   : mem[base + r*stride ...] <- reg[r][...]; rs1 = base, rs2 = stride hang (byte)
 *               so hang = M, so cot = N (e32), toi da 16 byte / hang
 * Danh sach case:
 *   01 [normal] tile day du: M=4, N=4, base=+0x100, stride=16
 *   02 [normal] stride = 32 (giua cac hang co khoang trong), base=+0x200
 *   03 [normal] tile chua day: M=3, N=3, base=+0x340, stride=24
 *   04 [edge  ] N=1: moi hang chi 1 phan tu 32-bit
 *   05 [edge  ] M=1, N=2: tile 1 hang x 2 phan tu
 *   06 [edge  ] stride = 0: moi hang dung chung 1 dia chi (hang sau ghi de)
 *   07 [edge  ] base o cuoi vung 2 KB: +0x7C0..+0x7FF
 *   08 [edge  ] M = 0: tile rong -> khong truyen du lieu
 *   09 [edge  ] N = 0: hang rong -> khong truyen du lieu
 *   10 [edge  ] vuot gioi han M=9 -> illegal, khong truyen du lieu
 *   11 [edge  ] thanh ghi chi so lon nhat acc3, thanh ghi khac giu nguyen
 *   12 [edge  ] do rong e16 (d_size = 01) chua ho tro -> phai bi bo qua
 * Ghi chu     : Vung nho 2 KB: moi case 1 vung trong ct_out, lap day 0xA5 truoc lenh, kiem tra ca 2 KB.
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

uint32_t ct_out[7681] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x116E7AA3u, 0x6A033C2Du, 0x3BF3BF94u, 0xF8D1B190u, 0xEA6B3E92u, 0x430B5FC2u, 0xDCCA1406u, 0x169233C8u, 0x33DE4F5Fu, 0xE1928F63u, 0xACBEAC84u, 0x6550158Bu, 0x9ADCDDBCu, 0xE30A2AC4u, 0x3F643C06u, 0xD693CD03u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x52B7DC27u, 0xE67640E8u, 0x2FC2DBB7u, 0x86C36466u, 0x76536998u, 0xB9302B07u, 0x53FD6CB7u, 0x9779F92Au, 0x1D9F0FB4u, 0xCE5715C4u, 0xF82CD290u, 0xD457EBA5u, 0x25E49D41u, 0xE8755E3Du, 0xF4CABC99u, 0x305AD00Bu};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xA359AF3Eu, 0xFF93E518u, 0xA85F0545u, 0xFD8D1057u, 0xB5CB568Au, 0xD4A9F8E2u, 0x2C851E62u, 0x169DA1F1u, 0x4E19EA20u, 0xD2A98252u, 0x7EEB9C5Fu, 0x208DEEC1u, 0x5B901CF1u, 0x4DFD1819u, 0x917D5137u, 0x374B4948u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0xFA787BBEu, 0x37F12022u, 0x35B4DB8Fu, 0xF223E0C9u, 0x320A8D30u, 0xA84C8693u, 0xF3B5BD2Au, 0xEC8FE076u, 0x36277F19u, 0x3D41AB84u, 0x3F1F49EFu, 0x1A7D2A03u, 0x55BDB646u, 0x173D8DAFu, 0x1B4C5308u, 0xB4342C32u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x130DC85Du, 0xD1F8FA16u, 0x0BDDA898u, 0x86E7CDFDu, 0x0CBDCDD9u, 0x71F504ADu, 0x9C6F97F7u, 0x86E193A7u, 0xDD69F868u, 0x0D9F8AD7u, 0xE662CC07u, 0xDC3B54C9u, 0xE2460FD8u, 0x6DA70D22u, 0x7107524Cu, 0xB43C6D3Bu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0xF9E77108u, 0xEC39599Bu, 0x6D0D6BE9u, 0xE4C729B3u, 0x1C1C670Fu, 0xC81275BEu, 0xF75A589Cu, 0xA5F1E992u, 0xAEFB2659u, 0x14088818u, 0x01F180A7u, 0xCAF85897u, 0x88008EE5u, 0x938C7036u, 0xCDDA33A1u, 0x4F0FB626u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x213D62B1u, 0x0F2A721Cu, 0xAF2950F6u, 0x2B6C896Fu, 0xED6BEF2Fu, 0xC8CA36BDu, 0xFFC6B1A9u, 0x2DB2C619u, 0xECD5F710u, 0x8CBD07D9u, 0x7B9D8039u, 0x716F54ACu, 0xB66BD8FBu, 0xE72F45E3u, 0x9B386661u, 0x819C650Eu};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x45DCCC9Bu, 0x7AA2C285u, 0x9824BE42u, 0x4B8044E7u, 0xDA8925B0u, 0x0F6077DAu, 0x19857FB2u, 0x802AE633u, 0x5A04A07Au, 0x560C129Cu, 0xA98BABC8u, 0x881ACFADu, 0x8EC67C4Eu, 0x18C584CDu, 0xDA74ED8Au, 0xCDC05178u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x4B56B67Eu, 0xD66693DAu, 0x53ADF5CFu, 0xA286C671u, 0x71433D93u, 0xA64D9A19u, 0x9F2A049Bu, 0x0BCA7E6Fu, 0xFF12D1BCu, 0x2FB3ACA7u, 0x52D8E03Eu, 0xF804285Fu, 0x2455019Eu, 0xFBEA4526u, 0x89747463u, 0x0958A31Bu};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0xEB7210B9u, 0x752BB426u, 0xCDF893BBu, 0x6C9CF530u, 0x42799061u, 0x9F6C40A3u, 0x0ECE9BCDu, 0xDA52936Eu, 0x970E8C01u, 0xFDBDEA78u, 0x59E819E0u, 0xD0F4D2A6u, 0x43389D0Au, 0xB30B7C41u, 0x96FF6916u, 0x0902004Bu};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x07ABA278u, 0xAA6D9F08u, 0xCD396BA0u, 0x32B013CEu, 0x3E7E054Fu, 0x426FE6A4u, 0x399F4D45u, 0xC273BA74u, 0xCD190381u, 0x1874FE43u, 0xD9126AEBu, 0x7F79A59Fu, 0x3BE53BEFu, 0x75365372u, 0x1F2949F1u, 0x869AFCD1u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x39F5D4B0u, 0x0AACDB9Eu, 0x90567B27u, 0x1C131149u, 0x5744DE20u, 0xC6B11D34u, 0xCEB81873u, 0x76471B59u, 0xA7763EFEu, 0x4A195F1Eu, 0x9D18D349u, 0x9039494Fu, 0x60FDAED5u, 0x60478239u, 0x91891F73u, 0x58D0068Au};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x7F9DF16Cu, 0x987A10A7u, 0xFC31FD78u, 0xFF9E9334u, 0x8169E4A1u, 0x77D5D130u, 0xE5700949u, 0xA54C81B4u, 0x59AD9F85u, 0xFFD6B388u, 0x3723200Du, 0x3B3B16FEu, 0x587A0C74u, 0x8DC7BE39u, 0x5D6F5112u, 0xDC48BD4Du};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0xF24E2A39u, 0xAF0DE065u, 0xC27118D5u, 0x40198FE5u, 0x4339FC4Eu, 0x4A20C2B5u, 0x0590A37Fu, 0x9BE39EF1u, 0x14C0C232u, 0xDFA38B78u, 0xC9BCAAE0u, 0x3B3BA4AAu, 0x44089A05u, 0x314AB565u, 0x8D8C5EF6u, 0xC62B1766u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0xD3D11946u, 0xCB801D36u, 0x9C4F8B96u, 0xBA1E3C90u, 0x87AE9E5Au, 0xA83704E1u, 0x94DD7A92u, 0xA30BEE42u, 0xC412D7E3u, 0xF1060A28u, 0x717D0C20u, 0x6BD5197Du, 0x9F65AADBu, 0x218BA561u, 0x9EB94EFCu, 0x5EAA3789u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xCF18F18Eu, 0x32860344u, 0x3C138DD3u, 0x7CFA98D1u, 0xE655352Du, 0xC6EFF969u, 0x159F2291u, 0x53CFE78Fu, 0x48103D2Bu, 0x0DFFBA71u, 0xDD785681u, 0x5B4C2BEEu, 0x61DD5FA8u, 0x9EAEE39Cu, 0xB8CEF41Eu, 0x5C27007Du};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x9E8A9C52u, 0x166AE7E8u, 0xDE2A15A8u, 0x58FDA1BEu, 0x874F6F78u, 0xA0111D60u, 0xAEBCCFE4u, 0x0F942322u, 0x0A816619u, 0xD235E0B7u, 0x8680A0E0u, 0xA29E1893u, 0x06EFCFCAu, 0x7CEE7C5Du, 0x5BB50E63u, 0xBC09935Fu};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0xCE662DBDu, 0x5380C1C6u, 0x940AE15Cu, 0xB75CD014u, 0xFDC88833u, 0x60F086C6u, 0xED32B9F6u, 0xA9319CAEu, 0xC4D842F3u, 0x199E880Cu, 0x6F0371C1u, 0x3D616F80u, 0xEE4A40ACu, 0x8C754684u, 0x182FDB3Du, 0x15EBE875u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x009507B0u, 0x05D58EA2u, 0x568589E5u, 0xC6DAE763u, 0x7AC43A9Fu, 0x97D40373u, 0x01B38461u, 0xF6923760u, 0x8D8624E9u, 0x57A82B3Eu, 0x4D2DEF55u, 0xCD2C978Fu, 0xC3B6CA71u, 0x6D84EDECu, 0x2CC2FF58u, 0x3AF268C3u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0xF0420777u, 0x80E09B58u, 0x6A4DA0C7u, 0x3E9138D0u, 0xB057BFEBu, 0x10A10634u, 0x12DA5FBBu, 0xC0A1EE81u, 0x255F25ABu, 0xB78EE80Au, 0xCEB5B803u, 0xD991E554u, 0xB382D313u, 0x60A6A53Du, 0x8B55F400u, 0xDC165D5Eu};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x065F2546u, 0x3CCE5077u, 0xB8E6C62Fu, 0x62DCBCC4u, 0xF9357A7Du, 0x33469008u, 0xB5D884D5u, 0x544559E1u, 0xB0E7AB92u, 0x1C7E048Du, 0xE984EF59u, 0xB947E6BCu, 0xE4D387CCu, 0x7F3282B8u, 0xD8725196u, 0x8082B13Du};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0xA54A8E73u, 0x29AF7125u, 0xBE229487u, 0xE5964743u, 0x3390678Fu, 0x6134DA7Du, 0x1D4C07EDu, 0x0A3F0DFBu, 0x23C06A1Du, 0xF7F1467Fu, 0xEC25F0D5u, 0x42FCB0C3u, 0x0E40FDF1u, 0x55A1FCC3u, 0xCDE413E5u, 0xA4704413u};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0xCE2310A3u, 0x4C4CB74Eu, 0xD2D2DAE4u, 0xE4A0284Du, 0x83C5E881u, 0xE2A854F6u, 0xEBEB6B93u, 0xB311F58Au, 0x4FC98865u, 0x0F461C5Cu, 0xD900CF32u, 0x250C5EB0u, 0xAAD9191Au, 0x135310C2u, 0x5C953F1Bu, 0xF2D2EE51u};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x90D49889u, 0xD8720050u, 0xAFBF4308u, 0x0D5DF219u, 0x3CF6C086u, 0xC2A44213u, 0xC21A454Au, 0xFD7C0D06u, 0xB181C204u, 0x0788F114u, 0x63820563u, 0x4E4518CEu, 0x316E0F72u, 0xA15E6B6Fu, 0xBCFB46D5u, 0x5062D8D6u};

int main(void)
{
    /* ---- CASE 01 [normal] tile day du: M=4, N=4, base=+0x100, stride=16 ---- */
    ct_set(4, d0);  /* acc0 ngau nhien */
    ct_set(7, d1);  /* acc3 ngau nhien */
    ct_fill(&ct_out[1], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 260u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[513]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] stride = 32 (giua cac hang co khoang trong), base=+0x200 ---- */
    ct_set(4, d2);  /* acc0 ngau nhien */
    ct_set(7, d3);  /* acc3 ngau nhien */
    ct_fill(&ct_out[641], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 3076u; register uint32_t b_ asm("t1") = 0x00000020u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - base +0x200, stride 32 */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] tile chua day: M=3, N=3, base=+0x340, stride=24 ---- */
    ct_set(4, d4);  /* acc0 ngau nhien */
    ct_set(7, d5);  /* acc3 ngau nhien */
    ct_fill(&ct_out[1281], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 5956u; register uint32_t b_ asm("t1") = 0x00000018u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - base +0x340, stride 24 */
    ct_dump(&ct_out[1793]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] N=1: moi hang chi 1 phan tu 32-bit ---- */
    ct_set(4, d6);  /* acc0 ngau nhien */
    ct_set(7, d7);  /* acc3 ngau nhien */
    ct_fill(&ct_out[1921], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 8708u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - base +0x400, stride 16 */
    ct_dump(&ct_out[2433]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] M=1, N=2: tile 1 hang x 2 phan tu ---- */
    ct_set(4, d8);  /* acc0 ngau nhien */
    ct_set(7, d9);  /* acc3 ngau nhien */
    ct_fill(&ct_out[2561], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 11396u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - base +0x480, stride 16 */
    ct_dump(&ct_out[3073]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] stride = 0: moi hang dung chung 1 dia chi (hang sau ghi de) ---- */
    ct_set(4, d10);  /* acc0 ngau nhien */
    ct_set(7, d11);  /* acc3 ngau nhien */
    ct_fill(&ct_out[3201], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 14084u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - base +0x500, stride 0 */
    ct_dump(&ct_out[3713]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] base o cuoi vung 2 KB: +0x7C0..+0x7FF ---- */
    ct_set(4, d12);  /* acc0 ngau nhien */
    ct_set(7, d13);  /* acc3 ngau nhien */
    ct_fill(&ct_out[3841], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 17348u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - base +0x7C0, stride 16 */
    ct_dump(&ct_out[4353]);
    ct_out[0] = 7;

    /* ---- CASE 08 [edge] M = 0: tile rong -> khong truyen du lieu ---- */
    ct_set(4, d14);  /* acc0 ngau nhien */
    ct_set(7, d15);  /* acc3 ngau nhien */
    ct_fill(&ct_out[4481], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 0 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 18180u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[4993]);
    ct_out[0] = 8;

    /* ---- CASE 09 [edge] N = 0: hang rong -> khong truyen du lieu ---- */
    ct_set(4, d16);  /* acc0 ngau nhien */
    ct_set(7, d17);  /* acc3 ngau nhien */
    ct_fill(&ct_out[5121], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 0 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 20740u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[5633]);
    ct_out[0] = 9;

    /* ---- CASE 10 [edge] vuot gioi han M=9 -> illegal, khong truyen du lieu ---- */
    ct_set(4, d18);  /* acc0 ngau nhien */
    ct_set(7, d19);  /* acc3 ngau nhien */
    ct_fill(&ct_out[5761], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2004802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 9 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 24580u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x26628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 - base +0x600, stride 16 */
    ct_dump(&ct_out[6273]);
    ct_out[0] = 10;

    /* ---- CASE 11 [edge] thanh ghi chi so lon nhat acc3, thanh ghi khac giu nguyen ---- */
    ct_set(4, d20);  /* acc0 ngau nhien */
    ct_set(7, d21);  /* acc3 ngau nhien */
    ct_fill(&ct_out[6401], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 27396u; register uint32_t b_ asm("t1") = 0x00000014u;
      __asm__ volatile(".word 0x26628bab" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc3, (t0), t1 - base +0x700, stride 20 */
    ct_dump(&ct_out[6913]);
    ct_out[0] = 11;

    /* ---- CASE 12 [edge] do rong e16 (d_size = 01) chua ho tro -> phai bi bo qua ---- */
    ct_set(4, d22);  /* acc0 ngau nhien */
    ct_set(7, d23);  /* acc3 ngau nhien */
    ct_fill(&ct_out[7041], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 28420u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x2662862b" :: "r"(a_), "r"(b_) : "memory"); }  /* msce32 acc0, (t0), t1 [d_size=1] - base +0x100, stride 16 */
    ct_dump(&ct_out[7553]);
    ct_out[0] = 12;

    return 0;
}
