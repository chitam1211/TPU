/* =============================================================================
 * Test C lenh : mlae32
 * Nhom lenh   : Load/Store tile (load, ma tran A, e32)
 * Cu phap     : mlae32 md, (rs1), rs2
 * Ngu nghia   : reg[r][...] <- mem[base + r*stride ...]; rs1 = base, rs2 = stride hang (byte)
 *               so hang = M, so cot = K (e32), toi da 16 byte / hang
 * Danh sach case:
 *   01 [normal] tile day du: M=4, K=4, base=+0x100, stride=16
 *   02 [normal] stride = 32 (giua cac hang co khoang trong), base=+0x200
 *   03 [normal] tile chua day: M=3, K=3, base=+0x340, stride=24
 *   04 [edge  ] K=1: moi hang chi 1 phan tu 32-bit
 *   05 [edge  ] M=1, K=2: tile 1 hang x 2 phan tu
 *   06 [edge  ] stride = 0: moi hang dung chung 1 dia chi
 *   07 [edge  ] base o cuoi vung 2 KB: +0x7C0..+0x7FF
 *   08 [edge  ] M = 0: tile rong -> khong truyen du lieu
 *   09 [edge  ] K = 0: hang rong -> khong truyen du lieu
 *   10 [edge  ] vuot gioi han M=9 -> illegal, khong truyen du lieu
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
    0xA7D0E343u, 0xBDB3ACD8u, 0x1F4EF045u, 0x55D7607Du, 0x32D957D6u, 0x040E5450u, 0xE39A00F5u, 0x456097C6u,
    0x22591BA8u, 0x8CC3FD7Au, 0x2C1B4D3Cu, 0x331EB0F8u, 0x92FB08ADu, 0x7201C8ECu, 0x3D69AE5Bu, 0xA3B159EDu,
    0x8760AC29u, 0x13A0726Fu, 0x270C5772u, 0xBD1C48C8u, 0x7A8F4226u, 0xC502F973u, 0x290B1D8Du, 0xB0DDFB87u,
    0x91E18FD0u, 0xA31D2258u, 0xE95BF67Fu, 0xE6EC46CAu, 0xA4EBE4A1u, 0x2622F063u, 0xDB6C0768u, 0xE8F2994Cu,
    0x4AE40B6Bu, 0x64E0AD53u, 0x7AF1E12Du, 0xEA2B906Au, 0xF7DCB879u, 0x8A2105B5u, 0x4DDCCB1Au, 0x5FE9B084u,
    0xEADD65D2u, 0x7457EA65u, 0xD4AF1469u, 0xCF86E7E8u, 0x6AA6D5FAu, 0x99735BE1u, 0x20FDA495u, 0x7BB878DFu,
    0x3EF1359Au, 0x8633AC3Du, 0x8649B9FBu, 0x73BC7814u, 0x634F7B85u, 0xBF8B7989u, 0xD685DA3Du, 0x507E24FDu,
    0xAFA1AE53u, 0x61456772u, 0x056DECFBu, 0x2BC9A953u, 0xEC78D6EAu, 0xF822EFCDu, 0xA3DCD567u, 0xBB130CC9u,
    0x4E178329u, 0x34A7197Bu, 0x5DFE6E34u, 0xDB33BA84u, 0x6FDE475Fu, 0x4A572AFCu, 0x79D83992u, 0x2805451Du,
    0x050F42B1u, 0x2960E6C9u, 0x90796DC0u, 0xAF7D53EBu, 0xAC81751Au, 0x98B5B81Du, 0xE1D67DFDu, 0x99FBD0F5u,
    0xD6D86154u, 0xF13749E1u, 0xA7EBB793u, 0x0F980DEDu, 0x2C9D529Fu, 0x73EE4A89u, 0x10160BB3u, 0x3F7364C3u,
    0x27197E2Cu, 0x899FFC38u, 0x0E1FFB65u, 0x6B2DD4A7u, 0x074793C3u, 0xCC96BC99u, 0x9BD862F1u, 0xB100A229u,
    0x90829D09u, 0xF1711F53u, 0x6217AA22u, 0x4214EA8Bu, 0x79E5E7FEu, 0x9ECFFBACu, 0xEA05B61Du, 0x32B90667u,
    0xF9E1EB1Bu, 0x701FF08Au, 0x3B6B68CCu, 0x43607CD2u, 0xC1D42FBCu, 0xE113AC76u, 0xC2835D97u, 0xA03964E2u,
    0x04EE9CCFu, 0xCEC76AF8u, 0xC0328B07u, 0x6D7F2263u, 0xCF79B523u, 0xB25CB2F0u, 0x4771A12Bu, 0xBF904C54u,
    0x4C891BBAu, 0x0C55CE4Bu, 0x2FCF2E95u, 0xF88C55D0u, 0x66593A6Eu, 0xB34BAD67u, 0xED5CE92Eu, 0xD5712279u,
    0xA4E1B924u, 0x6BD2FECCu, 0xFE5334B3u, 0xEB3E7640u, 0xDA477C60u, 0x2472C87Bu, 0xB6C07176u, 0x9E80399Du,
    0xD9281C16u, 0x2982FACAu, 0x5A693633u, 0x7BD249A7u, 0x4ECED890u, 0x19C57E8Du, 0x0DBA1102u, 0x1D8C3E54u,
    0x8D08B5B9u, 0x61ED71DFu, 0xAC73F41Cu, 0x4D1C51D0u, 0xACCA3C2Eu, 0xA71FDECCu, 0xFE2CF65Du, 0x41430074u,
    0x46382377u, 0x34ADFF0Fu, 0x25053680u, 0xDAF8AE0Bu, 0xAD9B10C0u, 0x34A196D3u, 0xCAB8C566u, 0x8F9C2DD1u,
    0x3DC080E6u, 0x4D8C3DF9u, 0x3E4BFE95u, 0xDFBB506Fu, 0x1D5188F7u, 0xA05DD2E4u, 0xCBAEED15u, 0x18BD0FD0u,
    0x0BC4CBFCu, 0x41217998u, 0xAAEEBC3Cu, 0x10EAEB23u, 0x08E16773u, 0xDF5B2BE1u, 0xB51182B7u, 0xB752B514u,
    0x3521D5D2u, 0xB83C0029u, 0xE9A9B0A1u, 0x08869C23u, 0x67591E8Du, 0x5A40D739u, 0xA841CF9Cu, 0x685844EEu,
    0x01A893E9u, 0x19136F63u, 0xE587B29Au, 0x83BE4102u, 0xCE9D2233u, 0x86AB207Au, 0x24410360u, 0x2F7CF109u,
    0xA515033Eu, 0x4FAF5421u, 0x3EE7E9DDu, 0x7A535E5Bu, 0xE9AAB728u, 0x35816B2Eu, 0x125C1583u, 0x731BB54Fu,
    0x56E4B7D5u, 0xEA1F4715u, 0x36595725u, 0x3540D20Bu, 0xFC047D8Au, 0xDE956ACFu, 0x97ED903Au, 0x378E2344u,
    0xB48124E3u, 0x1A132756u, 0x91462B43u, 0xCB0452ACu, 0xCE51C45Fu, 0x334E9521u, 0x7D7A217Bu, 0x84084912u,
    0xCC21ABDFu, 0xA3601755u, 0x55FBA7DBu, 0xA02B6A30u, 0x2F9757B2u, 0x0999B476u, 0xB4AA6B2Bu, 0xC684E661u,
    0xA7EC8F76u, 0x63AF0AE5u, 0x95B03699u, 0x5E87C7E9u, 0xD1430F64u, 0x3DC81C2Du, 0x57C78FAAu, 0xEF922DEDu,
    0xA92FFD4Au, 0x8407FAE5u, 0x47ACBF77u, 0x257999DBu, 0x9AB3A905u, 0x6DA80EF2u, 0x37711AA8u, 0xF1E6785Du,
    0x15FC22BEu, 0x3D8D3192u, 0x401F999Cu, 0xF6686AD5u, 0xF890773Au, 0x4E84308Eu, 0x869A69C5u, 0x5EFD630Du,
    0x37C32B0Cu, 0xE9FB1111u, 0xA6FEFC90u, 0x28C827D2u, 0x42AFBDA2u, 0x40F7058Du, 0xF06569A8u, 0x46F0E659u,
    0xC45DB664u, 0x27325FB4u, 0xD09471AEu, 0x9B224002u, 0xCFCE59B0u, 0x610BDE27u, 0xA5D4A092u, 0xBD542C32u,
    0xB3FE0ACAu, 0x60E5FB60u, 0x1C1EF606u, 0x5FDC9853u, 0x7689A138u, 0x93B3B7D8u, 0x7C204A3Au, 0x1723E5C8u,
    0x53CB5821u, 0x3C7FE6A3u, 0x88D10C4Bu, 0xB401834Au, 0x8716D97Cu, 0x24C7B6EAu, 0x635DA9A9u, 0x3BC57083u,
    0x42C99881u, 0x30B7D00Bu, 0x83545320u, 0x0BF16D0Du, 0xF8C52316u, 0x0DD36A91u, 0x4D3B74C1u, 0x911C6310u,
    0x1B97B55Du, 0xE65E5EA3u, 0xE442A8D8u, 0x97A62469u, 0x7D114A67u, 0x2D9143EAu, 0xD428FFA5u, 0xD45D74E0u,
    0xD4610506u, 0xDCA74245u, 0x3DA66687u, 0x396F5285u, 0xF22329B8u, 0x3B659D48u, 0x9D0BB1FFu, 0xD3D3FB2Bu,
    0xD5AA0C8Bu, 0x0C6997C9u, 0x3409013Cu, 0xE5FD17ECu, 0x67927542u, 0x2406B118u, 0x7077F3F6u, 0xB650E115u,
    0xAEE989F4u, 0x6D7AFB2Au, 0xCDB98422u, 0x77F4E3B2u, 0x33A4AFB7u, 0xFE3AA74Bu, 0x97CFDFB4u, 0xECF19054u,
    0xF635A581u, 0xCEF5E345u, 0xC645526Au, 0xE0A1C989u, 0x70EFF9EAu, 0x2DD42F1Eu, 0x577B14A2u, 0x60F01486u,
    0x1577B840u, 0x0B4C2953u, 0xDFECE508u, 0x8A095EA1u, 0x5CC868D5u, 0x376D6E29u, 0x2C3F26CFu, 0xF43EDF0Du,
    0xD1F61B8Bu, 0xFE1EE8E5u, 0x68FE112Du, 0x124E9F3Cu, 0xD28C106Au, 0x342186ACu, 0xC0725857u, 0xDC1755CDu,
    0xE27B3503u, 0x2043BE62u, 0x0F66C7FFu, 0x506376D0u, 0x6F84A03Cu, 0x657FFEBEu, 0xA6E18FD4u, 0xD29B1886u,
    0xCF2E48B9u, 0x024AF709u, 0x76B8F9CAu, 0x50F3BD40u, 0xF8124C3Bu, 0x1D42434Du, 0x95EE7F9Au, 0xEE3A3199u,
    0xB0A44224u, 0x8C853C54u, 0x507AF05Bu, 0x9E750951u, 0xBD77762Cu, 0xE90DBE03u, 0x91060FCFu, 0xB5EFDC4Cu,
    0xC9933089u, 0x2CB33CBDu, 0x90AA65E5u, 0x320135F2u, 0xC2FD5657u, 0x68F2FA1Fu, 0x910A8649u, 0xAC55B41Fu,
    0x9E5D5FE0u, 0x33E2E887u, 0x11FCEBCDu, 0xBABB062Au, 0x1D356B5Eu, 0x1B3041D7u, 0xA2037E10u, 0x63F69274u,
    0xF96D3269u, 0x211FB148u, 0xC0442B4Cu, 0x2D276940u, 0x39FF100Cu, 0x7427F9A4u, 0x6210E3A3u, 0xCD642D20u,
    0xAB4D3088u, 0x54742287u, 0xE9C26357u, 0xA22BA986u, 0xD6F6D21Bu, 0xCAE736BDu, 0x0A3B5E25u, 0x0BCB3DD0u,
    0xA626EF84u, 0x0D26BF67u, 0x9114D071u, 0xB51F4F3Au, 0xDAD43985u, 0x3EFB7365u, 0x87C7E20Fu, 0x67E68E8Eu,
    0xB5B72788u, 0xCCF49A1Eu, 0x702B7A3Fu, 0x72D002ECu, 0xA890DB66u, 0x8DFE535Eu, 0x9C79A506u, 0x67D5DFF3u,
    0x12D065BEu, 0x274DE5FBu, 0xC9C53F90u, 0x95161297u, 0x5C87E114u, 0xEA9BD50Bu, 0xACED08B7u, 0xF4626DD4u,
    0x440F5C72u, 0x4C260B01u, 0x9F11858Cu, 0x49BBA2C2u, 0xA16570E2u, 0x5D146EB5u, 0x6E3CEFA2u, 0xA7E82DE5u,
    0x81304623u, 0xB462DD83u, 0xAA17EC7Eu, 0xBDDEAAFCu, 0x36474A3Bu, 0xB3D8817Cu, 0x32D08961u, 0x4E204D28u,
    0x99122548u, 0x2D13590Eu, 0x8A01AF3Bu, 0x5E49A530u, 0xC0F7B828u, 0xB4C9CF19u, 0x8F1DFE26u, 0x16F3B1FDu,
    0xBF2F5FFAu, 0xD0B587FAu, 0x1E3ECFB2u, 0x6FFCDD81u, 0xD321EEE8u, 0x1A472D94u, 0x7AD16448u, 0xA92320EAu,
    0xEC94C339u, 0xF1CFBB11u, 0x64484007u, 0xCE3F7223u, 0x8256E51Bu, 0x8DD4E2EEu, 0x7F3D15FBu, 0x62660FDEu,
    0x8EC185D3u, 0xA7196592u, 0x254D7719u, 0x7AD789DDu, 0xDEA0A835u, 0x961C0F5Du, 0xA9B95BB2u, 0xBCB17E16u,
    0xAD01EDCEu, 0xA638E714u, 0x2C5A64F8u, 0x67A29B6Cu, 0x5C29485Du, 0x420576F8u, 0x7A060650u, 0x7A04E408u,
    0x8ABDA2D7u, 0xE1DE3441u, 0x67377A48u, 0xF85E9332u, 0xF3948B16u, 0x9645C740u, 0xBEA3F1BAu, 0x38251DB9u,
    0xA041DD2Bu, 0xA56A4653u, 0x7DC12466u, 0x717E233Du, 0x07EF594Cu, 0xE866B0FDu, 0xE398F6C2u, 0xDB847ED0u,
    0x29FF0340u, 0x8C22BE26u, 0x5530C44Bu, 0x74B4C549u, 0xAC9DC025u, 0xEC4CE1A7u, 0x2A78A1EAu, 0x99F3E913u,
    0x52CD3DF0u, 0x0FB342B3u, 0x2D75B449u, 0x20904C94u, 0xB0C1EF1Bu, 0x52A1464Eu, 0x85301C8Au, 0x0D313B6Bu,
};
static const uint32_t d0[16] __attribute__((aligned(16))) = {0xB2DA24CAu, 0xAF339959u, 0x8B40B55Cu, 0xF42AFA32u, 0x62EBD5BFu, 0x1D3A61B8u, 0xF8A7F690u, 0xCDF7C787u, 0x2F6648AEu, 0x9F227227u, 0x7E7EA1FCu, 0x179D9721u, 0x20E429CCu, 0x0E5CA024u, 0x9660FBC9u, 0xD8068385u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0xAA9330AAu, 0xB68B14B5u, 0xFC85C359u, 0x5187B799u, 0xBE2CB153u, 0xF7471BB8u, 0xB551131Bu, 0xF911EAABu, 0x5F58D3F4u, 0x924C8E9Eu, 0xFC4A6950u, 0x377EAD0Du, 0xF41706C1u, 0x4AB2EFCBu, 0x779FD539u, 0x921446A8u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xD39314E6u, 0x3E9046B4u, 0xAD6FF45Du, 0x5102A66Cu, 0xA6CCF18Au, 0xF3495C96u, 0x86771A6Du, 0x1F66B220u, 0x1EC3940Au, 0x1C396F44u, 0x145A2B40u, 0x881F3166u, 0x829997EBu, 0xBFB7C1A0u, 0x9B5F11F4u, 0x87AD9DF4u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x8037BE15u, 0x97D06959u, 0x4599076Du, 0x54709BB0u, 0x89344EC8u, 0x284C6DEAu, 0xD6CB4521u, 0xDDA8066Cu, 0x4D17984Du, 0x655DCB34u, 0x1AAF2E0Du, 0x7DE57E01u, 0xD2D8420Cu, 0x55B317BEu, 0xDDAF52C6u, 0x60F61C05u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x1ED89D81u, 0xCE3DF88Fu, 0x38E6AEE1u, 0x6B91F5F6u, 0x5D84038Cu, 0x22F1184Fu, 0x35E38D1Au, 0xB3E2A7A0u, 0x3548CB2Fu, 0x782BA285u, 0xCD4ADDD3u, 0xFE58129Au, 0x6173A136u, 0x65843333u, 0xF59C6B1Cu, 0x3EB93C08u};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x47E01F0Au, 0x5E23CB95u, 0x35C25C72u, 0xF321BCF2u, 0xCACCB463u, 0xEEBAB46Bu, 0xEB9AFCC4u, 0xD2D10847u, 0xB512EADCu, 0xCB3DEE4Cu, 0x7FE12375u, 0xEBD94BBCu, 0xA082B830u, 0x5DB75664u, 0x09D162F8u, 0x573DAB3Au};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x81F9F0CEu, 0xAEA6D93Bu, 0x9AB1D98Du, 0xF30773CAu, 0x1FFD19F1u, 0x04E371C9u, 0x4AB60ABAu, 0x0767697Du, 0x47774D9Du, 0x53E3CFAEu, 0x51C6EF0Fu, 0xAA4B0023u, 0xB6D94F7Fu, 0xA1AB084Au, 0x8DCCA620u, 0x9441AA2Du};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x5E3C6A18u, 0x3E514D74u, 0xB1273CA6u, 0x145036A9u, 0xCE7A0490u, 0xEB07F63Cu, 0xD4FA318Cu, 0x002A1E6Cu, 0x36608EE6u, 0xC2165CE6u, 0x3396E84Du, 0xDB835B85u, 0x6CCD4126u, 0x14A7D3DCu, 0x639F0B36u, 0xC22EDB71u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x0A5F4835u, 0x3156781Cu, 0x5322A0C9u, 0x95BB3E2Fu, 0xD02A90FBu, 0x64A1CEEEu, 0x387CBE15u, 0x80F2BE94u, 0x50EDAE50u, 0x667D210Eu, 0x1D8DC11Eu, 0x22A4E7D5u, 0xC57AD82Au, 0xA5540A4Du, 0x33F164A1u, 0x96FED024u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0xFA1C2582u, 0x2A5A4533u, 0xC767D8B6u, 0x1C874209u, 0xE6F0E2B0u, 0xFD4D7997u, 0x9BD0F809u, 0x13BD40FEu, 0x14D0DA4Fu, 0xBB4F6B27u, 0x45D4D0D8u, 0x52AF04CEu, 0xDB1D9713u, 0xE9B29C4Bu, 0xC7064972u, 0x86CC3D35u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0xFCC182CAu, 0xE894C6F9u, 0x2D5991AAu, 0xD1C27523u, 0xAE27DEE2u, 0x9A7B7C6Du, 0xC433D783u, 0xF1B56850u, 0x78383713u, 0x3EF23ED9u, 0xAA506CEFu, 0x57383361u, 0xE3478611u, 0xF537ABD9u, 0xE4B81D8Du, 0x8B53D345u};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x9A4B79A0u, 0x0E9F90BFu, 0x79CA0A58u, 0xD01B4178u, 0x293F3726u, 0x39901ADCu, 0xA355887Au, 0x895CB5FAu, 0x1DBA5FBCu, 0xE7754C27u, 0xA318C8E6u, 0x978895B8u, 0xD2D3EC7Fu, 0x6C11362Eu, 0x8C108F4Cu, 0x292547EFu};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x28A06ACEu, 0x09D63899u, 0x3B92D3A8u, 0xFDDD7FD3u, 0xEB6AD41Cu, 0x9BCB2F2Cu, 0xB3BF84CCu, 0x39E7AFB6u, 0x0D653B67u, 0xFF66253Au, 0x2E17334Au, 0x0C91EEDFu, 0x36B6487Au, 0xF664054Cu, 0xA7CC69E5u, 0xE71C55A4u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x2D8F71C0u, 0x4B520C63u, 0x1F62E627u, 0xEB5E8EEBu, 0x7A3D9D27u, 0xB72D1F82u, 0x0D559B5Cu, 0x78056772u, 0xA14FD0A8u, 0xC187F8D7u, 0xF019C5ECu, 0x990550A6u, 0x3DD688B3u, 0x71FB7831u, 0x78A7C5EFu, 0xA4BE0CB7u};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0xE4DF627Cu, 0x4FD31377u, 0x0209E93Bu, 0xA0FC2B34u, 0x96F93491u, 0x50229376u, 0xF95971FFu, 0x5499786Fu, 0x346FD8C2u, 0x641ECFC4u, 0x295842DCu, 0xFB769056u, 0x9A9D2B9Bu, 0x04F4EA22u, 0x09347259u, 0x5D262EFBu};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x0C960BC3u, 0xA405CE4Au, 0x54F55277u, 0xDB0695F7u, 0x8A5302F0u, 0x82111656u, 0xDCD8B690u, 0xA82861B5u, 0x90D987C3u, 0xAFD258E6u, 0x2C3C8089u, 0xE64225AAu, 0xB31ED2FDu, 0xB11E6A33u, 0x95E7F4F0u, 0x6BDF768Eu};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x38F8FBC2u, 0x461C76D9u, 0x31E74ADFu, 0xCCEC88FEu, 0x2F680CC6u, 0xFE36F1E0u, 0xDBB5D09Au, 0x14F4D838u, 0x76268DDFu, 0xD848170Bu, 0x7315E826u, 0x77F57A14u, 0x86B80D90u, 0xEE99CB5Du, 0xF701F173u, 0x45B15123u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x4407CC81u, 0x689BB446u, 0x02C84F2Du, 0x29DD1B7Eu, 0x93A089FCu, 0x0D890716u, 0x1DD685AFu, 0x5362A8D2u, 0x6BF2BDEDu, 0x3CEAE063u, 0x03E4F77Au, 0xAC276264u, 0xA1B08C9Du, 0x4FF6652Bu, 0x9741ED81u, 0xCC068D76u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0xBF79E6D6u, 0x09A66728u, 0x98C0B8C0u, 0x50287950u, 0xEE920D79u, 0x51C7276Fu, 0x7D0C3664u, 0x291817AAu, 0x51B3D9CCu, 0x0079CC08u, 0x528CF64Du, 0x9BACD815u, 0xBD5DB279u, 0xC6644620u, 0x0136B0E3u, 0x72AF0C3Cu};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x562439F7u, 0x53C17DF0u, 0x20FE5F77u, 0xE640F40Au, 0x51B26AD6u, 0xF576F49Cu, 0x0EB1C25Bu, 0x4D0808EDu, 0x355358D8u, 0x61C87FC9u, 0x9E80D577u, 0x8B60C4C5u, 0x67B2E613u, 0xEF805884u, 0x566AAF0Au, 0x3D379E35u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0xDCD5471Cu, 0x33B42F68u, 0x9E294540u, 0x6B1EB41Bu, 0x21481FF0u, 0xC5002D7Au, 0x1282AEEAu, 0x5E3D0563u, 0xFB7010ABu, 0xD45D285Bu, 0x84AEE412u, 0x087BC5B5u, 0x990B221Cu, 0xE7841496u, 0x1896E23Du, 0xD1B1D1EAu};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x54B5BD8Au, 0x7D39CEA7u, 0xE1B24F75u, 0x0912AF49u, 0x9FE81975u, 0x79AD2220u, 0x5E9EDA17u, 0x51D27DF3u, 0xC587696Eu, 0x2E337D70u, 0x6C00192Du, 0x7724C46Au, 0xBD69F8BCu, 0x6CB4FC76u, 0x9A76B5A3u, 0x3B8CC21Fu};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0x24D089B0u, 0x08C944A7u, 0x5453A489u, 0x3EDFF153u, 0xC6DAE8E1u, 0x4DADBB9Bu, 0xE3A1B570u, 0xCE763912u, 0x9E18C97Eu, 0x09EAB127u, 0x8B3307DDu, 0x9A002A2Fu, 0x21B2D625u, 0x2C1CFEABu, 0x4B520A53u, 0x1C285107u};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x69590E72u, 0xFBCB34AAu, 0xA0180B31u, 0x21A6C3C4u, 0x3CE14FA6u, 0x3BCEFAAFu, 0xF9740306u, 0xE49ADC70u, 0xEB1BF9EEu, 0xD6E826CEu, 0x26D7B63Fu, 0x35CA28C4u, 0x103BC560u, 0xCD9094D0u, 0x058EE106u, 0x6B0E09BEu};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0x3695E715u, 0x2DAE0C6Eu, 0xA63927E4u, 0x4E430B3Fu, 0xDB39413Fu, 0xD60DFF09u, 0xCA7ED075u, 0xE6A2F153u, 0xE8445238u, 0x483B4572u, 0x857B9EDBu, 0x8E9E38A0u, 0x0BA8DE3Du, 0x633CACB3u, 0xDC6C9296u, 0x6E87C5F4u};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0x17123883u, 0x7D090305u, 0x4BAF56F3u, 0xEA1C72ADu, 0xDC3C21D0u, 0x691AB7B2u, 0xBBD773F9u, 0x64D56C9Au, 0xA752DEDAu, 0x9E65CA41u, 0xF493E42Fu, 0xC627AFC3u, 0xA554046Eu, 0x3C10293Au, 0xC4B63358u, 0xB533647Eu};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0x1EF62177u, 0x6ACCE82Du, 0xD3B5EAC2u, 0x108A7B17u, 0xD26B763Au, 0x34737F65u, 0xB7E70B5Du, 0x15E8FE52u, 0x5154A5F8u, 0xB44A0F97u, 0x3FE13599u, 0x76DA21A7u, 0xE76FAB53u, 0x5F843684u, 0x48CB727Du, 0xF018619Eu};
static const uint32_t d27[16] __attribute__((aligned(16))) = {0x4B12FE6Du, 0x8A0D5AE1u, 0xFF5CE324u, 0x9AF32FFEu, 0xCFE807B8u, 0x71C5F579u, 0xA1C763D9u, 0x77AEF0C4u, 0xE626AB49u, 0x456829A3u, 0x6643F632u, 0xB850B0DCu, 0x29550F9Au, 0xD0B42B27u, 0x3CEA085Cu, 0x0F453B25u};
static const uint32_t d28[16] __attribute__((aligned(16))) = {0xB1047B3Fu, 0xB816B4CAu, 0x0E52221Bu, 0x9FB17E83u, 0xE2D094E5u, 0x18653E0Cu, 0xB0C87B14u, 0xC763E379u, 0xEC70AE92u, 0x478CE090u, 0xED00D76Du, 0x8C352B33u, 0x99A68E53u, 0x13965310u, 0xE52EDC99u, 0x334BB59Eu};
static const uint32_t d29[16] __attribute__((aligned(16))) = {0x409A117Du, 0xA25933B0u, 0x41F0A070u, 0x95CDEC03u, 0x2D29EB4Fu, 0x84B85354u, 0x6DCC988Eu, 0x8F0215E2u, 0xAE4CEFBBu, 0x764CDF57u, 0x98BE1EBFu, 0x9E7381D8u, 0x547CB42Du, 0x5D44E890u, 0xD158BD37u, 0x8C7E4513u};
static const uint32_t d30[16] __attribute__((aligned(16))) = {0xDBE3AF04u, 0xF6439D3Eu, 0x2B0673C8u, 0x0DAE7DE3u, 0xBC8D10ACu, 0x0805E02Bu, 0x2DAC3FABu, 0xDA9E6509u, 0xA22AA918u, 0xD79A1D81u, 0xD2125CC3u, 0xA2F22A23u, 0x1803B51Du, 0x5C27B9EBu, 0x4384320Cu, 0x2C48ADB5u};
static const uint32_t d31[16] __attribute__((aligned(16))) = {0xD3E57945u, 0x94AB443Eu, 0x3135080Fu, 0xFAB9859Eu, 0x98197370u, 0x4AA34964u, 0x6AE6ED85u, 0xE7CFF843u, 0x8BC759C8u, 0xB66B3F5Au, 0xA1D615F9u, 0x7F40A292u, 0xB68F94B1u, 0x3E9C8BF8u, 0x56088BFEu, 0x5C9524DBu};
static const uint32_t d32[16] __attribute__((aligned(16))) = {0x3E11FB8Cu, 0xC0F68F76u, 0x3A9BE9E6u, 0xA615AB15u, 0xC425FEE5u, 0x67E61B76u, 0x5C2E4C2Au, 0x547D6AB9u, 0xB358F6D0u, 0x210B6A76u, 0x0C7E05DFu, 0x3783E861u, 0xC90EEE05u, 0xB303DE6Bu, 0xD3A8FDDEu, 0xE3FA009Cu};
static const uint32_t d33[16] __attribute__((aligned(16))) = {0x98F8AF93u, 0xCFFE5DE1u, 0xF3479666u, 0x595D393Au, 0xF0883EFDu, 0x98B981A0u, 0xC3D8E40Au, 0x493BB60Cu, 0xAA783A12u, 0x841921D5u, 0xC8DB0D86u, 0x769FE8B6u, 0x296C2D18u, 0x89205680u, 0x49C1D3A2u, 0xCAFC12FEu};
static const uint32_t d34[16] __attribute__((aligned(16))) = {0x92FAEE1Eu, 0x8FB566C0u, 0xFB8778D5u, 0x7116A739u, 0xBA9DEE2Eu, 0xD7DB95DFu, 0x092CABC7u, 0x4C404434u, 0x4C51B68Bu, 0x9D53D24Au, 0xBF41CCEDu, 0x772B07BEu, 0x8759E54Fu, 0x53A5B229u, 0x95B208A7u, 0x25874C2Eu};
static const uint32_t d35[16] __attribute__((aligned(16))) = {0x3E93AEF8u, 0x802E8D4Du, 0x92A56AD9u, 0x12889C5Cu, 0x7616EDE7u, 0x706A3E34u, 0x8A712240u, 0x8A02B048u, 0xC63543BEu, 0x712A4D79u, 0x28F37F24u, 0xF0656751u, 0xA012AFBCu, 0xEB0E65BDu, 0x79CEBDB3u, 0xAC71170Bu};

int main(void)
{
    /* ---- CASE 01 [normal] tile day du: M=4, K=4, base=+0x100, stride=16 ---- */
    ct_set(0, d0);  /* tr0 ngau nhien */
    ct_set(3, d1);  /* tr3 ngau nhien */
    ct_set(1, d2);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 256u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0462882b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae32 tr0, (t0), t1 - base +0x100, stride 16 */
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
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 512u; register uint32_t b_ asm("t1") = 0x00000020u;
      __asm__ volatile(".word 0x0462882b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae32 tr0, (t0), t1 - base +0x200, stride 32 */
    ct_dump(&ct_out[129]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] tile chua day: M=3, K=3, base=+0x340, stride=24 ---- */
    ct_set(0, d6);  /* tr0 ngau nhien */
    ct_set(3, d7);  /* tr3 ngau nhien */
    ct_set(1, d8);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 3 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 832u; register uint32_t b_ asm("t1") = 0x00000018u;
      __asm__ volatile(".word 0x0462882b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae32 tr0, (t0), t1 - base +0x340, stride 24 */
    ct_dump(&ct_out[257]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] K=1: moi hang chi 1 phan tu 32-bit ---- */
    ct_set(0, d9);  /* tr0 ngau nhien */
    ct_set(3, d10);  /* tr3 ngau nhien */
    ct_set(1, d11);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 1 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1024u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0462882b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae32 tr0, (t0), t1 - base +0x400, stride 16 */
    ct_dump(&ct_out[385]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] M=1, K=2: tile 1 hang x 2 phan tu ---- */
    ct_set(0, d12);  /* tr0 ngau nhien */
    ct_set(3, d13);  /* tr3 ngau nhien */
    ct_set(1, d14);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 2 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1152u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0462882b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae32 tr0, (t0), t1 - base +0x480, stride 16 */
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
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1280u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x0462882b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae32 tr0, (t0), t1 - base +0x500, stride 0 */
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
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1984u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0462882b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae32 tr0, (t0), t1 - base +0x7C0, stride 16 */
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
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 256u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0462882b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae32 tr0, (t0), t1 - base +0x100, stride 16 */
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
      __asm__ volatile(".word 0x0462882b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae32 tr0, (t0), t1 - base +0x100, stride 16 */
    ct_dump(&ct_out[1025]);
    ct_out[0] = 9;

    /* ---- CASE 10 [edge] vuot gioi han M=9 -> illegal, khong truyen du lieu ---- */
    ct_set(0, d27);  /* tr0 ngau nhien */
    ct_set(3, d28);  /* tr3 ngau nhien */
    ct_set(1, d29);  /* tr1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2004802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 9 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1536u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0462882b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae32 tr0, (t0), t1 - base +0x600, stride 16 */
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
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 1792u; register uint32_t b_ asm("t1") = 0x00000014u;
      __asm__ volatile(".word 0x046289ab" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae32 tr3, (t0), t1 - base +0x700, stride 20 */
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
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = (uint32_t)ct_src + 256u; register uint32_t b_ asm("t1") = 0x00000010u;
      __asm__ volatile(".word 0x0462842b" :: "r"(a_), "r"(b_) : "memory"); }  /* mlae32 tr0, (t0), t1 [d_size=1] - base +0x100, stride 16 */
    ct_dump(&ct_out[1409]);
    ct_out[0] = 12;

    return 0;
}
