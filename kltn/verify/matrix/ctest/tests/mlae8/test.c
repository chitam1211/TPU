/* =============================================================================
 * Test C lenh : mlae8
 * Nhom lenh   : Load/Store tile (load, ma tran A, e8)
 * Cu phap     : mlae8 md, (rs1), rs2
 * Ngu nghia   : reg[r][...] <- mem[base + r*stride ...]; rs1 = base, rs2 = stride hang (byte)
 *               so hang = M, so cot = K (e8), toi da 16 byte / hang
 * Danh sach case:
 *   01 [normal] tile day du: M=4, K=16, base=+0x100, stride=16
 *   02 [normal] stride = 32 (giua cac hang co khoang trong), base=+0x200
 *   03 [normal] tile chua day: M=3, K=8, base=+0x340, stride=24
 *   04 [edge  ] K=5: hang co 1 word day + 1 byte le
 *   05 [edge  ] K=3: chi 3 byte dau moi hang
 *   06 [edge  ] stride = 0: moi hang dung chung 1 dia chi
 *   07 [edge  ] base o cuoi vung 2 KB: +0x7C0..+0x7FF
 *   08 [edge  ] M = 0: tile rong -> khong truyen du lieu
 *   09 [edge  ] K = 0: hang rong -> khong truyen du lieu
 *   10 [edge  ] vuot gioi han M=9, K=20 -> illegal, khong truyen du lieu
 *   11 [edge  ] thanh ghi chi so lon nhat tr3, thanh ghi khac giu nguyen
 *   12 [edge  ] do rong e16 (d_size = 01) chua ho tro -> phai bi bo qua
 * Ghi chu     : Vung nho 2 KB: ct_src (du lieu ngau nhien, hang so).
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

uint32_t ct_out[1537] __attribute__((aligned(16)));
static const uint32_t ct_src[512] __attribute__((aligned(16))) = {
    0xE019C364u, 0xAAD18455u, 0xFD419EC3u, 0x8E5A3DF2u, 0x2394DFFAu, 0xF78C39B4u, 0x0126532Au, 0xE1150716u,
    0x951928D1u, 0x2EF5970Cu, 0x3A5DFC7Fu, 0x8E39D403u, 0x97BD4EA9u, 0x75D611DEu, 0xE99C063Cu, 0x059D344Cu,
    0xE33B14ECu, 0x15202341u, 0x70A89FA6u, 0xDAA6D6BAu, 0x3946239Fu, 0xDA8FE249u, 0x6DBBAD31u, 0xBF4E859Eu,
    0xF9489FB5u, 0xF4057446u, 0x66587817u, 0x99D373ADu, 0x4901B345u, 0x7E90F979u, 0xB6B29137u, 0xA82D9A0Au,
    0x73BD4E47u, 0xA1F784FFu, 0xEFF1CE13u, 0xF5A0B4E7u, 0x6E63D473u, 0xA404A6E7u, 0xB7E2504Eu, 0x306DD79Cu,
    0x6840A49Bu, 0xEBFFC660u, 0x10A4CDC3u, 0x75986B39u, 0x0620842Fu, 0x9BBD40C6u, 0x17073427u, 0xEF0CD61Bu,
    0xCD4A3DF1u, 0x1AA0F1F5u, 0xED2157CCu, 0x1DFFFE23u, 0x497F6EFAu, 0x3CAAF947u, 0x6497AA68u, 0xD61E93A6u,
    0xC067A81Bu, 0x27CCEC37u, 0x405BBD42u, 0x6FF46B74u, 0x112F8E11u, 0x4B0DC6BAu, 0x7467ECEFu, 0xDB449627u,
    0x572AB698u, 0xD12E0AA0u, 0x5D0E05E3u, 0xA1A05DDBu, 0xE33914BFu, 0x51B47368u, 0x10D88F75u, 0x86F62F47u,
    0xE96E5FA8u, 0x92184858u, 0x7AE71350u, 0xB82AC984u, 0xD69AB2E0u, 0xD21668F3u, 0x73EC76F2u, 0x51F99576u,
    0x27FEA6C8u, 0x670DFF49u, 0x0E811904u, 0x9B02D6E7u, 0xF5479E18u, 0x152DE6E7u, 0x3B30F969u, 0x9E6F4473u,
    0xCE5B88D3u, 0x52156E7Au, 0xA61803B2u, 0x648B78B1u, 0xAA211667u, 0x7C303C70u, 0x2159551Au, 0xDCD42C73u,
    0x1A4D6918u, 0xA47807F1u, 0x418361BDu, 0xAAA83F98u, 0x2477B831u, 0xF71C68D6u, 0x8B0DAF91u, 0x05DC8032u,
    0x83E5F7ADu, 0x44992CDEu, 0xDA5D58BFu, 0x30AEEBCFu, 0x7136AF65u, 0xD91E9BF6u, 0x3BBB2A65u, 0x96381CCFu,
    0x82D29CFCu, 0xE4F873B4u, 0xCB8208B0u, 0x6675DD6Du, 0x3C009DC9u, 0x874923AFu, 0x2665AEF2u, 0x9E99D8E2u,
    0xEBB30114u, 0x3ED5A5D6u, 0xEFB0FE95u, 0x2376BBDBu, 0x8CE0A23Au, 0x9A60A564u, 0x796A9E89u, 0xE9D57551u,
    0x20291475u, 0xB62880E7u, 0xB97A809Au, 0x5BE4DD6Au, 0x785B7FADu, 0xFE2F9D75u, 0xDC3240ABu, 0x6DD99CC3u,
    0x6813069Au, 0xAF27C78Cu, 0x42DEDCAAu, 0xFB04C113u, 0xA4BCF147u, 0x31C72EBEu, 0xA0D4EF15u, 0x49AEA7ECu,
    0xBF8AC429u, 0x99334C4Bu, 0x46E129F3u, 0xC5AFEF95u, 0x679B8415u, 0x978C6E15u, 0x03A44F38u, 0xB9FB6B29u,
    0x84495E7Cu, 0xCE594AC8u, 0xC63BB1A9u, 0x2D764970u, 0xBE62465Fu, 0x7794BD34u, 0x51B3F22Cu, 0xD2DB7441u,
    0xB1FD95F5u, 0xA21E1360u, 0xAB3A42B0u, 0x1D3D179Du, 0x5D956CC9u, 0xB4270756u, 0x524E7A00u, 0x2F13C578u,
    0x41A77ED7u, 0x34952610u, 0xFA68EE82u, 0xAA080B96u, 0xCE956599u, 0xD57602EAu, 0x8616A2FCu, 0xC66791C5u,
    0x1CB1E32Au, 0x47F8F52Bu, 0x99F6A2AAu, 0xF70DAD63u, 0x7EABD130u, 0xFDBFD2B5u, 0x59A8F17Fu, 0xA59D97D7u,
    0x0A3F391Bu, 0x6AA139F4u, 0xC79A6EB0u, 0x32ECD49Cu, 0x7D821E58u, 0xFB820A08u, 0xBD127B7Du, 0xA574574Eu,
    0x4925CD94u, 0x0D2F5A92u, 0x7BA1DD39u, 0x5D39D361u, 0x15C14B4Bu, 0x7A3CD289u, 0x0FF95665u, 0xBEA75FF2u,
    0xDCF235D0u, 0x5F1FE218u, 0x8FBF9113u, 0xA9B827F2u, 0x7DD0DE95u, 0x3A2894A3u, 0xFB2272E7u, 0x1C677261u,
    0x1F29824Bu, 0x26C39333u, 0x0270916Fu, 0x0B2EDA31u, 0x751AAEECu, 0x66BED331u, 0xDB3DF2A0u, 0x3DB6EB15u,
    0x9C399DD3u, 0xDC23D3E2u, 0x206F010Bu, 0xBB3E91ABu, 0x26406FD8u, 0x9A9AD2C3u, 0x05A009E0u, 0xC5201349u,
    0xD1DF32BFu, 0x2E435B6Fu, 0x7269F4FEu, 0xACD48A9Bu, 0xDE028575u, 0x14C88D6Fu, 0x4ACBC49Bu, 0x0DCB8FF9u,
    0xB4D62F8Bu, 0x3D5F4926u, 0xA9525872u, 0xF0536ECAu, 0x103F11F6u, 0xF091AFA1u, 0x60454A9Fu, 0x74D7ED57u,
    0x3F6CA782u, 0xB1FB1268u, 0xF72E34FCu, 0xBF633C11u, 0xF19A5E0Au, 0x04CEA5BBu, 0xF879E06Bu, 0x43737541u,
    0x367C6580u, 0x58957313u, 0xD30E7C57u, 0xAD83C23Du, 0x0E34186Du, 0x44420D60u, 0xC066975Au, 0xD8914D1Au,
    0xCC292864u, 0xBAA03212u, 0x0E99EA5Fu, 0x1E972D6Eu, 0x7AD6B254u, 0xF7765822u, 0x902E0533u, 0x6B6DAE2Bu,
    0xC5162440u, 0xF3A02EA6u, 0x1851CAE7u, 0xF3E31B51u, 0xDE780168u, 0xEB5D1856u, 0x2EC14E89u, 0x8356ACD0u,
    0xD1ABB773u, 0x894CE768u, 0xFE9A75DAu, 0xB19108FCu, 0xE12BD781u, 0x0B1FC519u, 0xCC18D961u, 0xC7128059u,
    0x9213078Au, 0x80E71C20u, 0xA04E12E2u, 0xBEB42CF8u, 0x8E9C9543u, 0x3B1F2186u, 0x35415B6Cu, 0xE84588AFu,
    0x47FDAE5Du, 0xBE067E73u, 0x83CE6F1Au, 0x94244B21u, 0x1832507Eu, 0xAD299E82u, 0xF7970565u, 0x51BDCABBu,
    0xFF4642F1u, 0x50A30192u, 0x0A1B1C3Fu, 0x2CC73859u, 0x3AC17884u, 0x96CBBD55u, 0xC45C747Bu, 0xE5E9652Cu,
    0xC6AB6875u, 0x35C3A9CAu, 0xBB17026Cu, 0x7AF9F437u, 0x383E0584u, 0xC8FE2F25u, 0x65D4F1D8u, 0xD5BD1D4Du,
    0xC6EBE2FBu, 0xF57573E8u, 0xCCE0B8ABu, 0x21F9173Au, 0xAC0647CDu, 0x7A2AB973u, 0x02E054FFu, 0x46112165u,
    0xB2F821D5u, 0x77247B37u, 0x659720A4u, 0xB27D4C20u, 0x3B86CE46u, 0x6D26AE9Bu, 0x94E7641Du, 0xF6A4CB3Fu,
    0x22A063DFu, 0x427E89ACu, 0xCB98C246u, 0xBCB0315Au, 0x3A6824B9u, 0xB8B94970u, 0x93890CFCu, 0x2C7DD1D6u,
    0x12D56502u, 0xC02C09BAu, 0xB9E8C89Bu, 0x80F8ACBEu, 0xF0F88A0Bu, 0xC4864BA9u, 0xFA6A283Au, 0x79EFE55Au,
    0x03DDB929u, 0x32A78198u, 0x48BBB58Cu, 0xA9F3C773u, 0x3DAF595Cu, 0xD23479E0u, 0xB8CF37CBu, 0xB60FC0B2u,
    0xF85B8B7Du, 0xB132B787u, 0xAFB22A14u, 0x7DE70251u, 0x7E7E3411u, 0xB9A2400Du, 0xB3CAD9FCu, 0xB7004BD7u,
    0x01BF28FCu, 0xD310EEA8u, 0xDB46FD94u, 0x44DF560Au, 0xE20D6BE5u, 0xD807923Au, 0x3FB95AEBu, 0x934CE285u,
    0xC7AA960Au, 0xA9E50E96u, 0x0E42548Eu, 0x403F14C1u, 0x1B9B7345u, 0xA62BA702u, 0xB3B68CA0u, 0xA87F13C4u,
    0xD3956AB0u, 0x8BDFB6CCu, 0xFE222E6Du, 0x3BD12B57u, 0x928DF8EBu, 0xA59C7CF1u, 0x1017DD1Du, 0xEB258C54u,
    0x102B3C27u, 0x7E683EFDu, 0xF79489B2u, 0xC19A822Du, 0x0311D2D4u, 0xB813FA15u, 0x887E71DFu, 0x48B91C00u,
    0xA7A312CDu, 0xB547824Cu, 0x20A50C8Au, 0xAEFC3769u, 0x9D3320D4u, 0xE5375ACBu, 0xBF7982BDu, 0xF3470AD1u,
    0xDB708EFBu, 0x9796A1B4u, 0x280F1E17u, 0xBDC25821u, 0x7CA0DFBEu, 0x566E6487u, 0x07F6397Au, 0x894CE1EAu,
    0x06451CF5u, 0x684AE8B9u, 0x0E9E576Cu, 0xFCB6C8EFu, 0xF08AD62Cu, 0xC711B4D4u, 0xD283F1B1u, 0xEE3620BFu,
    0x682F2106u, 0xFDACBD32u, 0x6E1495F6u, 0xA69BE9DDu, 0x2BF56473u, 0x2DA48539u, 0x9C71E661u, 0x41ADFC84u,
    0x4B4EC65Du, 0x4C506396u, 0xC27CA064u, 0x78C8ED43u, 0x9C736BEAu, 0x13A54135u, 0x4CD17515u, 0x7588E362u,
    0x1E0E9AFFu, 0x5EEBAA1Eu, 0xD1ADE80Au, 0x09E3104Bu, 0xCB492DC8u, 0x9020BBD2u, 0xEA58E795u, 0x32E073A7u,
    0x4CE0FB65u, 0x9C54B86Cu, 0x01286709u, 0xD6A61CF3u, 0xC28C60B2u, 0xE769F4CCu, 0x622A2AFCu, 0xE3CC8C52u,
    0xFAA56415u, 0x774E8831u, 0xF0390646u, 0xF0FDFD66u, 0x8C369623u, 0xC4A5ECE8u, 0x0BBA4B87u, 0xF95D3AEEu,
    0x4B6FF354u, 0xE46C3AD6u, 0x7510D2B2u, 0x0C9176F5u, 0xD27825BCu, 0xDAFEF026u, 0x581496E3u, 0x4F3EA47Au,
    0xEE2685C4u, 0x1A3EB116u, 0x84AC93F7u, 0x5EFFE780u, 0x0800CECEu, 0xEE85850Bu, 0xE5CF6004u, 0x3A7A136Cu,
    0xFC5F1195u, 0x973DF90Du, 0x9459F36Bu, 0xE1C137A9u, 0x230F770Du, 0x4CDBD529u, 0x0E906474u, 0x4DD4784Du,
    0x6268110Du, 0xF7477BB2u, 0x38B0BBFEu, 0xD64C806Au, 0xDE060CDAu, 0x147C7433u, 0xFC2E52C2u, 0x18381081u,
    0x3053C78Eu, 0x721D4ED4u, 0x17141F7Cu, 0x6AD11101u, 0xD210862Bu, 0x83FE9CE6u, 0xF611900Au, 0x54B6A833u,
    0x8E84C6E2u, 0x4F60C09Fu, 0x701F3FD8u, 0xD8F6CC3Bu, 0x9B3184E6u, 0x3CC532A6u, 0xD523C96Bu, 0x848E07E0u,
    0x00177A89u, 0x12128CB4u, 0x989492F8u, 0x217E9D12u, 0x0B0C4179u, 0x830A9ACDu, 0xAB6EB6DAu, 0x21DE86ECu,
};
static const uint32_t d0[16] __attribute__((aligned(16))) = {0xC993D783u, 0xF4684FE2u, 0xD996D9FBu, 0x89AC197Du, 0xC21F765Au, 0x491BE1B8u, 0x191EFF2Fu, 0x01B8CD17u, 0xC7FB9DDEu, 0x6F3B0AC5u, 0xA97A7140u, 0x540F0846u, 0x0D54FCD1u, 0x435CA07Fu, 0xC056379Eu, 0xADE4FA53u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0xD4B4B54Au, 0xEB465072u, 0x474E1B84u, 0x913D990Du, 0xF48FFB3Du, 0x1C5C7CD0u, 0x9F55BEE1u, 0x7346430Bu, 0xA6EC53A4u, 0x3A17B0A9u, 0xC6BF6F8Bu, 0x13FFFE93u, 0x75489C5Du, 0x431AE08Eu, 0x1ACF5258u, 0xFB046B65u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xDE30C388u, 0xEBBF2F47u, 0x703CF7C4u, 0x2F9C9FBBu, 0x59873C4Bu, 0x7EC53E24u, 0x3AE5F678u, 0xD0B28939u, 0x050F922Fu, 0xBC14BE27u, 0x34D0328Au, 0xEA3DF1B6u, 0x29644BA0u, 0x59E36386u, 0x394609B1u, 0x87FD549Cu};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x6DCE747Bu, 0xD058EA45u, 0x1D600434u, 0xC7F37587u, 0xAD3B47E6u, 0xE0A6376Eu, 0x3EDCF2D5u, 0x00F0AD65u, 0x38C6E248u, 0x1275C3DAu, 0x98C24FB9u, 0xF13F5A41u, 0xFA4EB1ECu, 0x050FBF13u, 0xB36CBD88u, 0x2696BB87u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x2F310A59u, 0x21FCB547u, 0x49F2237Eu, 0xCE80608Du, 0x33500214u, 0xD3E55BA6u, 0xAF63D448u, 0xB943D985u, 0xAF1AE947u, 0x12F11735u, 0x6917DB18u, 0x7C7E918Cu, 0xFB192DACu, 0x326BDC90u, 0xD7B92F6Bu, 0x9AC2C8A6u};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x02F72552u, 0x5C2F05A1u, 0x2508C501u, 0x9246EAF2u, 0xCDDAEF7Du, 0xB4FDCB36u, 0xC3A75DB7u, 0xE52B7B1Cu, 0x2A67CD03u, 0x3CE4156Du, 0xA3783379u, 0x396EB508u, 0x5DBEA547u, 0xFFF8068Bu, 0x2F3E9FFCu, 0x19627612u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x188DE1C4u, 0x89F0C7F8u, 0xA17925C9u, 0x8CB56F22u, 0x713F0ECCu, 0x3B8CBCC7u, 0x18AFA431u, 0x50F474F4u, 0xF31A007Cu, 0x74C2535Au, 0x28772CA8u, 0xD9A366F0u, 0x1D4684D8u, 0x6C9C33F7u, 0xFD859ABDu, 0x20DA7FD6u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0xF7559163u, 0x5502F963u, 0xAFE10BCAu, 0x80404331u, 0x9B924017u, 0x2BCB9ADEu, 0x291E967Fu, 0xF9DCE8A3u, 0x031AB3C2u, 0x88D8DBC5u, 0x674960EDu, 0x855F0D59u, 0x114BF86Cu, 0xB90E5065u, 0xEEB7EB73u, 0xF24A9D44u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0xBA0E4D9Eu, 0xA751194Au, 0x261E9335u, 0x2FE882D9u, 0xA0BCADCAu, 0x25A3BCBDu, 0x94105450u, 0x0D8FB197u, 0xAFE570CAu, 0xAFFA4F4Au, 0xCA67F593u, 0x7D68AF5Fu, 0xB40D3BAFu, 0xBF7C30E0u, 0xDB71E8A4u, 0x99123EAFu};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0xF11B5A12u, 0x70E70C66u, 0x05842F2Fu, 0x97ED07B2u, 0x32BA8F79u, 0x4F2C49B8u, 0xE58E8753u, 0x35234DD7u, 0xBE004BD5u, 0x8940E326u, 0xE1FE9CC6u, 0xB9B1CD22u, 0x771DCCA3u, 0x01C55308u, 0xC02E1BBDu, 0xE1CB67F2u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0xA5833FD1u, 0x1D91A250u, 0x8E8C3EACu, 0x00A1ED86u, 0x042D03D6u, 0x1A544172u, 0xACD54475u, 0x3EE77616u, 0x2042D633u, 0xDE30FD4Fu, 0xEA08D376u, 0x3081E94Bu, 0x6359182Eu, 0x3CE645B4u, 0x646E0131u, 0x9901324Bu};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x5F1C03A2u, 0x1BBC7210u, 0xB59AECCAu, 0x9CAC331Eu, 0xB57A1D4Cu, 0x092550BDu, 0x6EE50532u, 0xB5DC5AC9u, 0x23EEB5BEu, 0x371E8A04u, 0x7331C630u, 0xFDF303DDu, 0x5A7E2CAFu, 0x9C3A317Eu, 0x448A4B36u, 0xF098ACFAu};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xCF8AF371u, 0x1CE3C4BAu, 0x6623F62Au, 0xAC7B836Du, 0xAB47212Du, 0x8D39A40Eu, 0xE9DB467Bu, 0xF20F7E73u, 0xC49E35FDu, 0x5EBAB734u, 0x8689C324u, 0x0BB79B89u, 0xAD0035ADu, 0x6BA3FFF7u, 0xBEF87828u, 0xE0447DBBu};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x91A196C6u, 0xF3657CF9u, 0x61AEE36Cu, 0x5E81B63Cu, 0xFD75779Bu, 0xE7605D67u, 0x2521C2ACu, 0x8969EB93u, 0xAAB7F5C6u, 0xF5177E72u, 0x87C7D889u, 0xD4245E11u, 0xBE846840u, 0x1EA121F0u, 0xCB78CB73u, 0xDCC73AAFu};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x5D837DE3u, 0x71B65C0Du, 0x4BE84219u, 0x8C939FE7u, 0xE8D9F4B0u, 0xF8D47ADEu, 0x894C62AEu, 0x8570867Du, 0x3A94C5E3u, 0xED750980u, 0x557D156Cu, 0x0B747BB5u, 0x0F1E2E32u, 0xA794F31Bu, 0x02FEF368u, 0x151F493Cu};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0xFC73A042u, 0xA5EF9DDBu, 0x7648EDB1u, 0xE9F2934Fu, 0xF8136D11u, 0x81A6582Du, 0x3F43E941u, 0x147968CFu, 0x1B64BA7Cu, 0x05020E73u, 0x6A824E13u, 0x1517DE27u, 0xDC8ADCE0u, 0xCB7A9223u, 0x8AE9C3D5u, 0xF2C84DD1u};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x16486119u, 0x117A2919u, 0x501C935Cu, 0xEAA489DDu, 0x8A166F56u, 0xA54F6479u, 0xDFAC74DCu, 0x79F0D261u, 0x3FBEC755u, 0x6796DDBEu, 0xC0888561u, 0xAFCDDDBCu, 0x54D2C03Eu, 0x08B9DEB0u, 0xE3329B07u, 0xA25F0062u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x4498F5A2u, 0x4493EA32u, 0x2C8017E3u, 0xAE2F9055u, 0x8D9C5DDBu, 0xE8B10AC9u, 0x90F5AA18u, 0x0007F676u, 0x56F3E221u, 0x3E4B4BB5u, 0x79F1E6AFu, 0xC9997801u, 0x6DBC5F7Au, 0x09EA8346u, 0xBA3E58E6u, 0xAC6F57E7u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x48791E2Du, 0xCAC52100u, 0x309F8B1Cu, 0x90A2E670u, 0x3AE531ECu, 0xA794DB64u, 0x4458B163u, 0xCCF0C536u, 0x81B08B9Du, 0x09EE5289u, 0x18C1617Fu, 0x70579208u, 0x4017F4B1u, 0xDE8D25EBu, 0x581D5614u, 0x0C037F8Du};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x25D5F49Au, 0x407DBF32u, 0x5FA8E762u, 0x72C667CAu, 0x4DD5B315u, 0xEB1FCDC0u, 0x27469E16u, 0xA81ACE7Bu, 0xF9AF774Du, 0xEE7267F5u, 0xC5C810EAu, 0x94080F61u, 0xE7C246F0u, 0xCC222778u, 0xAF56A373u, 0x202A38A2u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0xAB53DE20u, 0x3ADD5BF4u, 0x113324FBu, 0x67471A2Au, 0x7B68BB91u, 0xEA1939AFu, 0x86D20387u, 0x53BB1B0Au, 0xA8CA87AAu, 0xBC164D97u, 0x915F9765u, 0x5FB5DD3Au, 0xD1B1EC3Du, 0x7A951C54u, 0x4DBCA7FEu, 0x3F193F2Bu};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x1ADF4E91u, 0xC582798Eu, 0x98E9688Du, 0x4ED9FB3Au, 0x3DCE4777u, 0x0D24E02Fu, 0x846784BDu, 0xC1047A6Du, 0x7AE011ECu, 0xCBF14B1Eu, 0xD8107C3Fu, 0x33A96952u, 0x429161D5u, 0x8102D1B8u, 0xC05329E2u, 0x655C504Cu};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0x3E34EB20u, 0x73F7A578u, 0x7CC4B20Au, 0xD75A7EFDu, 0xEFAE7931u, 0xED9AA6E7u, 0x8B7B893Au, 0x48525377u, 0x30BC46E1u, 0x3D307F52u, 0x6DE92860u, 0x54CD3BF0u, 0xD25D421Bu, 0x9BACC280u, 0x15E0902Bu, 0x82CD3761u};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0xB05211F6u, 0x84B482A0u, 0x7924564Eu, 0x0AFA2ADAu, 0xC53E9B66u, 0xA31F5A15u, 0xE747FDE0u, 0x4D372E11u, 0x7DBD5DBBu, 0x30F848B7u, 0x5DED5939u, 0x554157FEu, 0xCD59B669u, 0x97924F81u, 0x123655C8u, 0x44E3B0D9u};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0xE70F64E7u, 0x9F63E119u, 0xD8A00AADu, 0x495B768Bu, 0xCE4CD581u, 0x7DEB4E86u, 0xDEADC78Bu, 0xE0E5EAE3u, 0xFD2E17A9u, 0x785C706Fu, 0xB43FF503u, 0x0E826AB8u, 0x652D3468u, 0x492A88E9u, 0xCAFE230Bu, 0xD46257F8u};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0xB69EE61Au, 0xD83B5190u, 0xF29EC2F1u, 0x4DD130A8u, 0x06AF0AF9u, 0x90E359D4u, 0xFE75F1C2u, 0x224B4E10u, 0xEC1F5AE7u, 0x45D159AAu, 0xE9A0592Bu, 0x4E04CD97u, 0xB7B07F9Cu, 0x839954E5u, 0x8450A61Eu, 0x6D4B0D04u};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0xCF0FDB6Eu, 0x3C341E44u, 0x17FE6027u, 0x9EE07767u, 0x0B5A8B59u, 0xCBD2A040u, 0x3070EDB7u, 0xA49ABB3Au, 0xE7BC14B5u, 0xA8E5573Du, 0x9BF0BAAEu, 0x573E1673u, 0x902B8B2Cu, 0x09B0FB09u, 0xBC973671u, 0x36B9B87Fu};
static const uint32_t d27[16] __attribute__((aligned(16))) = {0x6ACB241Bu, 0xC00E7E7Cu, 0x19902B18u, 0x4BB3C9D1u, 0x4EB5A8ADu, 0xF2DBFB6Au, 0x16012F9Eu, 0x9D6227E5u, 0x083693A2u, 0x347A43E3u, 0x62E91681u, 0x944E12E0u, 0xDC1E921Fu, 0x38DBB388u, 0x9B08B0FEu, 0x340462B2u};
static const uint32_t d28[16] __attribute__((aligned(16))) = {0xF8069D88u, 0xFD037894u, 0xE13E86D8u, 0x39C212A9u, 0x985F7B33u, 0xB06D5FA8u, 0xE451C54Eu, 0x70F7AE9Du, 0x4139FE7Du, 0x2B562430u, 0xC7F5D4D2u, 0x4F118B10u, 0x3F6462F2u, 0x5E33320Au, 0xAEDDC807u, 0x04CB8EB2u};
static const uint32_t d29[16] __attribute__((aligned(16))) = {0xBF503D46u, 0xD20C6EE1u, 0x1E6E8D74u, 0xD6200BD8u, 0x6EB5A17Fu, 0xFCCB215Fu, 0x96A84F1Bu, 0xDABD207Au, 0x0E82DA9Bu, 0x40DC370Du, 0x949B8629u, 0x553359DAu, 0x9F62037Fu, 0x3BC844CAu, 0x2F5B7356u, 0xB550382Fu};
static const uint32_t d30[16] __attribute__((aligned(16))) = {0x6776E7DEu, 0x56824F89u, 0xB6B13A61u, 0xB57DBBC5u, 0x94F5EF3Eu, 0x37E93E8Eu, 0x197D7D06u, 0x3BDBD94Fu, 0x305CA7E0u, 0x58140480u, 0xB0EFEF7Eu, 0x915DC780u, 0xACA27571u, 0x83AAE86Cu, 0x465A39D7u, 0x525C74CBu};
static const uint32_t d31[16] __attribute__((aligned(16))) = {0x43D4A518u, 0xE71220ADu, 0xB9F5BA24u, 0x912C2DC7u, 0xB6A9CDBDu, 0xD11F7164u, 0x70A7FC29u, 0x37DE8799u, 0xF73A6AACu, 0x53CF1047u, 0x27911131u, 0xD141F148u, 0xDFA676C4u, 0xE9A8B981u, 0x95252167u, 0xE3E8DC75u};
static const uint32_t d32[16] __attribute__((aligned(16))) = {0x37022FDDu, 0x2DBCF20Cu, 0xD60A0696u, 0x0EF39F0Du, 0xF1F0870Au, 0xBD87B5D9u, 0x1C873DACu, 0x81CCC894u, 0xF2FE6AE2u, 0xCFEFA92Bu, 0x6FF433DFu, 0x19910C5Bu, 0x4C4AC568u, 0x7DB32BA2u, 0xDF1D2D8Au, 0x59930E16u};
static const uint32_t d33[16] __attribute__((aligned(16))) = {0x12F0B6D1u, 0x23613332u, 0xFE3D4AB6u, 0x53DBAA97u, 0x221E21CBu, 0xB8BD4359u, 0xA9DC6BF2u, 0x38B3E58Bu, 0x9357CB13u, 0x70A30A1Bu, 0xF052DD91u, 0x90EE23AFu, 0xF71A6308u, 0x69A0A0A0u, 0xC961B272u, 0x3BF5B70Au};
static const uint32_t d34[16] __attribute__((aligned(16))) = {0x76536B7Fu, 0x19A258BEu, 0xB607B8F0u, 0xFCB100D5u, 0x8A9B4C88u, 0xFFE2C447u, 0x6CE797C4u, 0x25A83806u, 0xE19ADDFAu, 0xCA9986BDu, 0xA5B1B3ECu, 0xE0174C9Cu, 0x2ADDCB2Eu, 0x208FBFAAu, 0xDBC47B7Fu, 0xABC472FEu};
static const uint32_t d35[16] __attribute__((aligned(16))) = {0xEEE20B38u, 0xCF35DF31u, 0x2B4BAED3u, 0xB4257638u, 0xB75D0ED0u, 0xA1B63A2Eu, 0x4ECCA06Au, 0x583F3A45u, 0x6FAC7D62u, 0xD3A88B35u, 0x6770BD58u, 0x5B0B8CCEu, 0xC88DF984u, 0xD5DCD3F6u, 0x6DB3684Eu, 0x76390299u};

int main(void)
{
    /* ---- CASE 01 [normal] tile day du: M=4, K=16, base=+0x100, stride=16 ---- */
    ct_set(0, d0);  /* tr0 ngau nhien */
    ct_set(3, d1);  /* tr3 ngau nhien */
    ct_set(1, d2);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 256u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0462802b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae8 tr0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[1]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] stride = 32 (giua cac hang co khoang trong), base=+0x200 ---- */
    ct_set(0, d3);  /* tr0 ngau nhien */
    ct_set(3, d4);  /* tr3 ngau nhien */
    ct_set(1, d5);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 512u; register uint32_t b_ asm("t1") = 0x00000020u;
      __asm__ volatile(".word 0x0462802b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae8 tr0, (t0), t1 - base +0x200, stride 32 */
    ct_dump(&ct_out[129]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] tile chua day: M=3, K=8, base=+0x340, stride=24 ---- */
    ct_set(0, d6);  /* tr0 ngau nhien */
    ct_set(3, d7);  /* tr3 ngau nhien */
    ct_set(1, d8);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1004002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 8 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 832u; register uint32_t b_ asm("t1") = 0x00000018u;
      __asm__ volatile(".word 0x0462802b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae8 tr0, (t0), t1 - base +0x340, stride 24 */
    ct_dump(&ct_out[257]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] K=5: hang co 1 word day + 1 byte le ---- */
    ct_set(0, d9);  /* tr0 ngau nhien */
    ct_set(3, d10);  /* tr3 ngau nhien */
    ct_set(1, d11);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 5 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1024u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0462802b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae8 tr0, (t0), t1 - base +0x400, stride 16 */
    ct_dump(&ct_out[385]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] K=3: chi 3 byte dau moi hang ---- */
    ct_set(0, d12);  /* tr0 ngau nhien */
    ct_set(3, d13);  /* tr3 ngau nhien */
    ct_set(1, d14);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 3 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1152u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0462802b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae8 tr0, (t0), t1 - base +0x480, stride 16 */
    ct_dump(&ct_out[513]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] stride = 0: moi hang dung chung 1 dia chi ---- */
    ct_set(0, d15);  /* tr0 ngau nhien */
    ct_set(3, d16);  /* tr3 ngau nhien */
    ct_set(1, d17);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1280u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x0462802b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae8 tr0, (t0), t1 - base +0x500, stride 0 */
    ct_dump(&ct_out[641]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] base o cuoi vung 2 KB: +0x7C0..+0x7FF ---- */
    ct_set(0, d18);  /* tr0 ngau nhien */
    ct_set(3, d19);  /* tr3 ngau nhien */
    ct_set(1, d20);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1984u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0462802b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae8 tr0, (t0), t1 - base +0x7C0, stride 16 */
    ct_dump(&ct_out[769]);
    ct_out[0] = 7;

    /* ---- CASE 08 [edge] M = 0: tile rong -> khong truyen du lieu ---- */
    ct_set(0, d21);  /* tr0 ngau nhien */
    ct_set(3, d22);  /* tr3 ngau nhien */
    ct_set(1, d23);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 0 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 256u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0462802b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae8 tr0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[897]);
    ct_out[0] = 8;

    /* ---- CASE 09 [edge] K = 0: hang rong -> khong truyen du lieu ---- */
    ct_set(0, d24);  /* tr0 ngau nhien */
    ct_set(3, d25);  /* tr3 ngau nhien */
    ct_set(1, d26);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 0 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 256u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0462802b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae8 tr0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[1025]);
    ct_out[0] = 9;

    /* ---- CASE 10 [edge] vuot gioi han M=9, K=20 -> illegal, khong truyen du lieu ---- */
    ct_set(0, d27);  /* tr0 ngau nhien */
    ct_set(3, d28);  /* tr3 ngau nhien */
    ct_set(1, d29);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2004802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 9 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x100a002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 20 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1536u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0462802b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae8 tr0, (t0), t1 - base +0x600, stride 16 */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    /* ---- CASE 11 [edge] thanh ghi chi so lon nhat tr3, thanh ghi khac giu nguyen ---- */
    ct_set(0, d30);  /* tr0 ngau nhien */
    ct_set(3, d31);  /* tr3 ngau nhien */
    ct_set(1, d32);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1792u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x046281ab" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae8 tr3, (t0), t1 - base +0x700, stride 16 */
    ct_dump(&ct_out[1281]);
    ct_out[0] = 11;

    /* ---- CASE 12 [edge] do rong e16 (d_size = 01) chua ho tro -> phai bi bo qua ---- */
    ct_set(0, d33);  /* tr0 ngau nhien */
    ct_set(3, d34);  /* tr3 ngau nhien */
    ct_set(1, d35);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1008002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 16 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 256u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0462842b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae8 tr0, (t0), t1 [d_size=1] - base +0x100, stride 16 */
    ct_dump(&ct_out[1409]);
    ct_out[0] = 12;

    return 0;
}
