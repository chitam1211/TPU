/* =============================================================================
 * Test C lenh : mmov.mm
 * Nhom lenh   : MISC (thao tac thanh ghi ma tran)
 * Cu phap     : mmov.mm md, ms1
 * Ngu nghia   : md[i][j] = ms1[i][j] (tile hoac acc)
 * Danh sach case:
 *   01 [normal] tile -> tile: tr2 = tr1
 *   02 [normal] acc -> acc: acc3 = acc0
 *   03 [normal] tile -> acc: acc1 = tr3
 *   04 [normal] acc -> tile: tr0 = acc2
 *   05 [edge  ] md = ms1 (tr1 = tr1)
 *   06 [edge  ] gia tri bien 0 / 0xFFFFFFFF / 0x80000000 / 0x7FFFFFFF xen ke: tr3 = acc0
 *   07 [edge  ] tile M=N=K=1 khong anh huong: acc2 = tr0 (ca 16 word)
 * Ghi chu     : Lenh MISC bo qua cau hinh mtilem/mtilen/mtilek (thao tac tren ca thanh ghi).
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

__asm__(".include \"matrix_insn.inc\"");          /* macro lenh ma tran (sw/matrix/asm/matrix_insn.inc) */
uint32_t ct_out[897] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0x2FC4DB32u, 0xB51F17AFu, 0xCD221CF9u, 0x3B5C5AE0u, 0xA60785EAu, 0xB645929Au, 0x981DAC92u, 0xD14B00A2u, 0xA3C1E161u, 0x23519491u, 0xD7AF3C28u, 0xDACD3A49u, 0xFAAE73AEu, 0x1E94835Cu, 0xDDF09D06u, 0xA43C91D1u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x4F67CA74u, 0x17C9022Cu, 0x563FD986u, 0x285277DCu, 0x3A3B6828u, 0xB0F43301u, 0x496BF1E0u, 0xC9C9CA06u, 0x17224C5Fu, 0x78C0B28Cu, 0x7346346Cu, 0xC8D76CB5u, 0x44FAFC99u, 0x1068D726u, 0x6BEA1248u, 0xC25DC966u};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0xD6F4B4DFu, 0xF9541AC6u, 0xD4BD9FCBu, 0xFA7160A0u, 0x150DDDDCu, 0x6DFF6FF9u, 0x53B1A0B9u, 0xE6F810FDu, 0xD7292CD0u, 0x63A4D5A1u, 0x21EE53E9u, 0x81DF98DCu, 0xB1CC4B43u, 0xC70B80FEu, 0xE07E3BC5u, 0xCD40AFB4u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x85C72E1Fu, 0xAEDDFDCFu, 0x708F0AE1u, 0x25E51D73u, 0x32248419u, 0x012703FEu, 0xB80CA75Bu, 0x8B9C446Cu, 0x151797C9u, 0x7DB77472u, 0x0F1051DFu, 0x5090FA75u, 0xBA13E75Au, 0xB591B07Cu, 0x72C2BA72u, 0x936EA2B0u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0xF1DE0B0Cu, 0x1B8B0D3Cu, 0x2D96EB3Eu, 0xD87F5CADu, 0xF564BD24u, 0x0697A8A3u, 0x82EEAA3Fu, 0xBED0CB24u, 0xD24614D1u, 0x6198899Eu, 0x5D67A766u, 0xA527685Du, 0x9B7C78EFu, 0x5341E2B3u, 0x92FBA0D8u, 0xCB4EE8CAu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x9F24DEACu, 0xFB8C7674u, 0xB5E5C909u, 0x87083964u, 0xCCDB8C59u, 0x72AB9833u, 0x0E34BB42u, 0x033046BFu, 0x0493B93Du, 0x2BE30921u, 0xCB87D38Fu, 0x64B324DDu, 0x3CA8AE6Au, 0x5F11A785u, 0xF9E2F833u, 0x596CA482u};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0xCF8712D6u, 0xB20ED799u, 0x4DCD5D66u, 0x25D30E54u, 0x5259C6C7u, 0xD0E84B5Fu, 0x65FE8133u, 0xA46208DDu, 0x8EB825F9u, 0x9984E518u, 0x75F4A496u, 0x1192B5DFu, 0xAB4536B2u, 0x178E8934u, 0x4098300Au, 0xFEEE49B9u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x79EEB3CCu, 0xD57A4873u, 0x5E4FF9F8u, 0x01354335u, 0x5AD82CADu, 0xC8D4273Au, 0x12EA4DBAu, 0xDFF7C94Du, 0x4FC8F1BDu, 0x907459BDu, 0x8C0DB1AAu, 0xE296190Eu, 0x5BAFBAFFu, 0x2D465768u, 0xB944C811u, 0x337BEB88u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0xB360C4BCu, 0x254390CEu, 0x41FB50D4u, 0x1E3BA179u, 0x26909524u, 0x273B563Eu, 0xBCDBD45Du, 0x842C2493u, 0xA9819DB2u, 0xC1966A6Eu, 0x01D11C10u, 0xA7C7869Fu, 0x3FF64CE7u, 0x5AD6B15Au, 0x1E9A3A64u, 0x042DEF5Cu};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x71293841u, 0x636EC51Cu, 0x6D6ABC72u, 0x476DC195u, 0x152B1F19u, 0x8AB7D38Eu, 0x2C3CABB8u, 0x3BACBF80u, 0x0F58BDC9u, 0x3894AD42u, 0xE79B94B6u, 0xBB0223D8u, 0x0F82E516u, 0x1F800FACu, 0x337BD605u, 0xC79F7DC4u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0xE828FD35u, 0x2B4844E4u, 0xC1000066u, 0x7960F4C3u, 0xBBE61946u, 0xB90516ECu, 0x4181B6FAu, 0xF5BFA75Cu, 0x46ED579Eu, 0xB005C06Cu, 0xACA01F90u, 0xF3BF2A6Cu, 0xCD396B12u, 0xAF6971E1u, 0xC14A1B35u, 0x30EDA8BAu};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0xAED784A2u, 0xD11FFB2Bu, 0x67322FC2u, 0xB4CC48F4u, 0x74D21E52u, 0x6A6973F0u, 0x008145A9u, 0xBC29F669u, 0xFEFFC123u, 0x97F8ED3Au, 0x640074D5u, 0xC065F3D5u, 0x3CADD5ABu, 0x5F87FD8Fu, 0x376E176Cu, 0x4048C791u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0xCD9D36ADu, 0x58DCA6ABu, 0x56ECE929u, 0xF4D8BF94u, 0xE0DFB105u, 0x561BD51Bu, 0x4267188Eu, 0xAA19B55Cu, 0x961CE888u, 0x43DD064Au, 0x8B666B06u, 0x814F04EEu, 0xA8477CF9u, 0x38E95EFAu, 0xAB04905Du, 0x87BF0B22u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0x377DD96Bu, 0x78D93337u, 0xEDF18F6Bu, 0x5FF9FAEDu, 0x4FF41A06u, 0xE365930Bu, 0x66D2875Du, 0xAAB3AB2Du, 0xB3DEC0E4u, 0xF9356F15u, 0xF23C0511u, 0x7147AE8Fu, 0x57205DBCu, 0x3A44E122u, 0x10CFDA64u, 0xF586B2ACu};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0x06696895u, 0x591E8B79u, 0xAA3C18B4u, 0x4302B8C9u, 0xEAACCFA7u, 0x4819276Cu, 0xD6AA691Bu, 0x76CB949Fu, 0xC1138C67u, 0x238A435Fu, 0x12BBD97Bu, 0xB8F5FD93u, 0x0DC1B721u, 0xDA6F8857u, 0x0F79FB0Fu, 0x6B029377u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x222C3A45u, 0x47416767u, 0x22E9D869u, 0xB0631D9Du, 0x50003BEDu, 0x91405EA4u, 0x03D894E7u, 0xCE3702A9u, 0x50638EC5u, 0xEDE81426u, 0x7A11C3E2u, 0x47B457FAu, 0x35D7C83Du, 0xD5F278F4u, 0x7B7F234Au, 0xD5FE463Du};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x214885B8u, 0xDE7CBE6Au, 0xE0F347A1u, 0xC3CADA10u, 0x6CFA8733u, 0xBEA6CDAAu, 0x7BE8CDF6u, 0xD916F717u, 0xA44558C5u, 0xAFF9EE94u, 0x554C8097u, 0x3222C30Du, 0x132978C0u, 0x26A804BDu, 0xC55A5EF5u, 0x4615067Cu};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x026797DEu, 0x2839A98Eu, 0xF41B9408u, 0xC7B1FF36u, 0x813941F2u, 0xD47318BFu, 0xD1C9FB3Bu, 0xA8A37926u, 0x2A9BFFE8u, 0x6F1F1927u, 0xC4CCBF4Cu, 0x146B0B5Du, 0x74C75F1Eu, 0x7A72C26Bu, 0x6C8A2C76u, 0xF93990D0u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x61279F2Cu, 0x5B2862D6u, 0x925E7BA8u, 0xF8D6BAD3u, 0xA1D745D4u, 0x20B4DDF3u, 0x2FBA1A92u, 0x2E1DE190u, 0x710D6EF3u, 0x486A5505u, 0x3D969B85u, 0x45171CE9u, 0x4B2C7E47u, 0x29DBFD49u, 0x4055453Du, 0xFE514AD1u};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x49D1B7CBu, 0xB8942387u, 0x9C81E0A2u, 0x05973692u, 0xE46B8149u, 0x375867CDu, 0x161C0E5Bu, 0xF456534Au, 0x1F6F6628u, 0x7326ACCCu, 0xA35CB4F9u, 0xFB97F7B3u, 0xA127F66Bu, 0xA572C911u, 0x318AC2C5u, 0x803106D7u};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x6238E0B8u, 0x96DB162Fu, 0xFBA40C6Au, 0x3D973361u, 0xB7C65D11u, 0xD4E610BEu, 0x08AAA9C1u, 0x947C17B4u, 0x6EBF719Du, 0xC84E7608u, 0x73C6AF52u, 0x2342D9ACu, 0x269AAF15u, 0x62230505u, 0xED3910A2u, 0x07180CCDu};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0xEFC37038u, 0xB59D60C9u, 0x7CD06ACBu, 0x50B05552u, 0xE4378652u, 0x76751362u, 0x7589E860u, 0xCDE5C18Fu, 0x48E65DCDu, 0x8D5D6532u, 0x2A13330Eu, 0x22133187u, 0x28D117F3u, 0x2A3A05F6u, 0x364E7EEBu, 0xF20F13F3u};
static const uint32_t d22[16] __attribute__((aligned(16))) = {0x3C9C9483u, 0x8A078DB5u, 0xE7430381u, 0x333F5A1Au, 0xF7B8BEBBu, 0x72D4FA3Bu, 0x9F032BD4u, 0x8E757A1Du, 0xF51BCD51u, 0xE03D9E45u, 0x40DF7CC7u, 0x1D2C1816u, 0x5C00ED54u, 0x4554698Bu, 0x6B3B1ED4u, 0x14F077D3u};
static const uint32_t d23[16] __attribute__((aligned(16))) = {0x4866B86Cu, 0xA4FEF4FFu, 0x39F18ACCu, 0x21739A97u, 0xCF4E3A3Bu, 0x8C941221u, 0xEA65B3C4u, 0xF67A614Eu, 0x8EEECABFu, 0xD13214C8u, 0xA9F8A77Fu, 0x2CE000DFu, 0xEE169518u, 0x683E8F8Cu, 0x31871469u, 0x90C7DCEAu};
static const uint32_t d24[16] __attribute__((aligned(16))) = {0x0B926933u, 0xFDDE7577u, 0x1E64C0FDu, 0xD65A6E05u, 0xABB7377Bu, 0xF5AACA05u, 0x205160D2u, 0x4501E23Au, 0x5C75B7B4u, 0xB05DC84Fu, 0xC665E7E8u, 0x699C9BEDu, 0x723556C3u, 0xE24C2874u, 0x18D444F4u, 0x247CAF11u};
static const uint32_t d25[16] __attribute__((aligned(16))) = {0x7EB01ECFu, 0xC9730CE8u, 0x0FC22C39u, 0x00D216ADu, 0x18DF73C6u, 0x5C8C83F4u, 0x42BC6D30u, 0x06DA371Au, 0x7383DB11u, 0xC431ADC1u, 0xEDCA877Du, 0x00BF8E2Cu, 0x685DAF10u, 0x7D037DC3u, 0xF7DF0CB1u, 0x25E4AEC3u};
static const uint32_t d26[16] __attribute__((aligned(16))) = {0x82CA7603u, 0x18F54DD3u, 0x95D84929u, 0xC2FBD129u, 0xD39B5D9Fu, 0x6545CF8Bu, 0x24A3E66Bu, 0xD0529AE1u, 0xEB4A6DFFu, 0x3BFEC443u, 0x579C26AFu, 0x0AA3F00Cu, 0x0C1CBE85u, 0xE2DBAEF6u, 0x58131DF2u, 0xFA90056Bu};
static const uint32_t d27[16] __attribute__((aligned(16))) = {0x7DE00077u, 0x2994D0D7u, 0x41794264u, 0x2FC5A6EFu, 0x95248A27u, 0x77EC09BAu, 0x32052A02u, 0x2BE89DA0u, 0x5FFCD0AEu, 0x3904BDF7u, 0xBAAFD4E1u, 0x4A086BBCu, 0xC5F6367Bu, 0xB954C502u, 0x000BB49Bu, 0x8D0DFF2Au};
static const uint32_t d28[16] __attribute__((aligned(16))) = {0x0BC246ECu, 0xC8534D79u, 0x48327A46u, 0x36A267A5u, 0x54E181F8u, 0xF2A0F7E0u, 0x44FB486Cu, 0x9BC73496u, 0x41E711B3u, 0x6191ABF3u, 0x664C29DEu, 0x78D36FFDu, 0x04B1A8E9u, 0x206A7CAEu, 0x27D47AB5u, 0xAB12ABCEu};
static const uint32_t d29[16] __attribute__((aligned(16))) = {0xC274EB54u, 0x31766D9Au, 0x3409DB05u, 0x0438B275u, 0x5DBC7E26u, 0x22ECFF4Fu, 0xE9566ACCu, 0x7A661A13u, 0x0E989CDCu, 0x362EC2C6u, 0x4C92A834u, 0x74B0D902u, 0xE39D08CCu, 0x4BA160DAu, 0xEA3F6197u, 0xF40D9C26u};
static const uint32_t d30[16] __attribute__((aligned(16))) = {0x9233ED38u, 0x9C97B27Au, 0x82CDE105u, 0x35C26DF4u, 0xDDB16632u, 0x51CC5254u, 0x37C34C69u, 0xB0CBFAAAu, 0x8BFBE6DFu, 0x18A091D8u, 0xC8C59772u, 0x73689EF0u, 0x809712F9u, 0x68BBF83Bu, 0x078DEF13u, 0xDF3D098Du};
static const uint32_t d31[16] __attribute__((aligned(16))) = {0x112D0AEDu, 0x062B580Du, 0x0BE254DDu, 0xD7387A42u, 0xA1868E63u, 0x3C96E21Au, 0xBA03A71Bu, 0x083FCC32u, 0x199FA0E7u, 0x67019C15u, 0x81DA9E1Au, 0x9B6C899Cu, 0xB067C99Cu, 0xA1EA7BFBu, 0xB803F67Bu, 0xDA43CD0Cu};
static const uint32_t d32[16] __attribute__((aligned(16))) = {0x8FFDF3A1u, 0xEB374137u, 0xBCB05768u, 0xFF08F1BCu, 0xAB998398u, 0x5FD44CE4u, 0x6B24D600u, 0x95F35EA6u, 0xCB30A372u, 0x98E2B56Fu, 0x96C80BEEu, 0xB97A35C4u, 0xF2728D46u, 0xECE58E7Du, 0xC63C1663u, 0x8612D0D8u};
static const uint32_t d33[16] __attribute__((aligned(16))) = {0xB63FE2B3u, 0x56B25BF8u, 0x5F85DDCBu, 0x55E495B2u, 0xA1B0E0F8u, 0x02DF3816u, 0xD090F8B8u, 0xF1D54D97u, 0xC845AD3Bu, 0x3057217Du, 0x6F7CFBBCu, 0x9CCA95DCu, 0x735C5FD3u, 0x454DF739u, 0x07184EDFu, 0x7D651727u};
static const uint32_t d34[16] __attribute__((aligned(16))) = {0x1FD38149u, 0x47E15E15u, 0x409AC9F8u, 0xAEFEBAA9u, 0x62871AD9u, 0x2CD178CEu, 0x7C2D8BCBu, 0x2F056125u, 0xF5345646u, 0x1371DAFCu, 0x266A39F6u, 0x5603A4E7u, 0xDBA13B1Bu, 0x139ACF91u, 0x44815E76u, 0xDCEE1C53u};
static const uint32_t d35[16] __attribute__((aligned(16))) = {0x91F5D8EBu, 0x1BDD2A4Au, 0x179C58CBu, 0x31B7F671u, 0x687A563Eu, 0x5E2CA62Du, 0xD02151F1u, 0xF3051EA2u, 0x21E9E035u, 0x06EEA0C6u, 0x02E49735u, 0xC4DE5898u, 0xEA273AA0u, 0xE8E4D7D6u, 0xA4E624A7u, 0x5D55E334u};
static const uint32_t d36[16] __attribute__((aligned(16))) = {0x1B04AC3Fu, 0x6FC6713Cu, 0x5FC6E3B2u, 0x458E7579u, 0x17B59E91u, 0xBC379FECu, 0xDE631387u, 0xCB613898u, 0x2522AF96u, 0x68FBFDB8u, 0x4DA84C77u, 0xB7A14B03u, 0x27AAC436u, 0x8BC556F0u, 0x3CBB5512u, 0x906285E1u};
static const uint32_t d37[16] __attribute__((aligned(16))) = {0x384C8D04u, 0xBA5BDEAAu, 0xA24FF9EFu, 0xCD9B78A5u, 0x4F97A284u, 0x68EDF37Fu, 0x954BC7C4u, 0x672D7D01u, 0x1CD4600Cu, 0x0E73E060u, 0x9164A8A7u, 0xB55FACA4u, 0xED932F0Fu, 0xAAC55EC6u, 0xB6681741u, 0x50F9E8ADu};
static const uint32_t d38[16] __attribute__((aligned(16))) = {0xC712BC1Au, 0x6D81375Bu, 0xA7DA56EAu, 0xCD217C55u, 0xD0D387C1u, 0xB1D76A7Fu, 0x8A0E18AFu, 0x57135AB7u, 0x9A77B479u, 0xE9074CEEu, 0x0399E4FBu, 0x0C4E5F14u, 0xD5CCF145u, 0xEABDA4E7u, 0x2488CEC1u, 0x4010F7A2u};
static const uint32_t d39[16] __attribute__((aligned(16))) = {0x6F79AE4Du, 0xB974E24Du, 0xBC978EF0u, 0xAE41C406u, 0x17BC5157u, 0x695420DFu, 0x6CCBABD3u, 0xFE21EAF1u, 0x2880B4DCu, 0xA91656B2u, 0x9A5D7F8Fu, 0x785F9E24u, 0x9377E62Cu, 0xD354C167u, 0xC5F6D691u, 0xBA7D3E0Eu};
static const uint32_t d40[16] __attribute__((aligned(16))) = {0x00000000u, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0x00000000u, 0x80000000u, 0x7FFFFFFFu, 0x00000000u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x00000000u, 0xFFFFFFFFu, 0x80000000u};
static const uint32_t d41[16] __attribute__((aligned(16))) = {0x9F92B308u, 0x0F62F4DAu, 0xF9F80269u, 0x69A10343u, 0x33800590u, 0x0AA9F3A8u, 0x23200865u, 0x8162FD63u, 0xEBAD4226u, 0xD0AFC276u, 0x1C04F3FDu, 0x74EC7505u, 0x68682171u, 0x9B08E81Au, 0xDF9365F8u, 0x6299685Cu};
static const uint32_t d42[16] __attribute__((aligned(16))) = {0xEF826E60u, 0xA656CE11u, 0x01BF99BEu, 0x4EAE3062u, 0x828A61D3u, 0x52037C99u, 0x1174186Bu, 0xE2618AB2u, 0xC19BC7CAu, 0x2E83B123u, 0xA0C56BFEu, 0x12996926u, 0xB72C0BE3u, 0x626497BEu, 0xDF2CECCEu, 0x7CDEC606u};
static const uint32_t d43[16] __attribute__((aligned(16))) = {0x1891CF06u, 0xDF2BEDFBu, 0xF720BE6Du, 0x80C60465u, 0xB92D9D3Du, 0xC3859D4Eu, 0x791447CDu, 0xB26C8554u, 0xF7B426EAu, 0x68A89BFCu, 0x24A95825u, 0xF221AC2Du, 0x61E0F42Au, 0x9BFD7553u, 0xED943159u, 0x0882CC98u};
static const uint32_t d44[16] __attribute__((aligned(16))) = {0xD150B08Fu, 0x196CE4BFu, 0xA754E44Fu, 0x60FBBE89u, 0x6441389Du, 0x0D726450u, 0x0554E466u, 0xDF888BC2u, 0xD5AB232Bu, 0xDD109202u, 0x1F68E6DAu, 0x4730ADAEu, 0x1BE60A45u, 0xA3919D0Eu, 0xAC267322u, 0xDC2C02D2u};
static const uint32_t d45[16] __attribute__((aligned(16))) = {0xC887B4D1u, 0x8B6642B0u, 0xA0FAACC8u, 0xFC328586u, 0x304E5F40u, 0x6C034258u, 0x92818E94u, 0x1746ACC3u, 0xD10E7281u, 0xE0F1D092u, 0x4FA3D281u, 0xB787E960u, 0x0B87A838u, 0xFDD4C9D3u, 0xA345329Eu, 0xB01636CBu};
static const uint32_t d46[16] __attribute__((aligned(16))) = {0xF4D53364u, 0xDBF38F0Fu, 0x45C331EBu, 0xF225EF47u, 0xF3CBF6CEu, 0x60BE132Cu, 0x5B37CDAAu, 0x901861A6u, 0xB2E70933u, 0xE5B3B4C2u, 0xFB32E4ECu, 0xAAF0EF84u, 0xCA963192u, 0x6C9FBC5Du, 0x9354655Au, 0x625FE609u};
static const uint32_t d47[16] __attribute__((aligned(16))) = {0x9F43F6CEu, 0xA851E8D3u, 0xE6CD3F93u, 0x86581D4Cu, 0xB9043EFCu, 0x925F3853u, 0xB0EAE455u, 0xCF14DA5Cu, 0x5553CDDCu, 0x7B221315u, 0xDE581459u, 0x50DF83CAu, 0x77505996u, 0xF1CDA446u, 0x7EAD7753u, 0xACF9F7D6u};
static const uint32_t d48[16] __attribute__((aligned(16))) = {0x240CC041u, 0x3729A2F3u, 0x9BCA1915u, 0xB6658CE5u, 0xA889B78Eu, 0x59958C73u, 0x1D593418u, 0xFFB38D58u, 0xB1D61911u, 0x897379F2u, 0xD1D5CBA0u, 0x0FF52C93u, 0x8562D34Eu, 0x91CBAA70u, 0x8EB353A9u, 0x3A0F2A0Bu};

