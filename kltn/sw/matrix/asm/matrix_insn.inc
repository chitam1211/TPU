/* matrix_insn.inc - macro GNU as cho cac lenh ma tran (opcode custom-1 = 0x2B, RV32IF + CV-X-IF + core ma tran).
 * FILE SINH TU DONG boi verify/matrix/ctest/tools/gen_matrix_inc.py tu bang MNEMONICS trong ctgen.py - sua o do.
 *
 * Dung:  .include "matrix_insn.inc"   (gcc -I <thu muc chua file>), roi viet lenh bang ten:
 *          mzero acc0
 *          msettilem t3                      msettilemi 4
 *          mlae8 tr0, (t4), a6               msce32 acc0, (t4), t3
 *          mmacc.w.b acc0, tr1, tr0          madd.w.mm acc0, acc1, acc2
 * Moi macro sinh dung 1 `.word` (khong doi tu vung / thanh ghi); thu tu toan hanh nhu de xuat ma tran: md truoc.
 * Toan hanh: "M" thanh ghi ma tran tr0..tr3 / acc0..acc3 (hoac so 0..7), "G" GPR (ten ABI hoac xN, co the viet
 * (t0)), "I3" / "I10" so nguyen khong dau 3 / 10 bit. Sai ten GPR hoac ngoai khoang -> loi khi hop dich.
 * Khong dung chu thich kieu `#` de file di qua duoc cpp cua file .S.
 */
	.ifndef MATRIX_INSN_INC
	.set MATRIX_INSN_INC, 1

	.set tr0, 0
	.set tr1, 1
	.set tr2, 2
	.set tr3, 3
	.set acc0, 4
	.set acc1, 5
	.set acc2, 6
	.set acc3, 7

/* _mxg reg, dst: dst = so thanh ghi (0..31) cua ten GPR reg (zero, ra, ..., t6, fp, x0..x31, co the trong ngoac) */
	.macro _mxg reg, dst
	.set \dst, -1
	.set _mxn, 0
	.irp r, zero,ra,sp,gp,tp,t0,t1,t2,s0,s1,a0,a1,a2,a3,a4,a5,a6,a7,s2,s3,s4,s5,s6,s7,s8,s9,s10,s11,t3,t4,t5,t6
	.ifc \reg,\r
	.set \dst, _mxn
	.endif
	.ifc \reg,(\r)
	.set \dst, _mxn
	.endif
	.set _mxn, _mxn+1
	.endr
	.irp n,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
	.ifc \reg,x\n
	.set \dst, \n
	.endif
	.ifc \reg,(x\n)
	.set \dst, \n
	.endif
	.endr
	.ifc \reg,fp
	.set \dst, 8
	.endif
	.ifc \reg,(fp)
	.set \dst, 8
	.endif
	.if \dst < 0
	.error "matrix_insn.inc: ten thanh ghi GPR khong hop le"
	.endif
	.endm

