# Sinh boi gen_asm.py: riscv64-unknown-elf-gcc -march=rv32if -mabi=ilp32 -O2 -ffreestanding -nostdlib -nostartfiles -fno-builtin -Wall -I runtime -S test.c -o test.s   [riscv64-unknown-elf-gcc (14.2.0+19) 14.2.0]
# FILE SINH TU DONG tu test.c (sua file C roi chay lai gen_asm.py). Build chi assemble + link file nay.
	.file	"test.c"
	.option nopic
	.attribute arch, "rv32i2p1_f2p2_zicsr2p0"
	.attribute unaligned_access, 0
	.attribute stack_align, 16
	.text
	.section	.text.startup,"ax",@progbits
	.align	2
	.globl	main
	.type	main, @function
main:
	lui	a4,%hi(.LANCHOR0)
	lui	a3,%hi(ct_out+4)
	lui	a5,%hi(.LANCHOR0+300)
	addi	a6,a4,%lo(.LANCHOR0)
	addi	a3,a3,%lo(ct_out+4)
	addi	a4,a4,%lo(.LANCHOR0)
	addi	a5,a5,%lo(.LANCHOR0+300)
.L2:
	lw	a2,0(a4)
 #APP
# 55 "test.c" 1
	fmv.w.x ft0,a2
	csrw fflags,zero
	fcvt.wu.s a0,ft0,rne
	frflags a1
# 0 "" 2
 #NO_APP
	sw	a0,0(a3)
	sw	a1,4(a3)
	addi	a4,a4,4
	addi	a3,a3,8
	bne	a4,a5,.L2
	lui	a7,%hi(ct_out)
	li	a3,1
	addi	a7,a7,%lo(ct_out)
	lui	a4,%hi(ct_out+604)
	sw	a3,0(a7)
	addi	a4,a4,%lo(ct_out+604)
	mv	a3,a6
.L3:
	lw	a2,0(a3)
 #APP
# 66 "test.c" 1
	fmv.w.x ft0,a2
	csrw fflags,zero
	fcvt.wu.s a0,ft0,rtz
	frflags a1
# 0 "" 2
 #NO_APP
	sw	a0,0(a4)
	sw	a1,4(a4)
	addi	a3,a3,4
	addi	a4,a4,8
	bne	a3,a5,.L3
	li	a3,2
	lui	a4,%hi(ct_out+1204)
	sw	a3,0(a7)
	addi	a4,a4,%lo(ct_out+1204)
	mv	a3,a6
.L4:
	lw	a2,0(a3)
 #APP
# 77 "test.c" 1
	fmv.w.x ft0,a2
	csrw fflags,zero
	fcvt.wu.s a0,ft0,rdn
	frflags a1
# 0 "" 2
 #NO_APP
	sw	a0,0(a4)
	sw	a1,4(a4)
	addi	a3,a3,4
	addi	a4,a4,8
	bne	a3,a5,.L4
	li	a3,3
	lui	a4,%hi(ct_out+1804)
	sw	a3,0(a7)
	addi	a4,a4,%lo(ct_out+1804)
	mv	a3,a6
.L5:
	lw	a2,0(a3)
 #APP
# 88 "test.c" 1
	fmv.w.x ft0,a2
	csrw fflags,zero
	fcvt.wu.s a0,ft0,rup
	frflags a1
# 0 "" 2
 #NO_APP
	sw	a0,0(a4)
	sw	a1,4(a4)
	addi	a3,a3,4
	addi	a4,a4,8
	bne	a3,a5,.L5
	li	a3,4
	lui	a4,%hi(ct_out+2404)
	sw	a3,0(a7)
	addi	a4,a4,%lo(ct_out+2404)
	mv	a3,a6
.L6:
	lw	a2,0(a3)
 #APP
# 99 "test.c" 1
	fmv.w.x ft0,a2
	csrw fflags,zero
	fcvt.wu.s a0,ft0,rmm
	frflags a1
# 0 "" 2
 #NO_APP
	sw	a0,0(a4)
	sw	a1,4(a4)
	addi	a3,a3,4
	addi	a4,a4,8
	bne	a3,a5,.L6
	li	a4,5
	sw	a4,0(a7)
	li	a4,0
 #APP
# 108 "test.c" 1
	fsrm a4
# 0 "" 2
 #NO_APP
	lui	a4,%hi(ct_out+3004)
	mv	a3,a5
	addi	t1,a6,404
	addi	a4,a4,%lo(ct_out+3004)
.L7:
	lw	a2,0(a3)
 #APP
# 111 "test.c" 1
	fmv.w.x ft0,a2
	csrw fflags,zero
	fcvt.wu.s a0,ft0
	frflags a1
# 0 "" 2
 #NO_APP
	sw	a0,0(a4)
	sw	a1,4(a4)
	addi	a3,a3,4
	addi	a4,a4,8
	bne	a3,t1,.L7
 #APP
# 114 "test.c" 1
	fsrm zero
# 0 "" 2
 #NO_APP
	li	a4,6
	sw	a4,0(a7)
	li	a4,1
 #APP
# 121 "test.c" 1
	fsrm a4
# 0 "" 2
 #NO_APP
	lui	a4,%hi(ct_out+3212)
	mv	a3,a5
	addi	t1,a6,404
	addi	a4,a4,%lo(ct_out+3212)
.L8:
	lw	a2,0(a3)
 #APP
# 124 "test.c" 1
	fmv.w.x ft0,a2
	csrw fflags,zero
	fcvt.wu.s a0,ft0
	frflags a1
