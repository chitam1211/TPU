/* =============================================================================
 * Test C lenh : mlce32
 * Nhom lenh   : Load/Store tile (load, ma tran C, e32)
 * Cu phap     : mlce32 md, (rs1), rs2
 * Ngu nghia   : reg[r][...] <- mem[base + r*stride ...]; rs1 = base, rs2 = stride hang (byte)
 *               so hang = M, so cot = N (e32), toi da 16 byte / hang
 * Danh sach case:
 *   01 [normal] tile day du: M=4, N=4, base=+0x100, stride=16
 *   02 [normal] stride = 32 (giua cac hang co khoang trong), base=+0x200
 *   03 [normal] tile chua day: M=3, N=3, base=+0x340, stride=24
 *   04 [edge  ] N=1: moi hang chi 1 phan tu 32-bit
 *   05 [edge  ] M=1, N=2: tile 1 hang x 2 phan tu
 *   06 [edge  ] stride = 0: moi hang dung chung 1 dia chi
 *   07 [edge  ] base o cuoi vung 2 KB: +0x7C0..+0x7FF
 *   08 [edge  ] M = 0: tile rong -> khong truyen du lieu
 *   09 [edge  ] N = 0: hang rong -> khong truyen du lieu
 *   10 [edge  ] vuot gioi han M=9 -> illegal, khong truyen du lieu
 *   11 [edge  ] thanh ghi chi so lon nhat acc3, thanh ghi khac giu nguyen
 *   12 [edge  ] do rong e16 (d_size = 01) chua ho tro -> phai bi bo qua
 * Ghi chu     : Vung nho 2 KB: ct_src (du lieu ngau nhien, hang so).
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

uint32_t ct_out[1537] __attribute__((aligned(16)));
static const uint32_t ct_src[512] __attribute__((aligned(16))) = {
    0x23EBD890u, 0xA918F11Bu, 0xF984C6BAu, 0xE25DD5DEu, 0x44E002F4u, 0x9CEE7DEBu, 0x47B315F7u, 0xC233EF11u,
    0xA54D953Du, 0x45EE0B19u, 0xB8A8BEB5u, 0x68B43736u, 0x58087F33u, 0xC30F446Fu, 0x67178348u, 0x2D0A7CAAu,
    0xE792566Eu, 0xD72AA452u, 0x97EF950Bu, 0x53711630u, 0x210A45C3u, 0x3BAEE932u, 0x68225516u, 0x06984530u,
    0x38E33B54u, 0xA2678D11u, 0xA015E8C1u, 0x022E0A0Cu, 0x45723C77u, 0x8701FF4Eu, 0xFD5DFF2Au, 0x1A9EF6F2u,
    0xFD1CB442u, 0xEB04BF27u, 0x2039FF7Fu, 0x39170332u, 0x210A9C6Au, 0x9F687378u, 0x8D30CCC1u, 0x572082B7u,
    0x5BE3AF9Bu, 0x8C1D7416u, 0xA639DD32u, 0xDCB5C998u, 0x957926DEu, 0x8543E900u, 0x0F6545A0u, 0xC4427D52u,
    0xE5F0BC14u, 0x8900A602u, 0xA216BF14u, 0x8AA95810u, 0xF565802Bu, 0xB0F33181u, 0xC305F617u, 0xAC70CBAFu,
    0x8BEAFED6u, 0xEA0B6262u, 0xA5603D89u, 0x400642F7u, 0xA48AF773u, 0xA29D9308u, 0x831DBFCEu, 0x05632058u,
    0x05D0CA60u, 0xED3536F2u, 0xD28521F5u, 0x06E3E390u, 0x1D15CF76u, 0x0F77A3D5u, 0xFCD90052u, 0x097FE3B3u,
    0x2C1C38B8u, 0x507E1C3Eu, 0x1BD53323u, 0x93B3DC73u, 0x56277D8Cu, 0xB3930051u, 0x76B3D8EAu, 0xF6D3BEF5u,
    0x5575C537u, 0xB814E3B2u, 0x0CBA4C0Bu, 0xDC834548u, 0xB51319A4u, 0xED7C57B8u, 0xC18A95B1u, 0xA159ABBAu,
    0x4E354F93u, 0x66C33E45u, 0x03675E2Fu, 0x0BA7AEAAu, 0xB844D1A2u, 0xB02E61E3u, 0x2B401F8Cu, 0x27263CA1u,
    0x63D605AEu, 0x70D68946u, 0xB2678ABFu, 0x2D2E75CBu, 0xAEE9D3B1u, 0x94006774u, 0xBC6E9430u, 0x32C18FA3u,
    0x824D7CAAu, 0xC6132735u, 0x229C6A76u, 0x2C4A628Fu, 0xE6EF9578u, 0x129F1D56u, 0x3E060475u, 0x21D73BD9u,
    0x7A0C3E3Bu, 0xD6B2A0B8u, 0x1B9FA23Eu, 0xF8356E9Du, 0x8C59D11Du, 0x3EFCFEB6u, 0xDE820ABEu, 0xBAB0A5E7u,
    0xBA7130C3u, 0xAEE36598u, 0xCD21B6E0u, 0x34B3D074u, 0x210E0B40u, 0xCBA606F4u, 0x12A13705u, 0x62DA9F73u,
    0x72C5E307u, 0x73B4C78Du, 0x745F9476u, 0xE8C9D9F0u, 0xB3249E9Fu, 0x55AF3161u, 0x67A8D362u, 0xBF7DB02Fu,
    0x5616363Eu, 0x1752A10Fu, 0xB427105Eu, 0x9174AD78u, 0xADE81A6Eu, 0xB1E3AD74u, 0x62FCA194u, 0x9F6709D3u,
    0xEE16CEA9u, 0x3AC80AEAu, 0x85213D54u, 0x8E9AE0B4u, 0x5384DDAEu, 0x9D344085u, 0x394580F2u, 0x0C241417u,
    0x948EFFEFu, 0xC1000B36u, 0x896489C3u, 0x1899C966u, 0x364264E9u, 0xD602F644u, 0x4DA975D8u, 0x892AE480u,
    0xFEBCFCA8u, 0x04809406u, 0x9CEDB36Au, 0xCA930C43u, 0xBC783F56u, 0xDF653C78u, 0x6E325760u, 0xEECAB65Eu,
    0x233209FEu, 0x69456CE7u, 0xBAA05859u, 0xE85B50BAu, 0xA6AE974Eu, 0x35F578F2u, 0x86690079u, 0x9C3757D8u,
    0xE884F61Bu, 0xAE50EDFEu, 0x1CD2AA02u, 0x5328A883u, 0x129B1F6Eu, 0x253BAC94u, 0x352B7BDCu, 0x9EFBB576u,
    0x13557989u, 0x9DA01C26u, 0x854B4FA2u, 0xDC305011u, 0x8D000A62u, 0x96984354u, 0x864512D9u, 0xCC06297Eu,
    0xB0584F20u, 0x4BE608E1u, 0x69AB3693u, 0xF0A1823Du, 0x7CCB5514u, 0xD2683B0Eu, 0xACF4AAA0u, 0x8591DFF6u,
    0x9B43B7C9u, 0xDF47955Eu, 0x138BA990u, 0x002FE9E5u, 0x7548F033u, 0x1BAECD54u, 0x9CD4424Bu, 0x00607380u,
    0x7495C3E2u, 0x51EBF94Du, 0xA3900D0Eu, 0x878B30A2u, 0x23A8024Cu, 0x5EE4B0B9u, 0x19677970u, 0x9A10BBEFu,
    0x77692AA1u, 0x2901390Au, 0x79586430u, 0x69156F75u, 0x150ACAF0u, 0x1677C515u, 0x856DD84Cu, 0x912AC9AFu,
    0x96DD09DEu, 0x98187C1Cu, 0xFF003846u, 0x7A66236Eu, 0x9FB26583u, 0x8E0DBD42u, 0xE9E6E48Du, 0x82A726CBu,
    0x459F0666u, 0xF76B4606u, 0xC930B35Cu, 0xE359FBD8u, 0x72CBFB8Bu, 0x09C681A4u, 0xEF0BF3F6u, 0x07A3D712u,
    0x410EC6DBu, 0x70A4B329u, 0x6EDD74E3u, 0xFBE6164Bu, 0x46A92FF4u, 0xD1E3EF48u, 0xBD46889Cu, 0xAAC60980u,
    0x4230C403u, 0x338363D4u, 0x4596095Eu, 0xECDD44D4u, 0x4F3352B5u, 0x2F645622u, 0xD64EBBE1u, 0x0C935AF4u,
    0x0A8AF3AFu, 0x020AD178u, 0x9D2F6C16u, 0x0D358EE4u, 0xBA89C875u, 0x71AA771Fu, 0xB7D71B2Au, 0x535BBA55u,
    0xFEEDCCC0u, 0x3D22E7C7u, 0x7136F45Du, 0x6BCB5DB6u, 0xBDD102D1u, 0x2E38A85Du, 0x90DB5896u, 0xC0E811A7u,
    0xD71405D0u, 0xEE984DF0u, 0x2CD6DF6Au, 0xEC644F3Eu, 0x008572F5u, 0xD207D765u, 0xE964E1A7u, 0x3E1EE1C9u,
    0x69464295u, 0x6E554844u, 0x31254406u, 0x4904A579u, 0xB7D17E47u, 0x17788167u, 0x246B9E57u, 0x724A921Bu,
    0x954BFD29u, 0x2A859950u, 0xA99281E2u, 0xE573C19Du, 0xB0DDE9D9u, 0x0C9E2702u, 0x29B7DEBBu, 0x8715869Cu,
    0x7BC133C5u, 0x0D4D81B7u, 0x7F2E36C9u, 0xABB27422u, 0xBC2EC382u, 0x3AD377FBu, 0xC2109573u, 0x3AF365CAu,
    0x631AAB64u, 0xC9CB01C5u, 0x535F84AEu, 0x23D5F14Eu, 0xF292542Eu, 0xC5C0462Eu, 0xE0236E19u, 0x16DC535Fu,
    0xCFEAF607u, 0x58E47CB3u, 0x63477092u, 0x1A431334u, 0x4F5EC08Eu, 0x3FE4BD1Du, 0x96FDE15Cu, 0x986DF6F4u,
    0xF589C9DCu, 0x2C144E69u, 0x88DAABEAu, 0x4C936D6Du, 0xE1E2BFD9u, 0x97A60F08u, 0xDFD16199u, 0x555E8CFCu,
    0x88A557C5u, 0x7CC84E0Au, 0x3BEA3109u, 0x21639C43u, 0x3CDB7DCAu, 0x4C3CB064u, 0xD6B1E550u, 0xC2E400A5u,
    0xAC0060A0u, 0xF73B27E5u, 0x58D76E24u, 0x65AD5375u, 0x122BAB3Du, 0x41D8B909u, 0xFF240F5Eu, 0xEC10418Du,
    0x97D622D2u, 0x5A05F36Bu, 0xD5AB0B1Eu, 0x248261C7u, 0xED4F308Cu, 0xED9C0355u, 0x8F5CB904u, 0x17404B4Fu,
    0xF05D3F13u, 0xC9365A3Cu, 0xE148ACF4u, 0x5F5B9F40u, 0x4B13F01Bu, 0x33319E8Cu, 0xCF653993u, 0xBF3E679Fu,
    0x00286C68u, 0x577BA71Cu, 0x257CD5E4u, 0xA516728Bu, 0x66A750D5u, 0x3EAF5A56u, 0xB1D38AE4u, 0xEB602455u,
    0x0EBA7602u, 0x8F4BE5E5u, 0x0582873Fu, 0x5FF45FFCu, 0xB7D83D3Au, 0xB7326530u, 0x81847020u, 0x06084B22u,
    0x56ADC38Cu, 0xD5854DEAu, 0x6E9A3DADu, 0xD1AACAE2u, 0x241C29E2u, 0x7D8904E5u, 0xBBAA9644u, 0xCF809F5Au,
    0xD4312123u, 0x55335DCCu, 0xE9DBDD87u, 0x0306C0F7u, 0x0D687BCCu, 0x640DA348u, 0xA16889DDu, 0xC297FDA9u,
    0xD34EAAE2u, 0x3526CB01u, 0x96ECA6BBu, 0x7ED875F9u, 0xF1F743EEu, 0x4881E623u, 0x370A48C6u, 0x77760DF7u,
    0x9BDB4C47u, 0x8E16B9A8u, 0xF0C3B37Fu, 0x133D0520u, 0x267DC079u, 0xB99FA3F4u, 0x4C595FA1u, 0x0F53BEA6u,
    0xFB9BE0D7u, 0x8A65F462u, 0xB23F282Du, 0x8EBA5210u, 0xFC5E8508u, 0xED5AAEA3u, 0xF0B967B3u, 0xFC400121u,
    0x96E7E522u, 0x92E8EB48u, 0x79C8DB8Eu, 0xEE1B2A3Bu, 0xDD2526EDu, 0x819EE47Fu, 0xC2AA91E3u, 0xFAE3C6BEu,
    0xBEE907C6u, 0x9BD0EC7Au, 0x752A446Bu, 0x19BA332Bu, 0x43AA55A9u, 0x4A57F7E9u, 0x887D4FCFu, 0x8ABDF9DAu,
    0x29B0DA16u, 0xCF4E4FE1u, 0x134BA115u, 0x1D65F088u, 0x4C213242u, 0x728E4FA7u, 0xDCF55D79u, 0x6CE974FAu,
    0x1FB2A8C8u, 0x97B0AE7Eu, 0x474139C8u, 0xC5BBAD08u, 0xA7D6BE9Fu, 0xE5E149E8u, 0x68ED4776u, 0x39E7DEB1u,
    0x8B300049u, 0x90E935DBu, 0xC0FC45C7u, 0x2FD75A1Cu, 0xFDA95CBCu, 0xE5D0FAF4u, 0x667530FAu, 0x7C4853F1u,
    0x1C2727C5u, 0x28FB94F1u, 0x2624FA3Fu, 0x072CA9B1u, 0x50DE6A63u, 0xE9456F67u, 0x25716BAAu, 0x42749B35u,
    0xE8496B5Fu, 0xD4E684B2u, 0xBED3C9ECu, 0x146C8E27u, 0x2AC494ECu, 0xA4F09E90u, 0x5EB6CCACu, 0x82985220u,
    0xA22A4D97u, 0x140F7E92u, 0x0FB4E6BBu, 0x29F9CE21u, 0x83B9B51Fu, 0xB28B2FE1u, 0xD9B140DEu, 0xA3FFD5A3u,
    0x2E15FFFFu, 0xB0499726u, 0xED85B117u, 0xAFC36358u, 0xDA80DDA4u, 0xC1EB61F8u, 0x33A0660Eu, 0x9E597268u,
    0x898A599Fu, 0xC7D63D47u, 0xD91671B7u, 0x09BAD30Au, 0xA632A66Du, 0x0EF647DEu, 0x81D562E1u, 0x226EFCD3u,
    0xB94E5B83u, 0x4A63277Du, 0x0BA2CF91u, 0x68F5AF35u, 0xCFC2E8D2u, 0xA269FD64u, 0x35D7079Bu, 0x71062335u,
    0x7AD61BCCu, 0xA1E251C6u, 0xBC278825u, 0x79BB4DF6u, 0xD1D4B7E8u, 0xED02900Au, 0x01327B7Eu, 0xE8D0374Au,
};
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x268FD0BAu, 0xCF56F04Eu, 0x35D1F447u, 0xF087B55Bu, 0xC4166A93u, 0xA07F5BFEu, 0xDCC83440u, 0x453585D7u, 0xF3A5D157u, 0x403EDE99u, 0xA9324412u, 0xBA87B1B5u, 0x32D78C12u, 0x676A404Au, 0x5DC0FD78u, 0x99B3DF40u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x6BC37E77u, 0x02862D05u, 0x86401473u, 0xDD860B72u, 0xD192B753u, 0x580C011Du, 0x336C0FAEu, 0x0D09D71Du, 0x206C7560u, 0x69E50BD3u, 0x73963E7Bu, 0x29A3FCA8u, 0xDD1A2AA6u, 0x9865CA0Fu, 0xAF81B686u, 0x7CAC2CE0u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x1BFB7AD9u, 0xAE234111u, 0x73FDD2B0u, 0xE0BDBD33u, 0xBDB29E91u, 0x102BF584u, 0xED3C1C2Fu, 0xAAD579F4u, 0x3488E323u, 0x32D99C3Bu, 0x38407717u, 0xB25464ABu, 0xBF607896u, 0x75CAA11Du, 0x4B2E305Bu, 0x180DC2EEu};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0xCB29077Bu, 0x049A94DAu, 0xBACBB16Eu, 0xB128DC4Bu, 0x8895591Fu, 0x3BBA23FFu, 0x4F2D6640u, 0x3C78C44Du, 0xA75F9D7Au, 0x54E3A89Eu, 0xD74D54ACu, 0x3CA9AB9Au, 0xD2E7F5E3u, 0xE6DDC920u, 0x6F12E9FDu, 0xFFC5C5F0u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0xBDD0E19Cu, 0xC5E2BC6Du, 0x73C69286u, 0x59FE9F20u, 0xE17E835Du, 0xF6906B44u, 0x07F2BE54u, 0xC5345519u, 0xAE4EADACu, 0x73E877EEu, 0x3F726799u, 0x4990D65Du, 0x8FCD5855u, 0x7EC85D13u, 0x8E7AC129u, 0x714C4414u};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x7A6D3A64u, 0x2B881C7Fu, 0x575DFFE0u, 0x77B8AC71u, 0x6353DFADu, 0x1B24B9E1u, 0xE71A5FE8u, 0x445B8160u, 0x56EE8E73u, 0x843469B1u, 0x39D7C13Cu, 0x3FBCF7AFu, 0x2C230C7Au, 0xE9B0CBAFu, 0xD8FAE481u, 0x6E4E8F4Fu};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x967AD3E1u, 0x5B748390u, 0x9FB1112Cu, 0xE09F6F04u, 0xC2E7880Au, 0x563E0304u, 0x5A29C6FAu, 0x48B116DBu, 0x06AEFA93u, 0x9A02B671u, 0x8E58922Du, 0x3DD26C57u, 0xE674DA7Au, 0x4A6845D1u, 0x71C46722u, 0x556D4F34u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0xA222C465u, 0xF401C5E0u, 0xDBE5757Eu, 0x129A16F1u, 0xE0586E1Au, 0xAE59D75Du, 0xEC244521u, 0x27B807BFu, 0x01A2984Au, 0x874020E8u, 0x9057EB2Au, 0xE891BCCDu, 0x1FD49711u, 0xECA026C5u, 0x0100E743u, 0x2375E587u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x0FC46F81u, 0xFADA8153u, 0x9AC9A0F5u, 0x5B476583u, 0x2BABE2B4u, 0x419962DCu, 0xD3A5F7D6u, 0x8A4A25C9u, 0x383578D1u, 0xA5368C2Fu, 0xD7801C2Cu, 0x18158565u, 0x5E1B13CFu, 0xC1A9B435u, 0x79CFB315u, 0xDF175644u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x3A1B05C0u, 0xD6D20AD5u, 0x7AE13EB6u, 0x3E959DCBu, 0xD69A4B45u, 0xC35F76DFu, 0x631F0C20u, 0xAABD7ADDu, 0x391347C1u, 0xBC73474Fu, 0xB633651Fu, 0x773E532Bu, 0x5EA76C13u, 0x08FFB55Bu, 0xAA408057u, 0xD4996DB1u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0x69013871u, 0xCC6A61DFu, 0xB0DD6D22u, 0x07ECA147u, 0x2A3FD8F0u, 0xD0A44273u, 0x9B24DEF0u, 0xBAE72A79u, 0x9B7F712Fu, 0x467EF399u, 0xA931A71Du, 0x55C46ED5u, 0xFC61E089u, 0x46984DD4u, 0x078AAC51u, 0xB101729Eu};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x10274F69u, 0xE13E8513u, 0xB02A8BFFu, 0xF6ADA43Fu, 0x716AA89Cu, 0xB3BC0C05u, 0x645A1BDCu, 0x80A7EA6Bu, 0xE2C27605u, 0xF22108E2u, 0xFD096102u, 0x11B2F433u, 0xEEFE0E7Du, 0x0C1C5572u, 0x2E287E35u, 0x1BE4B6F4u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x7441E001u, 0x6E6723F9u, 0x1C2E5B63u, 0x9EB3A4EFu, 0x9684B126u, 0xBD8CA33Cu, 0x127EF4C1u, 0x9652B056u, 0x68B0505Du, 0x966B08CEu, 0x1B70B5C3u, 0x6FFE531Bu, 0xF2636EDEu, 0x8B24EFDCu, 0xBEA1BC78u, 0xD09814E3u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x0D617142u, 0x79985328u, 0x7C53F41Cu, 0xDCCF4B6Fu, 0xD87E3FC0u, 0x14F8285Bu, 0xC7E921BBu, 0x7575916Au, 0x57C44717u, 0xA1AD07ADu, 0x1B94481Fu, 0x8F63E000u, 0x6E9467EAu, 0x1B9BD930u, 0x45E9B234u, 0xC8715894u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0xE2F69C7Du, 0x9C719A02u, 0x2F715FA3u, 0x6DC31BACu, 0x3C08D45Du, 0xC8C04545u, 0x01A5BC76u, 0xFFEE0BCBu, 0x709CC0D6u, 0xF7D7411Au, 0x9D45DC2Eu, 0xBA6D772Du, 0xD7EF116Au, 0xD9438898u, 0x1FFC5F00u, 0x4B6DD56Eu};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x581DAF6Eu, 0x65CA9AC3u, 0xDB974EA8u, 0x373425E1u, 0x6691A685u, 0x739E6C40u, 0x50B94E8Cu, 0xC675EFB7u, 0x2EFE8F45u, 0xC9A0DA76u, 0x491F3E83u, 0x3202F938u, 0xBE226AEDu, 0x470DD241u, 0xFBD25FB1u, 0x96A80BDCu};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x269A26D5u, 0x1381C7C1u, 0x4F1D0505u, 0x4F527A94u, 0xFA0EC2B7u, 0xE91D3B99u, 0x82E2EBABu, 0xBE76C206u, 0x69737EA0u, 0x384FCD77u, 0xE7340865u, 0xF1B84FDAu, 0x0BC657D7u, 0x2A67390Eu, 0x079ECF75u, 0x49C09034u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x13EBBB86u, 0xDA64EA61u, 0x9230B39Bu, 0x7282E47Cu, 0x89027A2Cu, 0x8371A076u, 0x50410EAEu, 0xF9C00953u, 0x5075AFD7u, 0x544147A3u, 0xAE61A9D4u, 0x181C21D1u, 0xCEFFA057u, 0x8A8E5EA4u, 0x730F1559u, 0x894C5CDDu};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x441A4F6Du, 0xDC94DE07u, 0xD263A0FDu, 0x8C2F1007u, 0x1834F83Cu, 0x1D29C2BFu, 0x5B1B66FDu, 0x0DC353DCu, 0xE094F7ABu, 0xA866CB80u, 0x6EB6FC7Eu, 0x3D1B0021u, 0x805F91B3u, 0x34C77999u, 0x244CFDD5u, 0xC323E23Cu};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x0ABD4902u, 0x5296A967u, 0x442BB307u, 0x01DB881Au, 0x5914B75Bu, 0x59BD2C9Fu, 0xBC3E4559u, 0x1F466C64u, 0x02D9BA50u, 0xF3AE05B5u, 0x61870560u, 0x77F75D8Cu, 0x94AB90C0u, 0xED774E62u, 0x02A8A526u, 0xE2AD1433u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x94359ADCu, 0x00DD6DB4u, 0x050B4D3Eu, 0x96D5FF19u, 0xF3B96F6Au, 0x44172558u, 0xC5ED502Du, 0xCC0F6CCDu, 0x61F6C7D3u, 0xA1DEDCB4u, 0xC72FC3A4u, 0x2FE5FB98u, 0x85B171D9u, 0x9816DBBCu, 0x6E4B824Au, 0x4697897Fu};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0xAAA58126u, 0x00A2CC71u, 0x4EB10AF8u, 0xC8A5137Au, 0x1592F7EDu, 0xCF06F775u, 0x9801AFE6u, 0x5D907FE1u, 0x99D4C719u, 0xEA984006u, 0x8FFA58E1u, 0x976B2224u, 0x12B9C475u, 0x8AFAD1D2u, 0x9E1BA3DBu, 0xC7483B33u};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0xC24FEFB7u, 0x96712035u, 0xACEF2BF1u, 0x50482784u, 0x759D031Au, 0x9A747735u, 0x33B80264u, 0xC9E2B1A1u, 0x9B507BBDu, 0x32B0EF4Eu, 0x4E56F3FFu, 0xDCBF4846u, 0xCDF2E423u, 0x22417AE5u, 0xB3F27774u, 0x1C60CFDEu};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x17F74096u, 0x4AD76F3Du, 0xD0180E5Au, 0xE702D42Du, 0xD98841F9u, 0xDF704C34u, 0xDCF272D3u, 0x0988F9FCu, 0x6B82FC26u, 0x7BA5AF4Fu, 0x0F56744Cu, 0x0CD89521u, 0x1F2B6AB0u, 0x5F631C52u, 0x44F8DF1Du, 0x86AFB212u};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0xEDEEA2B4u, 0x70C6E919u, 0xEFE270BCu, 0x52F16FAEu, 0xBC772063u, 0x81B7A44Eu, 0xF1872F33u, 0xBAA834FEu, 0xA42577B2u, 0x5EFD7A61u, 0x74410E4Cu, 0x887445BDu, 0xB0595545u, 0x06BD3618u, 0xEE630738u, 0xC4B5EB08u};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0xACDEE2FDu, 0x2E909254u, 0x142AB7F4u, 0x7000CC17u, 0xD077675Au, 0x93A389BFu, 0x698CF152u, 0x4B0A8897u, 0x3C03D798u, 0x8F90A066u, 0x9B95F240u, 0x4DD0FE8Cu, 0xF71C1183u, 0x2C445A6Au, 0xE9142221u, 0x1B34D717u};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0xFE8B6885u, 0x5F3B960Du, 0xB1582C46u, 0x45E2F8ACu, 0x934DA7D5u, 0x822C26E2u, 0x8FF5B3CAu, 0x347B736Eu, 0x720B5051u, 0xDD809696u, 0xBFC259E0u, 0x25BB5EF3u, 0xCC807E06u, 0xF7C1A117u, 0x47067DDBu, 0x3F755F0Du};
static const uint32_t d27[16] __attribute__((aligned(16))) = {0xA7379F6Eu, 0x2CCC7C44u, 0xE45B96B7u, 0xA18F84A0u, 0x9A76B3AAu, 0x9AB25FD2u, 0x15AA7D23u, 0x429A0FC6u, 0xB517B1F5u, 0x7BFA4D86u, 0x74307FF6u, 0x580CC09Bu, 0x5954C5AFu, 0xC15E7E9Au, 0x0C8308BFu, 0x5FB62672u};
static const uint32_t d28[16] __attribute__((aligned(16))) = {0x62DC62B4u, 0x1B93E8ABu, 0xD5672A17u, 0x6ABBF13Cu, 0xF4757C35u, 0x0D864A95u, 0xEB6ED24Au, 0x043AB002u, 0x3D1D270Eu, 0x5460FE74u, 0x14C3C9FAu, 0x2FDC0729u, 0x33C0B5CFu, 0x14A5A7FFu, 0x63BA63D7u, 0xA65F18CDu};
static const uint32_t d29[16] __attribute__((aligned(16))) = {0x6D5EADE7u, 0x6909216Eu, 0x1F88F4D5u, 0xBA417356u, 0xF672670Du, 0x616FF5B3u, 0xCAA2FFE5u, 0x49405689u, 0x18FB9F78u, 0xD3590CE9u, 0xBF1DAD8Au, 0x5EADBFA6u, 0xFA422130u, 0x5B6ACD56u, 0xC199CBD8u, 0x6841D9EAu};
static const uint32_t d30[16] __attribute__((aligned(16))) = {0x064D0CCAu, 0x8C71E1FFu, 0xC3CFCF8Cu, 0x74470B04u, 0xC0B7EA72u, 0xAA48F179u, 0xCD7C574Fu, 0xB8AEC585u, 0x3632659Eu, 0x84E80CA5u, 0x9E299555u, 0xEA5C5759u, 0x4D77C973u, 0x643A5D71u, 0xCA263BE0u, 0x9E10043Cu};
static const uint32_t d31[16] __attribute__((aligned(16))) = {0x815C9780u, 0xFB788ABDu, 0x9DB6C8B2u, 0x34AF7ED5u, 0xA9181B5Bu, 0xD25267C9u, 0x98E5AC2Au, 0xCA84DCDCu, 0x855AD2D8u, 0x5288DAD5u, 0x3A70E811u, 0x147845DDu, 0x14FE5804u, 0xC775D013u, 0x8DF8D174u, 0x98A40CD9u};
static const uint32_t d32[16] __attribute__((aligned(16))) = {0x4C3E0B5Eu, 0x490278F4u, 0xBCB38895u, 0x91F8322Fu, 0x4E0AADE0u, 0xA3381730u, 0x7860AF2Du, 0xB05F117Eu, 0xF8D8D937u, 0x296305FBu, 0x19E4D6C3u, 0x7FDB7DFEu, 0xCCD9105Cu, 0x4A4AC886u, 0x62B2F1DAu, 0x236788B9u};
static const uint32_t d33[16] __attribute__((aligned(16))) = {0xB86A9482u, 0x27ADE2D3u, 0x018B1708u, 0x2F8974D4u, 0x46E5CA77u, 0xFC5968B6u, 0xF751483Bu, 0x14672D39u, 0xFE8994DCu, 0x312922CCu, 0x499DC779u, 0x2353351Au, 0x48A75180u, 0x2F080162u, 0x0E8ED328u, 0x9B0FE794u};
static const uint32_t d34[16] __attribute__((aligned(16))) = {0x060E4625u, 0xD35BC730u, 0xE79C6F9Eu, 0x936D5B2Fu, 0xC80B3703u, 0xAF62C386u, 0xAD1CE342u, 0x2D5C9308u, 0xF8912B30u, 0x784BEF48u, 0xDBAE6BDFu, 0x746204CAu, 0xCF0A5B49u, 0x20C5F0F1u, 0xED9E1362u, 0xDC0877B5u};
static const uint32_t d35[16] __attribute__((aligned(16))) = {0x00D5F875u, 0xFE11E0A0u, 0x935B99F1u, 0xCA8B880Fu, 0x424ADD0Bu, 0xB14F0D3Du, 0x6BF3051Eu, 0xB1A7AACFu, 0x57B00FFFu, 0x5AC95E46u, 0x23F7FD8Cu, 0x7324D78Fu, 0x03F0480Eu, 0x492FE5AFu, 0xEBDCC594u, 0x8F9C3ADAu};

int main(void)
{
    /* ---- CASE 01 [normal] tile day du: M=4, N=4, base=+0x100, stride=16 ---- */
    ct_set(4, d0);  /* acc0 ngau nhien */
    ct_set(7, d1);  /* acc3 ngau nhien */
    ct_set(5, d2);  /* acc1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 256u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x24628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlce32 acc0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[1]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] stride = 32 (giua cac hang co khoang trong), base=+0x200 ---- */
    ct_set(4, d3);  /* acc0 ngau nhien */
    ct_set(7, d4);  /* acc3 ngau nhien */
    ct_set(5, d5);  /* acc1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 512u; register uint32_t b_ asm("t1") = 0x00000020u;
      __asm__ volatile(".word 0x24628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlce32 acc0, (t0), t1 - base +0x200, stride 32 */
    ct_dump(&ct_out[129]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] tile chua day: M=3, N=3, base=+0x340, stride=24 ---- */
    ct_set(4, d6);  /* acc0 ngau nhien */
    ct_set(7, d7);  /* acc3 ngau nhien */
    ct_set(5, d8);  /* acc1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 832u; register uint32_t b_ asm("t1") = 0x00000018u;
      __asm__ volatile(".word 0x24628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlce32 acc0, (t0), t1 - base +0x340, stride 24 */
    ct_dump(&ct_out[257]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] N=1: moi hang chi 1 phan tu 32-bit ---- */
    ct_set(4, d9);  /* acc0 ngau nhien */
    ct_set(7, d10);  /* acc3 ngau nhien */
    ct_set(5, d11);  /* acc1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1024u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x24628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlce32 acc0, (t0), t1 - base +0x400, stride 16 */
    ct_dump(&ct_out[385]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] M=1, N=2: tile 1 hang x 2 phan tu ---- */
    ct_set(4, d12);  /* acc0 ngau nhien */
    ct_set(7, d13);  /* acc3 ngau nhien */
    ct_set(5, d14);  /* acc1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1152u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x24628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlce32 acc0, (t0), t1 - base +0x480, stride 16 */
    ct_dump(&ct_out[513]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] stride = 0: moi hang dung chung 1 dia chi ---- */
    ct_set(4, d15);  /* acc0 ngau nhien */
    ct_set(7, d16);  /* acc3 ngau nhien */
    ct_set(5, d17);  /* acc1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1280u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x24628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlce32 acc0, (t0), t1 - base +0x500, stride 0 */
    ct_dump(&ct_out[641]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] base o cuoi vung 2 KB: +0x7C0..+0x7FF ---- */
    ct_set(4, d18);  /* acc0 ngau nhien */
    ct_set(7, d19);  /* acc3 ngau nhien */
    ct_set(5, d20);  /* acc1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1984u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x24628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlce32 acc0, (t0), t1 - base +0x7C0, stride 16 */
    ct_dump(&ct_out[769]);
    ct_out[0] = 7;

    /* ---- CASE 08 [edge] M = 0: tile rong -> khong truyen du lieu ---- */
    ct_set(4, d21);  /* acc0 ngau nhien */
    ct_set(7, d22);  /* acc3 ngau nhien */
    ct_set(5, d23);  /* acc1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 0 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 256u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x24628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlce32 acc0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[897]);
    ct_out[0] = 8;

    /* ---- CASE 09 [edge] N = 0: hang rong -> khong truyen du lieu ---- */
    ct_set(4, d24);  /* acc0 ngau nhien */
    ct_set(7, d25);  /* acc3 ngau nhien */
    ct_set(5, d26);  /* acc1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 0 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 256u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x24628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlce32 acc0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[1025]);
    ct_out[0] = 9;

    /* ---- CASE 10 [edge] vuot gioi han M=9 -> illegal, khong truyen du lieu ---- */
    ct_set(4, d27);  /* acc0 ngau nhien */
    ct_set(7, d28);  /* acc3 ngau nhien */
    ct_set(5, d29);  /* acc1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2004802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 9 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1536u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x24628a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlce32 acc0, (t0), t1 - base +0x600, stride 16 */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    /* ---- CASE 11 [edge] thanh ghi chi so lon nhat acc3, thanh ghi khac giu nguyen ---- */
    ct_set(4, d30);  /* acc0 ngau nhien */
    ct_set(7, d31);  /* acc3 ngau nhien */
    ct_set(5, d32);  /* acc1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1792u; register uint32_t b_ asm("t1") = 0x00000014u;
      __asm__ volatile(".word 0x24628bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mlce32 acc3, (t0), t1 - base +0x700, stride 20 */
    ct_dump(&ct_out[1281]);
    ct_out[0] = 11;

    /* ---- CASE 12 [edge] do rong e16 (d_size = 01) chua ho tro -> phai bi bo qua ---- */
    ct_set(4, d33);  /* acc0 ngau nhien */
    ct_set(7, d34);  /* acc3 ngau nhien */
    ct_set(5, d35);  /* acc1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 256u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x2462862b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlce32 acc0, (t0), t1 [d_size=1] - base +0x100, stride 16 */
    ct_dump(&ct_out[1409]);
    ct_out[0] = 12;

    return 0;
}