int main(void)
{
    /* ---- CASE 01 [normal] tile -> tile: tr2 = tr1 ---- */
    __asm__ volatile("# ---- CASE 01 [normal]");
    ct_set(0, d0);  /* tr0 ngau nhien */
    ct_set(1, d1);  /* tr1 ngau nhien */
    ct_set(2, d2);  /* tr2 ngau nhien */
    ct_set(3, d3);  /* tr3 ngau nhien */
    ct_set(4, d4);  /* acc0 ngau nhien */
    ct_set(5, d5);  /* acc1 ngau nhien */
    ct_set(6, d6);  /* acc2 ngau nhien */
    ct_set(7, d7);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("mmov.mm tr2, tr1" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[1]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] acc -> acc: acc3 = acc0 ---- */
    __asm__ volatile("# ---- CASE 02 [normal]");
    ct_set(0, d8);  /* tr0 ngau nhien */
    ct_set(1, d9);  /* tr1 ngau nhien */
    ct_set(2, d10);  /* tr2 ngau nhien */
    ct_set(3, d11);  /* tr3 ngau nhien */
    ct_set(4, d12);  /* acc0 ngau nhien */
    ct_set(5, d13);  /* acc1 ngau nhien */
    ct_set(6, d14);  /* acc2 ngau nhien */
    ct_set(7, d15);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("mmov.mm acc3, acc0" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[129]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] tile -> acc: acc1 = tr3 ---- */
    __asm__ volatile("# ---- CASE 03 [normal]");
    ct_set(0, d16);  /* tr0 ngau nhien */
    ct_set(1, d17);  /* tr1 ngau nhien */
    ct_set(2, d18);  /* tr2 ngau nhien */
    ct_set(3, d19);  /* tr3 ngau nhien */
    ct_set(4, d20);  /* acc0 ngau nhien */
    ct_set(5, d21);  /* acc1 ngau nhien */
    ct_set(6, d22);  /* acc2 ngau nhien */
    ct_set(7, d23);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("mmov.mm acc1, tr3" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[257]);
    ct_out[0] = 3;

    /* ---- CASE 04 [normal] acc -> tile: tr0 = acc2 ---- */
    __asm__ volatile("# ---- CASE 04 [normal]");
    ct_set(0, d24);  /* tr0 ngau nhien */
    ct_set(1, d25);  /* tr1 ngau nhien */
    ct_set(2, d26);  /* tr2 ngau nhien */
    ct_set(3, d27);  /* tr3 ngau nhien */
    ct_set(4, d28);  /* acc0 ngau nhien */
    ct_set(5, d29);  /* acc1 ngau nhien */
    ct_set(6, d30);  /* acc2 ngau nhien */
    ct_set(7, d31);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("mmov.mm tr0, acc2" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[385]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] md = ms1 (tr1 = tr1) ---- */
    __asm__ volatile("# ---- CASE 05 [edge]");
    ct_set(0, d32);  /* tr0 ngau nhien */
    ct_set(1, d33);  /* tr1 ngau nhien */
    ct_set(2, d34);  /* tr2 ngau nhien */
    ct_set(3, d35);  /* tr3 ngau nhien */
    ct_set(4, d36);  /* acc0 ngau nhien */
    ct_set(5, d37);  /* acc1 ngau nhien */
    ct_set(6, d38);  /* acc2 ngau nhien */
    ct_set(7, d39);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("mmov.mm tr1, tr1" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[513]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] gia tri bien 0 / 0xFFFFFFFF / 0x80000000 / 0x7FFFFFFF xen ke: tr3 = acc0 ---- */
    __asm__ volatile("# ---- CASE 06 [edge]");
    ct_set(4, d40);
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("mmov.mm tr3, acc0" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[641]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] tile M=N=K=1 khong anh huong: acc2 = tr0 (ca 16 word) ---- */
    __asm__ volatile("# ---- CASE 07 [edge]");
    ct_set(0, d41);  /* tr0 ngau nhien */
    ct_set(1, d42);  /* tr1 ngau nhien */
    ct_set(2, d43);  /* tr2 ngau nhien */
    ct_set(3, d44);  /* tr3 ngau nhien */
    ct_set(4, d45);  /* acc0 ngau nhien */
    ct_set(5, d46);  /* acc1 ngau nhien */
    ct_set(6, d47);  /* acc2 ngau nhien */
    ct_set(7, d48);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("msettilemi 1" :: "r"(a_), "r"(b_) : "memory"); }
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("msettileni 1" :: "r"(a_), "r"(b_) : "memory"); }
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("msettileki 1" :: "r"(a_), "r"(b_) : "memory"); }
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile("mmov.mm acc2, tr0" :: "r"(a_), "r"(b_) : "memory"); }
    ct_dump(&ct_out[769]);
    ct_out[0] = 7;

    return 0;
}
