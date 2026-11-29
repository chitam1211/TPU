/* =============================================================================
 * Test C lenh : mmax.w.mm
 * Nhom lenh   : Element-wise integer (.w = 32-bit)
 * Cu phap     : mmax.w.mm md, ms2, ms1
 * Ngu nghia   : md[i][j] = max_signed(ms2[i][j], ms1[i][j])
 *               chi xet tile mtilem x mtilen; phan tu ngoai tile = agnostic
 * Danh sach case:
 *   01 [normal] tile 4x4, md=acc0 ms2=acc1 ms1=acc2, du lieu ngau nhien
 *   02 [normal] tile 4x4, gia tri de doc, md=acc3 ms2=acc2 ms1=acc0
 *   03 [normal] tile chua day M=3 N=2: chi 3x2 phan tu duoc tinh, phan con lai agnostic
 *   04 [edge  ] gia tri bien: INT32_MAX/MIN, -1, 0, tran so
 *   05 [edge  ] trung thanh ghi md = ms2 (ghi de len chinh nguon)
 *   06 [edge  ] trung thanh ghi md = ms1 = ms2 (ca 3 la acc2)
 *   07 [edge  ] tile 1x1 (chi phan tu [0][0])
 *   08 [edge  ] tile rong mtilem = 0: lenh van phai hoan thanh
 *   09 [edge  ] cau hinh vuot gioi han M=7 N=9 -> illegal, khong ghi md (proposal 5.5.1)
 *   10 [edge  ] encoding sai kich thuoc (s_size = d_size = 00) -> phai bi bo qua, trang thai khong doi
 * Ket qua ghi vao ct_out[] (ct_out[0] = so case da chay xong); gia tri mong doi
 * (golden model Python) trong expect.json, so sanh bang tools/run_ctests.py.
 * FILE SINH TU DONG boi tools/gen_ctests.py - sua o generator.
 * ============================================================================= */
#include "ctest.h"

