/* =============================================================================
 * Test C lenh : msbe32
 * Nhom lenh   : Load/Store tile (store, ma tran B, e32)
 * Cu phap     : msbe32 ms3, (rs1), rs2
 * Ngu nghia   : mem[base + r*stride ...] <- reg[r][...]; rs1 = base, rs2 = stride hang (byte)
 *               so hang = N, so cot = K (e32), toi da 16 byte / hang
 * Danh sach case:
 *   01 [normal] tile day du: N=4, K=4, base=+0x100, stride=16
 *   02 [normal] stride = 32 (giua cac hang co khoang trong), base=+0x200
 *   03 [normal] tile chua day: N=3, K=3, base=+0x340, stride=24
 *   04 [edge  ] K=1: moi hang chi 1 phan tu 32-bit
 *   05 [edge  ] N=1, K=2: tile 1 hang x 2 phan tu
 *   06 [edge  ] stride = 0: moi hang dung chung 1 dia chi (hang sau ghi de)
 *   07 [edge  ] base o cuoi vung 2 KB: +0x7C0..+0x7FF
 *   08 [edge  ] N = 0: tile rong -> khong truyen du lieu
 *   09 [edge  ] K = 0: hang rong -> khong truyen du lieu
 *   10 [edge  ] vuot gioi han N=9 -> illegal, khong truyen du lieu
 *   11 [edge  ] thanh ghi chi so lon nhat tr3, thanh ghi khac giu nguyen
 *   12 [edge  ] do rong e16 (d_size = 01) chua ho tro -> phai bi bo qua
 * Ghi chu     : Vung nho 2 KB: moi case 1 vung trong ct_out, lap day 0xA5 truoc lenh, kiem tra ca 2 KB.
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

uint32_t ct_out[7681] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x86DFAF90u, 0x885A8423u, 0xBCB54242u, 0x0ACB5887u, 0x8A0EE9AAu, 0xED875ADFu, 0x3C1B5782u, 0xD96C5714u, 0x4711D4AEu, 0xD3639AE1u, 0xAD7309C4u, 0x18F907CDu, 0xA53210C2u, 0x2BC10293u, 0xA8549886u, 0x748151D3u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x19A1415Au, 0x20C34DD6u, 0x614B5B62u, 0x2153A978u, 0x4FC1D7E8u, 0x23B36A6Bu, 0x89E7DA1Au, 0xFA33335Au, 0x0FF23FADu, 0x05C37DADu, 0xB8A8AD9Fu, 0x62F79B1Bu, 0xDBFBB07Du, 0x40415C47u, 0x65F78667u, 0xA2CB3F3Bu};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xAF40A4A3u, 0x91ED4DF9u, 0x7071CAC4u, 0xAFA41204u, 0xF6049716u, 0x74E232C0u, 0xD0484947u, 0xA18E38C0u, 0xDB680459u, 0x2969C56Cu, 0x8D500F44u, 0xC024D3B1u, 0x788A7C58u, 0x95551D44u, 0x31C96BB6u, 0x165B9465u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x6CCD24B2u, 0x1D1F6841u, 0x02D1F944u, 0xA692F31Du, 0x53E5D913u, 0x96CB70E5u, 0xF49063B6u, 0xA2D5BC24u, 0x6EA8D769u, 0x724A3A97u, 0x563D2961u, 0xDA71D2C1u, 0x7C30CD0Cu, 0x4E3AF124u, 0x17F944D3u, 0x9863A9D1u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x676577AAu, 0xFC3F2014u, 0xFF048B65u, 0x22C7655Cu, 0xC90A67B0u, 0x47C65035u, 0xAA0C97B7u, 0x5E8D66BCu, 0xEB0AE5CFu, 0xFA045704u, 0x3A1E60D1u, 0xBB1BC3FDu, 0xBA1E6758u, 0x209F9593u, 0xA3CF9C9Bu, 0xB19D001Eu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x96354A9Eu, 0x32AA0C9Bu, 0x507EF7D9u, 0x39F921BCu, 0xF735EDE2u, 0x762FC057u, 0xF6B1981Au, 0x638C28D7u, 0xFBF87A9Eu, 0xD8481087u, 0x992D79F9u, 0x8E54C595u, 0xC86E84E6u, 0x02E62747u, 0xF86A7952u, 0x971ACE9Eu};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x86110986u, 0x396C9F14u, 0xEC15F25Cu, 0x1198AE27u, 0x8C5B8142u, 0x77BCF10Cu, 0xFB1DEE35u, 0x9C729760u, 0x67A4E03Cu, 0x0170950Fu, 0x62DC9173u, 0x43F0C0B3u, 0xF1C57BFBu, 0x65EA3261u, 0xA88AA388u, 0x7F261F3Bu};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x6AB57CA6u, 0x24C69CB2u, 0x6330CCC6u, 0x9FE486DCu, 0x24B4766Bu, 0x051CFFE0u, 0x2FA74C56u, 0x0DCCD31Au, 0x626BC048u, 0x0285C764u, 0x5A8FC39Bu, 0xF5F000B6u, 0x27AC481Eu, 0x95966BDAu, 0x200CD002u, 0x8428951Cu};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x4FBC0886u, 0xE3EFC61Cu, 0x0BFF8B46u, 0xC85B8D62u, 0x7A323335u, 0x0161C03Fu, 0xDE3D30C0u, 0x7C81B02Au, 0xADE42F14u, 0xE77DD5F4u, 0x85C53F9Bu, 0xFBF7F0D3u, 0x16B7879Eu, 0x18E02F26u, 0x9DECB0B6u, 0x9C62CB64u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0xC1A7FCFBu, 0x7AC4CD51u, 0x7CB2CD5Eu, 0x6F250B07u, 0x115A70FEu, 0x8F083B55u, 0x0EA0412Fu, 0xB5887198u, 0x81F07DFAu, 0x1061DE48u, 0x370CBF8Eu, 0x48FD2B30u, 0xD6567B00u, 0x505DEE84u, 0x38CF3546u, 0x7AA2EE39u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x9F8596F0u, 0xAAF8E9FBu, 0xF92D99DBu, 0x3128B49Bu, 0xE543DC6Bu, 0xBD3F6D52u, 0xE35BB5E7u, 0x57C68154u, 0xADDB2714u, 0xD55D42CBu, 0x764583D1u, 0x163BE664u, 0xB2D5A769u, 0x1FA796A1u, 0xC262AF1Eu, 0xF253B333u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x6E43231Bu, 0xEFC6480Bu, 0x88C6452Eu, 0x429D487Au, 0xD4ABCC58u, 0xF972437Fu, 0x35B51126u, 0x1866AD1Du, 0x62FFABD2u, 0xC95FB633u, 0x670DA0C4u, 0x2417497Cu, 0x5565E3BFu, 0x2947D8DCu, 0x12C534A2u, 0xB5505D3Fu};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xF74F89FFu, 0xC4F33255u, 0xE1004F66u, 0xD4B5C688u, 0x3215DA5Du, 0x61C39B2Du, 0x335391A6u, 0x2E027923u, 0xCF1597A1u, 0xDF23B22Fu, 0xC512A3B0u, 0x4FA010F4u, 0x99975C39u, 0x50A0FD70u, 0x0AF944C1u, 0xA0AFD0ECu};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x3F4364E2u, 0xCB226BCCu, 0xD8B29FFDu, 0xC666BFD9u, 0x21437AE3u, 0x6C572FF7u, 0x12D62145u, 0x06D13FBDu, 0xD25CF96Fu, 0x82C4C146u, 0xC43593AFu, 0x65A5B50Cu, 0xCB5D4827u, 0x35581AE5u, 0x8CB4712Eu, 0x8D099F42u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0xC6FFB7EBu, 0x022F82AFu, 0x9BAC0CFEu, 0x3A7FBBA4u, 0x43E9DD0Eu, 0x31C2AB91u, 0xF3594BADu, 0xE0AB850Fu, 0x51B3169Cu, 0x1CE764A9u, 0xD8116254u, 0x34578E59u, 0xBA7CB34Du, 0x902B311Au, 0xF2939002u, 0x690342ABu};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x42D51000u, 0x245DE27Bu, 0x5F898867u, 0x1EF3685Au, 0xF6B2F477u, 0xCB0B8A6Fu, 0xBD617A98u, 0xF0EF8B81u, 0x07221D00u, 0xE5B4B403u, 0x5FC568BAu, 0x47D18E02u, 0xD31C9EF2u, 0x5E182078u, 0x9920FAB1u, 0x8047A6A3u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0xB20811FEu, 0x061F499Cu, 0xA8A7C145u, 0xB5F399ABu, 0x46BA5237u, 0xCFE40E14u, 0x9D39AEE3u, 0x21784FACu, 0xB4EB3359u, 0xF2AE6AD0u, 0x3B2FB514u, 0xA0F96CEDu, 0x048B528Cu, 0xECF8923Au, 0x6C85CCA4u, 0xCE7ECB27u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x81ABA769u, 0xE6C6FAFFu, 0xD33074B2u, 0xC5193E10u, 0x9C581CE9u, 0x5B59FCD9u, 0x4C1EA527u, 0x6DE8C8E8u, 0xAD17659Fu, 0x07AD6C72u, 0xF78E85EFu, 0x9F0EAE7Au, 0xE3DB5723u, 0x2557FA8Eu, 0xA1599191u, 0x4B09291Cu};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x0792400Eu, 0x2B0CC338u, 0x10EA4D20u, 0x9992D4C8u, 0xF2DA5C9Bu, 0x945AEDE3u, 0xAFBFC2A1u, 0x968C674Au, 0xAABFB989u, 0x61F4CCADu, 0x9D650F98u, 0x45BD99C4u, 0x4FD7B932u, 0xFFF8CF8Au, 0x29CEBF09u, 0x1AF43CBDu};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0xB4B3EF41u, 0xE6F67977u, 0xECB6C346u, 0x4D5B37D3u, 0x638C8050u, 0x09AFA969u, 0x430C15A5u, 0x01FF850Bu, 0xD8DBECF1u, 0xCC3E3FA3u, 0x6DE9300Bu, 0x98A50693u, 0x517124A7u, 0x7E93D050u, 0xE581231Bu, 0xE030DCE7u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x6C31114Cu, 0x65F95124u, 0x62FFEBE2u, 0x492BCC72u, 0x99D85934u, 0xAB089029u, 0x0E4B7CC5u, 0xCB21D5B0u, 0x443D5DE9u, 0x89410C4Eu, 0x64264B32u, 0x7B51992Au, 0x56307A27u, 0x313D2088u, 0x89C5E5D7u, 0x760790ACu};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x47908C60u, 0x88E2984Eu, 0x424C019Cu, 0x132BC038u, 0x53E3DF97u, 0xE8A1A817u, 0x05FB8CF2u, 0xF7D625C1u, 0x229068ABu, 0xB9DC12DAu, 0x2084D7E8u, 0x7FA1AEC1u, 0x5A7344F3u, 0x89295203u, 0x62DAEC84u, 0x2696B7DFu};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0x34857730u, 0x1D4118BEu, 0xB4E7A708u, 0xDF340F54u, 0x79C1FADFu, 0x1ADAC882u, 0x38EF3200u, 0x7DB9B79Bu, 0xA207A5D3u, 0x346837C2u, 0xA48797DEu, 0xCE88B1EBu, 0x632EAF76u, 0x5A16EDB6u, 0xC1714C72u, 0x58D35EBEu};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x68EAF4C7u, 0xE05DC244u, 0xB0974179u, 0xFBC74C64u, 0xCD3F4EFFu, 0x0E4CE2DBu, 0x99269F68u, 0xAEDDC204u, 0xBEC4379Cu, 0x85B6B5AAu, 0xB93B2607u, 0x66AB7CD8u, 0x4864A834u, 0xD7EBC537u, 0x1317AA1Au, 0x8F4B3CEEu};

int main(void)
{
    /* ---- CASE 01 [normal] tile day du: N=4, K=4, base=+0x100, stride=16 ---- */
    ct_set(0, d0);  /* tr0 ngau nhien */
    ct_set(3, d1);  /* tr3 ngau nhien */
    ct_fill(&ct_out[1], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 260u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1662882b" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe32 tr0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[513]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] stride = 32 (giua cac hang co khoang trong), base=+0x200 ---- */
    ct_set(0, d2);  /* tr0 ngau nhien */
    ct_set(3, d3);  /* tr3 ngau nhien */
    ct_fill(&ct_out[641], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 3076u; register uint32_t b_ asm("t1") = 0x00000020u;
      __asm__ volatile(".word 0x1662882b" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe32 tr0, (t0), t1 - base +0x200, stride 32 */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] tile chua day: N=3, K=3, base=+0x340, stride=24 ---- */
    ct_set(0, d4);  /* tr0 ngau nhien */
    ct_set(3, d5);  /* tr3 ngau nhien */
    ct_fill(&ct_out[1281], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 3 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 5956u; register uint32_t b_ asm("t1") = 0x00000018u;
      __asm__ volatile(".word 0x1662882b" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe32 tr0, (t0), t1 - base +0x340, stride 24 */
    ct_dump(&ct_out[1793]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] K=1: moi hang chi 1 phan tu 32-bit ---- */
    ct_set(0, d6);  /* tr0 ngau nhien */
    ct_set(3, d7);  /* tr3 ngau nhien */
    ct_fill(&ct_out[1921], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 8708u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1662882b" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe32 tr0, (t0), t1 - base +0x400, stride 16 */
    ct_dump(&ct_out[2433]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] N=1, K=2: tile 1 hang x 2 phan tu ---- */
    ct_set(0, d8);  /* tr0 ngau nhien */
    ct_set(3, d9);  /* tr3 ngau nhien */
    ct_fill(&ct_out[2561], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 2 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 11396u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1662882b" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe32 tr0, (t0), t1 - base +0x480, stride 16 */
    ct_dump(&ct_out[3073]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] stride = 0: moi hang dung chung 1 dia chi (hang sau ghi de) ---- */
    ct_set(0, d10);  /* tr0 ngau nhien */
    ct_set(3, d11);  /* tr3 ngau nhien */
    ct_fill(&ct_out[3201], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 14084u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1662882b" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe32 tr0, (t0), t1 - base +0x500, stride 0 */
    ct_dump(&ct_out[3713]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] base o cuoi vung 2 KB: +0x7C0..+0x7FF ---- */
    ct_set(0, d12);  /* tr0 ngau nhien */
    ct_set(3, d13);  /* tr3 ngau nhien */
    ct_fill(&ct_out[3841], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 17348u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1662882b" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe32 tr0, (t0), t1 - base +0x7C0, stride 16 */
    ct_dump(&ct_out[4353]);
    ct_out[0] = 7;

    /* ---- CASE 08 [edge] N = 0: tile rong -> khong truyen du lieu ---- */
    ct_set(0, d14);  /* tr0 ngau nhien */
    ct_set(3, d15);  /* tr3 ngau nhien */
    ct_fill(&ct_out[4481], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 0 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 18180u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1662882b" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe32 tr0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[4993]);
    ct_out[0] = 8;

    /* ---- CASE 09 [edge] K = 0: hang rong -> khong truyen du lieu ---- */
    ct_set(0, d16);  /* tr0 ngau nhien */
    ct_set(3, d17);  /* tr3 ngau nhien */
    ct_fill(&ct_out[5121], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 0 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 20740u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1662882b" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe32 tr0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[5633]);
    ct_out[0] = 9;

    /* ---- CASE 10 [edge] vuot gioi han N=9 -> illegal, khong truyen du lieu ---- */
    ct_set(0, d18);  /* tr0 ngau nhien */
    ct_set(3, d19);  /* tr3 ngau nhien */
    ct_fill(&ct_out[5761], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3004802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 9 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 24580u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1662882b" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe32 tr0, (t0), t1 - base +0x600, stride 16 */
    ct_dump(&ct_out[6273]);
    ct_out[0] = 10;

    /* ---- CASE 11 [edge] thanh ghi chi so lon nhat tr3, thanh ghi khac giu nguyen ---- */
    ct_set(0, d20);  /* tr0 ngau nhien */
    ct_set(3, d21);  /* tr3 ngau nhien */
    ct_fill(&ct_out[6401], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 27396u; register uint32_t b_ asm("t1") = 0x00000014u;
      __asm__ volatile(".word 0x166289ab" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe32 tr3, (t0), t1 - base +0x700, stride 20 */
    ct_dump(&ct_out[6913]);
    ct_out[0] = 11;

    /* ---- CASE 12 [edge] do rong e16 (d_size = 01) chua ho tro -> phai bi bo qua ---- */
    ct_set(0, d22);  /* tr0 ngau nhien */
    ct_set(3, d23);  /* tr3 ngau nhien */
    ct_fill(&ct_out[7041], 0xA5A5A5A5u, 512);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_out + 28420u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x1662842b" :: "r"(a_), "r"(b_) : "memory"); }  /* msbe32 tr0, (t0), t1 [d_size=1] - base +0x100, stride 16 */
    ct_dump(&ct_out[7553]);
    ct_out[0] = 12;

    return 0;
}