# 0 "" 2
 #NO_APP
	sw	a0,0(a4)
	sw	a1,4(a4)
	addi	a3,a3,4
	addi	a4,a4,8
	bne	a3,t1,.L8
 #APP
# 127 "test.c" 1
	fsrm zero
# 0 "" 2
 #NO_APP
	li	a4,7
	sw	a4,0(a7)
	li	a4,2
 #APP
# 134 "test.c" 1
	fsrm a4
# 0 "" 2
 #NO_APP
	lui	a4,%hi(ct_out+3420)
	mv	a3,a5
	addi	t1,a6,404
	addi	a4,a4,%lo(ct_out+3420)
.L9:
	lw	a2,0(a3)
 #APP
# 137 "test.c" 1
	fmv.w.x ft0,a2
	csrw fflags,zero
	fcvt.wu.s a0,ft0
	frflags a1
# 0 "" 2
 #NO_APP
	sw	a0,0(a4)
	sw	a1,4(a4)
	addi	a3,a3,4
	addi	a4,a4,8
	bne	a3,t1,.L9
 #APP
# 140 "test.c" 1
	fsrm zero
# 0 "" 2
 #NO_APP
	li	a4,8
	sw	a4,0(a7)
	li	a4,3
 #APP
# 147 "test.c" 1
	fsrm a4
# 0 "" 2
 #NO_APP
	lui	a4,%hi(ct_out+3628)
	mv	a3,a5
	addi	t1,a6,404
	addi	a4,a4,%lo(ct_out+3628)
.L10:
	lw	a2,0(a3)
 #APP
# 150 "test.c" 1
	fmv.w.x ft0,a2
	csrw fflags,zero
	fcvt.wu.s a0,ft0
	frflags a1
# 0 "" 2
 #NO_APP
	sw	a0,0(a4)
	sw	a1,4(a4)
	addi	a3,a3,4
	addi	a4,a4,8
	bne	a3,t1,.L10
 #APP
# 153 "test.c" 1
	fsrm zero
# 0 "" 2
 #NO_APP
	li	a4,9
	sw	a4,0(a7)
	li	a4,4
 #APP
# 160 "test.c" 1
	fsrm a4
# 0 "" 2
 #NO_APP
	lui	a4,%hi(ct_out+3836)
	addi	a6,a6,404
	addi	a4,a4,%lo(ct_out+3836)
.L11:
	lw	a3,0(a5)
 #APP
# 163 "test.c" 1
	fmv.w.x ft0,a3
	csrw fflags,zero
	fcvt.wu.s a1,ft0
	frflags a2
# 0 "" 2
 #NO_APP
	sw	a1,0(a4)
	sw	a2,4(a4)
	addi	a5,a5,4
	addi	a4,a4,8
	bne	a5,a6,.L11
 #APP
# 166 "test.c" 1
	fsrm zero
# 0 "" 2
 #NO_APP
	li	a5,10
	sw	a5,0(a7)
	li	a0,0
	ret
	.size	main, .-main
	.globl	ct_out
	.section	.rodata
	.align	2
	.set	.LANCHOR0,. + 0
	.type	in0, @object
	.size	in0, 300
in0:
	.word	0
	.word	-2147483648
	.word	1
	.word	-2147483647
	.word	8388607
	.word	8388608
	.word	-2139095040
	.word	1065353216
	.word	-1082130432
	.word	1069547520
	.word	-1068953637
	.word	2139095039
	.word	-8388609
	.word	2139095040
	.word	-8388608
	.word	2143289344
	.word	-4119739
	.word	2139095041
	.word	-6291455
	.word	1325400064
	.word	1325400063
	.word	-822083584
	.word	-822083583
	.word	1333788672
	.word	1333788671
	.word	1056964608
	.word	-1090519040
	.word	1069547520
	.word	-1077936128
	.word	1075838976
	.word	-1071644672
	.word	1056964607
	.word	-1082130432
	.word	1065353215
	.word	-1082130433
	.word	1074790400
	.word	-823159896
	.word	1136656384
	.word	1133315328
	.word	-1084708097
	.word	1333015517
	.word	1317176093
	.word	-1076872808
	.word	1061439336
	.word	1337057280
	.word	1322214560
	.word	-809566602
	.word	1069612544
	.word	-806644306
	.word	1063377275
	.word	1333788672
	.word	1325421542
	.word	-825962023
	.word	-817704453
	.word	1336015133
	.word	-1087991319
	.word	1136916206
	.word	-806386718
	.word	1071543697
	.word	1061658263
	.word	1318615127
	.word	1140744042
	.word	1322361629
	.word	-1066664481
	.word	-814762403
	.word	-830354900
	.word	-1072612562
	.word	-882756620
	.word	-1082450270
	.word	1259997678
	.word	-813222682
	.word	-827882803
	.word	1331167232
	.word	-883983853
	.word	1069965717
	.type	in1, @object
	.size	in1, 104
in1:
	.word	1325400064
	.word	1325400063
	.word	-822083584
	.word	-822083583
	.word	1333788672
	.word	1333788671
	.word	1056964608
	.word	-1090519040
	.word	1069547520
	.word	-1077936128
	.word	1075838976
	.word	-1071644672
	.word	1056964607
	.word	-1082130432
	.word	1065353215
	.word	-1082130433
	.word	1074790400
	.word	-823159896
	.word	1136656384
	.word	1133315328
	.word	-1084708097
	.word	1333015517
	.word	1317176093
	.word	-1076872808
	.word	1061439336
	.word	1337057280
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 4044
ct_out:
	.zero	4044
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