uint32_t ct_out[1281] __attribute__((aligned(16)));
static const uint32_t d0[16] __attribute__((aligned(16))) = {0xE9B7B21Cu, 0x1AC956C2u, 0x6D78AE4Du, 0x6484CCD5u, 0x5173C0E7u, 0x93B7DBFFu, 0x98DF0996u, 0xCD7ADE8Cu, 0xE8AB72E8u, 0x44470E00u, 0xD9C1A73Au, 0x6C76767Du, 0x9F930760u, 0xE222102Au, 0x9FF3DC1Au, 0xECE449B5u};
static const uint32_t d1[16] __attribute__((aligned(16))) = {0x50B9CC60u, 0x8BA768B8u, 0x459715AAu, 0x5E41BA11u, 0xFDF25D75u, 0x3500FFADu, 0xD5E635E2u, 0x3B792496u, 0x4B9CFAFCu, 0xEBD59CB7u, 0x4F2BB05Fu, 0x73CB07FFu, 0xBB073C7Du, 0x3136B194u, 0xFFD22A03u, 0x3907009Du};
static const uint32_t d2[16] __attribute__((aligned(16))) = {0x6EB4DB6Du, 0xD5E4D452u, 0xB0310853u, 0x9BC8F4E2u, 0x27303831u, 0xFF65285Au, 0xC9218E06u, 0xBDFAD34Du, 0xE5FAF1EDu, 0x093B9E63u, 0x7A4E7E8Au, 0x3991F7C2u, 0xC316CCABu, 0xFB923602u, 0x9CADD146u, 0xFEBBAC03u};
static const uint32_t d3[16] __attribute__((aligned(16))) = {0x0000000Au, 0x00000014u, 0x0000001Eu, 0x00000028u, 0xFFFFFFFBu, 0xFFFFFFF1u, 0x00000019u, 0x00000023u, 0x000003E8u, 0xFFFFF830u, 0x00000BB8u, 0xFFFFF060u, 0x00000007u, 0x00000000u, 0xFFFFFFFFu, 0x0001E240u};
static const uint32_t d4[16] __attribute__((aligned(16))) = {0x00000001u, 0x00000002u, 0x00000003u, 0x00000004u, 0x00000005u, 0xFFFFFFFAu, 0x00000007u, 0xFFFFFFF8u, 0x00000064u, 0x000000C8u, 0xFFFFFED4u, 0x00000190u, 0xFFFFFFF9u, 0x00000009u, 0x00000001u, 0xFFF6040Fu};
static const uint32_t d5[16] __attribute__((aligned(16))) = {0x84AF38B3u, 0xC841158Bu, 0x21767C3Eu, 0x32C365B2u, 0x8CE961DAu, 0x66B8940Cu, 0x7DA1B2C5u, 0x3DE78041u, 0x37513710u, 0x295C2889u, 0x6E4B326Fu, 0x636A0880u, 0x17E5EFAFu, 0x5F1EA582u, 0x5251A6E0u, 0x1212E70Du};
static const uint32_t d6[16] __attribute__((aligned(16))) = {0x3CAE0DF5u, 0xA5349DEBu, 0xF0C96CC5u, 0x0E7372C0u, 0xC5C93729u, 0x246BD3ABu, 0x3257DD0Eu, 0x886D2A32u, 0xC4844232u, 0x0AE4C0F8u, 0x0FF5A239u, 0x6DC98A46u, 0x78BB719Fu, 0x10A5336Bu, 0x83C12C14u, 0x4150B3A1u};
static const uint32_t d7[16] __attribute__((aligned(16))) = {0x5F274CA8u, 0x3DFA464Au, 0x6BAB571Au, 0x194ED706u, 0xB467D53Du, 0xE34E2EABu, 0xC544AA32u, 0xE5ADC1EFu, 0x29EDA853u, 0x959769D7u, 0xCCEE942Fu, 0x09D5FBA4u, 0xACE87D58u, 0xA2A5E7AEu, 0x571E4DF1u, 0xF8D7B8C9u};
static const uint32_t d8[16] __attribute__((aligned(16))) = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 0x00000000u, 0x00000001u, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFEu, 0x80000001u, 0x0000FFFFu, 0xFFFF0000u};
static const uint32_t d9[16] __attribute__((aligned(16))) = {0x00000001u, 0xFFFFFFFFu, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000000u, 0x7FFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0xFFFFFFFFu, 0x80000000u, 0x00000002u, 0xFFFFFFFEu, 0x00010000u, 0x00010000u};
static const uint32_t d10[16] __attribute__((aligned(16))) = {0xD86F898Eu, 0x3438DB9Eu, 0x6F1E0EE5u, 0x4CB75BE6u, 0xF3E672F8u, 0x43331993u, 0x84415B8Au, 0x2C0D13EEu, 0xEC5206DEu, 0x059A42E8u, 0x88B693F2u, 0xDBA36F17u, 0x801354FFu, 0xE8066554u, 0xC5EFE91Au, 0xD5B87C7Eu};
static const uint32_t d11[16] __attribute__((aligned(16))) = {0x34F1EBB1u, 0xEA8C80ECu, 0xDC83BB23u, 0x25BF2A85u, 0x0FBF6A6Du, 0x40FF419Bu, 0x917BCC7Cu, 0xFB8330F3u, 0xE957EF3Du, 0x38ACF095u, 0x0C6C1A44u, 0xD05F76E2u, 0x32C1515Eu, 0xB83537A1u, 0xBD9C4407u, 0xF4B6E3E8u};
static const uint32_t d12[16] __attribute__((aligned(16))) = {0x25BFA4AAu, 0x0F28D1A2u, 0xAA58E238u, 0x21E84C28u, 0xDA0B7252u, 0xEC7145B8u, 0x9A0332B0u, 0xFA68F9DBu, 0xABC0154Bu, 0xA1517B87u, 0xCAF9EED9u, 0x40AF96D2u, 0x6AFA3C49u, 0x1D3D0C37u, 0x182EF6EAu, 0x85746BB0u};
static const uint32_t d13[16] __attribute__((aligned(16))) = {0xBD6C0BA7u, 0x7BF360B2u, 0x16C43B8Au, 0x11F4880Bu, 0x0FBB3DC4u, 0xB613D189u, 0xB9841669u, 0xCA997554u, 0xA28F6E67u, 0x3B55E66Au, 0x111FB20Eu, 0xEAEAA7F7u, 0xDA13874Au, 0x59D078DFu, 0x8314CAA0u, 0x6524378Au};
static const uint32_t d14[16] __attribute__((aligned(16))) = {0xD8DEF22Fu, 0xF07BC1D8u, 0x6EBFEEF5u, 0xC0E8F8B5u, 0xA8A11F14u, 0x3D27B625u, 0x742EAC8Au, 0xBC73D65Au, 0x77DC9B3Du, 0x7C0C62C6u, 0xD155EDCEu, 0x0C526D11u, 0xBD1EA1BEu, 0x62D6BCCAu, 0x510C0BBAu, 0x1C847123u};
static const uint32_t d15[16] __attribute__((aligned(16))) = {0x4F046E0Fu, 0xDB761463u, 0xE0156260u, 0x210C74B9u, 0xC81C1F37u, 0x2A948C30u, 0x3FC60387u, 0x7DFEAEF8u, 0xC9CD3C53u, 0x526465C4u, 0x739EC8EFu, 0xF5266FCDu, 0x10915F5Au, 0x5F3547CCu, 0xFB238E7Eu, 0x7E2198FCu};
static const uint32_t d16[16] __attribute__((aligned(16))) = {0x2D2DDC4Cu, 0x9A1804A0u, 0x66CEB9EAu, 0xFF0498C3u, 0xE7612B24u, 0x47198949u, 0x511E9040u, 0x2ED9367Eu, 0xFD2A4A0Fu, 0x6BC4190Du, 0x8ED1E4EBu, 0x11CE0AC6u, 0xC12BEFCCu, 0x3257A28Fu, 0x6B593E40u, 0x008CAE63u};
static const uint32_t d17[16] __attribute__((aligned(16))) = {0x7A95145Cu, 0x772E5693u, 0x7BAD87DBu, 0x763674D3u, 0x3331D5B0u, 0x4C5F6978u, 0xBD1CFD4Cu, 0x6C51E96Cu, 0x648273B8u, 0xF05B1326u, 0x2BD84948u, 0x4A629418u, 0xC51E1658u, 0x7900122Bu, 0x4570AB23u, 0x267E6C83u};
static const uint32_t d18[16] __attribute__((aligned(16))) = {0x5D981FCDu, 0x55B2D940u, 0xFC62132Bu, 0x7AC02358u, 0x4CAA2DA6u, 0x3EEEA2DFu, 0xE1E09946u, 0xB6E6F54Fu, 0x0532DAE6u, 0x0CF3FAF1u, 0x07E96D37u, 0x48ECA41Bu, 0x69A60B89u, 0x11E8B4CEu, 0xAFB92F4Eu, 0x50EF3D3Cu};
static const uint32_t d19[16] __attribute__((aligned(16))) = {0x1B655D77u, 0x902746BEu, 0x19BF9F11u, 0x1D66B5C7u, 0x0C720640u, 0x8A8C548Cu, 0xC4CF9D58u, 0x6FE5AFA4u, 0x91932F4Au, 0x6A33F709u, 0xCEBA1BB2u, 0x22FA789Bu, 0xCAF5DFAAu, 0xA671A119u, 0x7D24FBF9u, 0x6B0529EFu};
static const uint32_t d20[16] __attribute__((aligned(16))) = {0x6614B93Fu, 0xF96D51A9u, 0xBE48A5ACu, 0xCD5381F2u, 0x85687CEEu, 0x31C543FCu, 0x6D890D83u, 0x3818D55Bu, 0x5B134846u, 0xCB8F5FFEu, 0xF2A1775Cu, 0xA0B734F6u, 0xE7E380B7u, 0x111D0CFBu, 0x5D452239u, 0x1B915D6Au};
static const uint32_t d21[16] __attribute__((aligned(16))) = {0x41173538u, 0x5AFDC146u, 0xAD12566Eu, 0x9DDD936Fu, 0x4E59F304u, 0xBE891D1Fu, 0x223D1D9Fu, 0x96A9D91Cu, 0xE729BB1Fu, 0xF60BCE76u, 0x97D9FF0Cu, 0x1B96D62Bu, 0x7E837EF9u, 0xAEA06081u, 0x139D7137u, 0xBBD3C63Eu};