/* Danh sach 58 lenh (m = thanh ghi ma tran, r = GPR):
 *   msettilek r
 *   msettileki uimm10
 *   msettilem r
 *   msettilemi uimm10
 *   msettilen r
 *   msettileni uimm10
 *   mrelease
 *   mlae8 m, r, r
 *   mlae32 m, r, r
 *   mlbe8 m, r, r
 *   mlbe32 m, r, r
 *   mlce32 m, r, r
 *   msae8 m, r, r
 *   msae32 m, r, r
 *   msbe8 m, r, r
 *   msbe32 m, r, r
 *   msce32 m, r, r
 *   mmaccu.w.b m, m, m
 *   mmaccus.w.b m, m, m
 *   mmaccsu.w.b m, m, m
 *   mmacc.w.b m, m, m
 *   mfmacc.s m, m, m
 *   madd.w.mm m, m, m
 *   madd.w.mv.i m, m, m, imm3
 *   msub.w.mm m, m, m
 *   msub.w.mv.i m, m, m, imm3
 *   mmul.w.mm m, m, m
 *   mmul.w.mv.i m, m, m, imm3
 *   mmulh.w.mm m, m, m
 *   mmulh.w.mv.i m, m, m, imm3
 *   mmax.w.mm m, m, m
 *   mmax.w.mv.i m, m, m, imm3
 *   mumax.w.mm m, m, m
 *   mumax.w.mv.i m, m, m, imm3
 *   mmin.w.mm m, m, m
 *   mmin.w.mv.i m, m, m, imm3
 *   mumin.w.mm m, m, m
 *   mumin.w.mv.i m, m, m, imm3
 *   msrl.w.mm m, m, m
 *   msrl.w.mv.i m, m, m, imm3
 *   msll.w.mm m, m, m
 *   msll.w.mv.i m, m, m, imm3
 *   msra.w.mm m, m, m
 *   msra.w.mv.i m, m, m, imm3
 *   mfadd.s.mm m, m, m
 *   mfsub.s.mm m, m, m
 *   mfmul.s.mm m, m, m
 *   mfmax.s.mm m, m, m
 *   mfmin.s.mm m, m, m
 *   mzero m
 *   mmov.mm m, m
 *   mmovw.x.m r, m, r
 *   mmovw.m.x m, r, r
 *   mdupw.m.x m, r
 *   mrslidedown m, m, imm3
 *   mrslideup m, m, imm3
 *   mcslidedown.w m, m, imm3
 *   mcslideup.w m, m, imm3
 */
	.macro msettilek p0
	_mxg \p0, _mxv0
	.word 0x1200002b | (_mxv0 << 15)
	.endm
	.macro msettileki p0
	.if ((\p0) < 0) | ((\p0) > 1023)
	.error "msettileki: toan hanh 1 ngoai khoang 0..1023"
	.endif
	.word 0x1000002b | ((\p0) << 15)
	.endm
	.macro msettilem p0
	_mxg \p0, _mxv0
	.word 0x2200002b | (_mxv0 << 15)
	.endm
	.macro msettilemi p0
	.if ((\p0) < 0) | ((\p0) > 1023)
	.error "msettilemi: toan hanh 1 ngoai khoang 0..1023"
	.endif
	.word 0x2000002b | ((\p0) << 15)
	.endm
	.macro msettilen p0
	_mxg \p0, _mxv0
	.word 0x3200002b | (_mxv0 << 15)
	.endm
	.macro msettileni p0
	.if ((\p0) < 0) | ((\p0) > 1023)
	.error "msettileni: toan hanh 1 ngoai khoang 0..1023"
	.endif
	.word 0x3000002b | ((\p0) << 15)
	.endm
	.macro mrelease
	.word 0x0000002b
	.endm
	.macro mlae8 p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mlae8: toan hanh 1 ngoai khoang 0..7"
	.endif
	_mxg \p1, _mxv1
	_mxg \p2, _mxv2
	.word 0x0400002b | ((\p0) << 7) | (_mxv1 << 15) | (_mxv2 << 20)
	.endm
	.macro mlae32 p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mlae32: toan hanh 1 ngoai khoang 0..7"
	.endif
	_mxg \p1, _mxv1
	_mxg \p2, _mxv2
	.word 0x0400082b | ((\p0) << 7) | (_mxv1 << 15) | (_mxv2 << 20)
	.endm
	.macro mlbe8 p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mlbe8: toan hanh 1 ngoai khoang 0..7"
	.endif
	_mxg \p1, _mxv1
	_mxg \p2, _mxv2
	.word 0x1400002b | ((\p0) << 7) | (_mxv1 << 15) | (_mxv2 << 20)
	.endm
	.macro mlbe32 p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mlbe32: toan hanh 1 ngoai khoang 0..7"
	.endif
	_mxg \p1, _mxv1
	_mxg \p2, _mxv2
	.word 0x1400082b | ((\p0) << 7) | (_mxv1 << 15) | (_mxv2 << 20)
	.endm
	.macro mlce32 p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mlce32: toan hanh 1 ngoai khoang 0..7"
	.endif
	_mxg \p1, _mxv1
	_mxg \p2, _mxv2
	.word 0x2400082b | ((\p0) << 7) | (_mxv1 << 15) | (_mxv2 << 20)
	.endm
	.macro msae8 p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "msae8: toan hanh 1 ngoai khoang 0..7"
	.endif
	_mxg \p1, _mxv1
	_mxg \p2, _mxv2
	.word 0x0600002b | ((\p0) << 7) | (_mxv1 << 15) | (_mxv2 << 20)
	.endm
	.macro msae32 p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "msae32: toan hanh 1 ngoai khoang 0..7"
	.endif
	_mxg \p1, _mxv1
	_mxg \p2, _mxv2
	.word 0x0600082b | ((\p0) << 7) | (_mxv1 << 15) | (_mxv2 << 20)
	.endm
	.macro msbe8 p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "msbe8: toan hanh 1 ngoai khoang 0..7"
	.endif
	_mxg \p1, _mxv1
	_mxg \p2, _mxv2
	.word 0x1600002b | ((\p0) << 7) | (_mxv1 << 15) | (_mxv2 << 20)
	.endm
	.macro msbe32 p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "msbe32: toan hanh 1 ngoai khoang 0..7"
	.endif
	_mxg \p1, _mxv1
	_mxg \p2, _mxv2
	.word 0x1600082b | ((\p0) << 7) | (_mxv1 << 15) | (_mxv2 << 20)
	.endm
	.macro msce32 p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "msce32: toan hanh 1 ngoai khoang 0..7"
	.endif
	_mxg \p1, _mxv1
	_mxg \p2, _mxv2
	.word 0x2600082b | ((\p0) << 7) | (_mxv1 << 15) | (_mxv2 << 20)
	.endm
	.macro mmaccu.w.b p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mmaccu.w.b: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mmaccu.w.b: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mmaccu.w.b: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x1800082b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15)
	.endm
	.macro mmaccus.w.b p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mmaccus.w.b: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mmaccus.w.b: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mmaccus.w.b: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x1880082b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15)
	.endm
	.macro mmaccsu.w.b p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mmaccsu.w.b: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mmaccsu.w.b: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mmaccsu.w.b: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x1900082b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15)
	.endm
	.macro mmacc.w.b p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mmacc.w.b: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mmacc.w.b: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mmacc.w.b: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x1980082b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15)
	.endm
	.macro mfmacc.s p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mfmacc.s: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mfmacc.s: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mfmacc.s: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x0808082b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15)
	.endm
	.macro madd.w.mm p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "madd.w.mm: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "madd.w.mm: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "madd.w.mm: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x0788182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15)
	.endm
	.macro madd.w.mv.i p0, p1, p2, p3
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "madd.w.mv.i: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "madd.w.mv.i: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "madd.w.mv.i: toan hanh 3 ngoai khoang 0..7"
	.endif
	.if ((\p3) < 0) | ((\p3) > 7)
	.error "madd.w.mv.i: toan hanh 4 ngoai khoang 0..7"
	.endif
	.word 0x0408182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15) | ((\p3) << 23)
	.endm
	.macro msub.w.mm p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "msub.w.mm: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "msub.w.mm: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "msub.w.mm: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x1788182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15)
	.endm
	.macro msub.w.mv.i p0, p1, p2, p3
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "msub.w.mv.i: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "msub.w.mv.i: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "msub.w.mv.i: toan hanh 3 ngoai khoang 0..7"
	.endif
	.if ((\p3) < 0) | ((\p3) > 7)
	.error "msub.w.mv.i: toan hanh 4 ngoai khoang 0..7"
	.endif
	.word 0x1408182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15) | ((\p3) << 23)
	.endm
	.macro mmul.w.mm p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mmul.w.mm: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mmul.w.mm: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mmul.w.mm: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x2788182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15)
	.endm
	.macro mmul.w.mv.i p0, p1, p2, p3
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mmul.w.mv.i: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mmul.w.mv.i: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mmul.w.mv.i: toan hanh 3 ngoai khoang 0..7"
	.endif
	.if ((\p3) < 0) | ((\p3) > 7)
	.error "mmul.w.mv.i: toan hanh 4 ngoai khoang 0..7"
	.endif
	.word 0x2408182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15) | ((\p3) << 23)
	.endm
	.macro mmulh.w.mm p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mmulh.w.mm: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mmulh.w.mm: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mmulh.w.mm: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x3788182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15)
	.endm
	.macro mmulh.w.mv.i p0, p1, p2, p3
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mmulh.w.mv.i: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mmulh.w.mv.i: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mmulh.w.mv.i: toan hanh 3 ngoai khoang 0..7"
	.endif
	.if ((\p3) < 0) | ((\p3) > 7)
	.error "mmulh.w.mv.i: toan hanh 4 ngoai khoang 0..7"
	.endif
	.word 0x3408182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15) | ((\p3) << 23)
	.endm
	.macro mmax.w.mm p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mmax.w.mm: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mmax.w.mm: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mmax.w.mm: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x4788182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15)
	.endm
	.macro mmax.w.mv.i p0, p1, p2, p3
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mmax.w.mv.i: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mmax.w.mv.i: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mmax.w.mv.i: toan hanh 3 ngoai khoang 0..7"
	.endif
	.if ((\p3) < 0) | ((\p3) > 7)
	.error "mmax.w.mv.i: toan hanh 4 ngoai khoang 0..7"
	.endif
	.word 0x4408182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15) | ((\p3) << 23)
	.endm
	.macro mumax.w.mm p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mumax.w.mm: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mumax.w.mm: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mumax.w.mm: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x5788182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15)
	.endm
	.macro mumax.w.mv.i p0, p1, p2, p3
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mumax.w.mv.i: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mumax.w.mv.i: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mumax.w.mv.i: toan hanh 3 ngoai khoang 0..7"
	.endif
	.if ((\p3) < 0) | ((\p3) > 7)
	.error "mumax.w.mv.i: toan hanh 4 ngoai khoang 0..7"
	.endif
	.word 0x5408182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15) | ((\p3) << 23)
	.endm
	.macro mmin.w.mm p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mmin.w.mm: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mmin.w.mm: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mmin.w.mm: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x6788182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15)
	.endm
	.macro mmin.w.mv.i p0, p1, p2, p3
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mmin.w.mv.i: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mmin.w.mv.i: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mmin.w.mv.i: toan hanh 3 ngoai khoang 0..7"
	.endif
	.if ((\p3) < 0) | ((\p3) > 7)
	.error "mmin.w.mv.i: toan hanh 4 ngoai khoang 0..7"
	.endif
	.word 0x6408182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15) | ((\p3) << 23)
	.endm
	.macro mumin.w.mm p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mumin.w.mm: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mumin.w.mm: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mumin.w.mm: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x7788182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15)
	.endm
	.macro mumin.w.mv.i p0, p1, p2, p3
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mumin.w.mv.i: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mumin.w.mv.i: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mumin.w.mv.i: toan hanh 3 ngoai khoang 0..7"
	.endif
	.if ((\p3) < 0) | ((\p3) > 7)
	.error "mumin.w.mv.i: toan hanh 4 ngoai khoang 0..7"
	.endif
	.word 0x7408182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15) | ((\p3) << 23)
	.endm
	.macro msrl.w.mm p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "msrl.w.mm: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "msrl.w.mm: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "msrl.w.mm: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x8788182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15)
	.endm
	.macro msrl.w.mv.i p0, p1, p2, p3
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "msrl.w.mv.i: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "msrl.w.mv.i: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "msrl.w.mv.i: toan hanh 3 ngoai khoang 0..7"
	.endif
	.if ((\p3) < 0) | ((\p3) > 7)
	.error "msrl.w.mv.i: toan hanh 4 ngoai khoang 0..7"
	.endif
	.word 0x8408182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15) | ((\p3) << 23)
	.endm
	.macro msll.w.mm p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "msll.w.mm: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "msll.w.mm: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "msll.w.mm: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x9788182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15)
	.endm
	.macro msll.w.mv.i p0, p1, p2, p3
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "msll.w.mv.i: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "msll.w.mv.i: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "msll.w.mv.i: toan hanh 3 ngoai khoang 0..7"
	.endif
	.if ((\p3) < 0) | ((\p3) > 7)
	.error "msll.w.mv.i: toan hanh 4 ngoai khoang 0..7"
	.endif
	.word 0x9408182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15) | ((\p3) << 23)
	.endm
	.macro msra.w.mm p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "msra.w.mm: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "msra.w.mm: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "msra.w.mm: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0xa788182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15)
	.endm
	.macro msra.w.mv.i p0, p1, p2, p3
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "msra.w.mv.i: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "msra.w.mv.i: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "msra.w.mv.i: toan hanh 3 ngoai khoang 0..7"
	.endif
	.if ((\p3) < 0) | ((\p3) > 7)
	.error "msra.w.mv.i: toan hanh 4 ngoai khoang 0..7"
	.endif
	.word 0xa408182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15) | ((\p3) << 23)
	.endm
	.macro mfadd.s.mm p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mfadd.s.mm: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mfadd.s.mm: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mfadd.s.mm: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x0b88182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15)
	.endm
	.macro mfsub.s.mm p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mfsub.s.mm: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mfsub.s.mm: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mfsub.s.mm: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x1b88182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15)
	.endm
	.macro mfmul.s.mm p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mfmul.s.mm: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mfmul.s.mm: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mfmul.s.mm: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x2b88182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15)
	.endm
	.macro mfmax.s.mm p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mfmax.s.mm: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mfmax.s.mm: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mfmax.s.mm: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x3b88182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15)
	.endm
	.macro mfmin.s.mm p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mfmin.s.mm: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mfmin.s.mm: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mfmin.s.mm: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x4b88182b | ((\p0) << 7) | ((\p1) << 20) | ((\p2) << 15)
	.endm
	.macro mzero p0
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mzero: toan hanh 1 ngoai khoang 0..7"
	.endif
	.word 0x0c00002b | ((\p0) << 7)
	.endm
	.macro mmov.mm p0, p1
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mmov.mm: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mmov.mm: toan hanh 2 ngoai khoang 0..7"
	.endif
	.word 0x1c00002b | ((\p0) << 7) | ((\p1) << 15)
	.endm
	.macro mmovw.x.m p0, p1, p2
	_mxg \p0, _mxv0
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mmovw.x.m: toan hanh 2 ngoai khoang 0..7"
	.endif
	_mxg \p2, _mxv2
	.word 0x2d00002b | (_mxv0 << 7) | ((\p1) << 20) | (_mxv2 << 15)
	.endm
	.macro mmovw.m.x p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mmovw.m.x: toan hanh 1 ngoai khoang 0..7"
	.endif
	_mxg \p1, _mxv1
	_mxg \p2, _mxv2
	.word 0x3e00082b | ((\p0) << 7) | (_mxv1 << 20) | (_mxv2 << 15)
	.endm
	.macro mdupw.m.x p0, p1
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mdupw.m.x: toan hanh 1 ngoai khoang 0..7"
	.endif
	_mxg \p1, _mxv1
	.word 0x3c00082b | ((\p0) << 7) | (_mxv1 << 20)
	.endm
	.macro mrslidedown p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mrslidedown: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mrslidedown: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mrslidedown: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x5c00002b | ((\p0) << 7) | ((\p1) << 15) | ((\p2) << 23)
	.endm
	.macro mrslideup p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mrslideup: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mrslideup: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mrslideup: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x6c00002b | ((\p0) << 7) | ((\p1) << 15) | ((\p2) << 23)
	.endm
	.macro mcslidedown.w p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mcslidedown.w: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mcslidedown.w: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mcslidedown.w: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x7c08082b | ((\p0) << 7) | ((\p1) << 15) | ((\p2) << 23)
	.endm
	.macro mcslideup.w p0, p1, p2
	.if ((\p0) < 0) | ((\p0) > 7)
	.error "mcslideup.w: toan hanh 1 ngoai khoang 0..7"
	.endif
	.if ((\p1) < 0) | ((\p1) > 7)
	.error "mcslideup.w: toan hanh 2 ngoai khoang 0..7"
	.endif
	.if ((\p2) < 0) | ((\p2) > 7)
	.error "mcslideup.w: toan hanh 3 ngoai khoang 0..7"
	.endif
	.word 0x8c08082b | ((\p0) << 7) | ((\p1) << 15) | ((\p2) << 23)
	.endm

	.endif