int main(void)
{
    /* ---- CASE 01 [normal] tile 4x4, md=acc0 ms2=acc1 ms1=acc2, du lieu ngau nhien ---- */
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
      __asm__ volatile(".word 0x47db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmax.w.mm acc0, acc1, acc2 */
    ct_dump(&ct_out[1]);
    ct_out[0] = 1;

    /* ---- CASE 02 [normal] tile 4x4, gia tri de doc, md=acc3 ms2=acc2 ms1=acc0 ---- */
    ct_set(6, d3);  /* ms2 */
    ct_set(4, d4);  /* ms1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x47ea1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmax.w.mm acc3, acc2, acc0 */
    ct_dump(&ct_out[129]);
    ct_out[0] = 2;

    /* ---- CASE 03 [normal] tile chua day M=3 N=2: chi 3x2 phan tu duoc tinh, phan con lai agnostic ---- */
    ct_set(5, d5);  /* acc1 ngau nhien */
    ct_set(6, d6);  /* acc2 ngau nhien */
    ct_set(7, d7);  /* acc3 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2001802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 3 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3001002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 2 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x47db1bab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmax.w.mm acc3, acc1, acc2 */
    ct_dump(&ct_out[257]);
    ct_out[0] = 3;

    /* ---- CASE 04 [edge] gia tri bien: INT32_MAX/MIN, -1, 0, tran so ---- */
    ct_set(5, d8);  /* ms2 */
    ct_set(6, d9);  /* ms1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x47db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmax.w.mm acc0, acc1, acc2 */
    ct_dump(&ct_out[385]);
    ct_out[0] = 4;

    /* ---- CASE 05 [edge] trung thanh ghi md = ms2 (ghi de len chinh nguon) ---- */
    ct_set(5, d10);  /* acc1 ngau nhien */
    ct_set(6, d11);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x47db1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmax.w.mm acc1, acc1, acc2 */
    ct_dump(&ct_out[513]);
    ct_out[0] = 5;

    /* ---- CASE 06 [edge] trung thanh ghi md = ms1 = ms2 (ca 3 la acc2) ---- */
    ct_set(6, d12);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x47eb1b2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmax.w.mm acc2, acc2, acc2 */
    ct_dump(&ct_out[641]);
    ct_out[0] = 6;

    /* ---- CASE 07 [edge] tile 1x1 (chi phan tu [0][0]) ---- */
    ct_set(4, d13);  /* acc0 ngau nhien */
    ct_set(7, d14);  /* acc3 ngau nhien */
    ct_set(5, d15);  /* acc1 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3000802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 1 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x47cb9aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmax.w.mm acc1, acc0, acc3 */
    ct_dump(&ct_out[769]);
    ct_out[0] = 7;

    /* ---- CASE 08 [edge] tile rong mtilem = 0: lenh van phai hoan thanh ---- */
    ct_set(5, d16);  /* acc1 ngau nhien */
    ct_set(6, d17);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2000002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 0 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x47db1a2b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmax.w.mm acc0, acc1, acc2 */
    ct_dump(&ct_out[897]);
    ct_out[0] = 8;

    /* ---- CASE 09 [edge] cau hinh vuot gioi han M=7 N=9 -> illegal, khong ghi md (proposal 5.5.1) ---- */
    ct_set(7, d18);  /* acc3 ngau nhien */
    ct_set(4, d19);  /* acc0 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2003802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 7 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3004802b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 9 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x47fa1aab" :: "r"(a_), "r"(b_) : "memory"); }  /* mmax.w.mm acc1, acc3, acc0 */
    ct_dump(&ct_out[1025]);
    ct_out[0] = 9;

    /* ---- CASE 10 [edge] encoding sai kich thuoc (s_size = d_size = 00) -> phai bi bo qua, trang thai khong doi ---- */
    ct_set(5, d20);  /* acc1 ngau nhien */
    ct_set(6, d21);  /* acc2 ngau nhien */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x2002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettilemi 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x3002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileni 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x1002002b" :: "r"(a_), "r"(b_) : "memory"); }  /* msettileki 4 */
    { register uint32_t a_ asm("t0") = 0x00000000u; register uint32_t b_ asm("t1") = 0x00000000u;
      __asm__ volatile(".word 0x47d3122b" :: "r"(a_), "r"(b_) : "memory"); }  /* mmax.w.mm (s_size = d_size = 00)  [phai bi tu choi] */
    ct_dump(&ct_out[1153]);
    ct_out[0] = 10;

    return 0;
}
