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
	lui	a5,%hi(.LANCHOR0+336)
	addi	a6,a4,%lo(.LANCHOR0)
	addi	a3,a3,%lo(ct_out+4)
	addi	a4,a4,%lo(.LANCHOR0)
	addi	a5,a5,%lo(.LANCHOR0+336)
.L2:
	lw	a2,0(a4)
 #APP
# 55 "test.c" 1
	fmv.w.x ft0,a2
	csrw fflags,zero
	fsqrt.s ft3,ft0,rne
	fmv.x.w a0,ft3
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
	lui	a4,%hi(ct_out+676)
	sw	a3,0(a7)
	addi	a4,a4,%lo(ct_out+676)
	mv	a3,a6
.L3:
	lw	a2,0(a3)
 #APP
# 66 "test.c" 1
	fmv.w.x ft0,a2
	csrw fflags,zero
	fsqrt.s ft3,ft0,rtz
	fmv.x.w a0,ft3
	frflags a1
# 0 "" 2
 #NO_APP
	sw	a0,0(a4)
	sw	a1,4(a4)
	addi	a3,a3,4
	addi	a4,a4,8
	bne	a3,a5,.L3
	li	a3,2
	lui	a4,%hi(ct_out+1348)
	sw	a3,0(a7)
	addi	a4,a4,%lo(ct_out+1348)
	mv	a3,a6
.L4:
	lw	a2,0(a3)
 #APP
# 77 "test.c" 1
	fmv.w.x ft0,a2
	csrw fflags,zero
	fsqrt.s ft3,ft0,rdn
	fmv.x.w a0,ft3
	frflags a1
# 0 "" 2
 #NO_APP
	sw	a0,0(a4)
	sw	a1,4(a4)
	addi	a3,a3,4
	addi	a4,a4,8
	bne	a3,a5,.L4
	li	a3,3
	lui	a4,%hi(ct_out+2020)
	sw	a3,0(a7)
	addi	a4,a4,%lo(ct_out+2020)
	mv	a3,a6
.L5:
	lw	a2,0(a3)
 #APP
# 88 "test.c" 1
	fmv.w.x ft0,a2
	csrw fflags,zero
	fsqrt.s ft3,ft0,rup
	fmv.x.w a0,ft3
	frflags a1
# 0 "" 2
 #NO_APP
	sw	a0,0(a4)
	sw	a1,4(a4)
	addi	a3,a3,4
	addi	a4,a4,8
	bne	a3,a5,.L5
	li	a3,4
	lui	a4,%hi(ct_out+2692)
	sw	a3,0(a7)
	addi	a4,a4,%lo(ct_out+2692)
	mv	a3,a6
.L6:
	lw	a2,0(a3)
 #APP
# 99 "test.c" 1
	fmv.w.x ft0,a2
	csrw fflags,zero
	fsqrt.s ft3,ft0,rmm
	fmv.x.w a0,ft3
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
	lui	a4,%hi(ct_out+3364)
	mv	a3,a5
	addi	t1,a6,432
	addi	a4,a4,%lo(ct_out+3364)
.L7:
	lw	a2,0(a3)
 #APP
# 111 "test.c" 1
	fmv.w.x ft0,a2
	csrw fflags,zero
	fsqrt.s ft3,ft0
	fmv.x.w a0,ft3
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
	lui	a4,%hi(ct_out+3556)
	mv	a3,a5
	addi	t1,a6,432
	addi	a4,a4,%lo(ct_out+3556)
.L8:
	lw	a2,0(a3)
 #APP
# 124 "test.c" 1
	fmv.w.x ft0,a2
	csrw fflags,zero
	fsqrt.s ft3,ft0
	fmv.x.w a0,ft3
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
	lui	a4,%hi(ct_out+3748)
	mv	a3,a5
	addi	t1,a6,432
	addi	a4,a4,%lo(ct_out+3748)
.L9:
	lw	a2,0(a3)
 #APP
# 137 "test.c" 1
	fmv.w.x ft0,a2
	csrw fflags,zero
	fsqrt.s ft3,ft0
	fmv.x.w a0,ft3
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
	lui	a4,%hi(ct_out+3940)
	mv	a3,a5
	addi	t1,a6,432
	addi	a4,a4,%lo(ct_out+3940)
.L10:
	lw	a2,0(a3)
 #APP
# 150 "test.c" 1
	fmv.w.x ft0,a2
	csrw fflags,zero
	fsqrt.s ft3,ft0
	fmv.x.w a0,ft3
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
	lui	a4,%hi(ct_out+4132)
	addi	a6,a6,432
	addi	a4,a4,%lo(ct_out+4132)
.L11:
	lw	a3,0(a5)
 #APP
# 163 "test.c" 1
	fmv.w.x ft0,a3
	csrw fflags,zero
	fsqrt.s ft3,ft0
	fmv.x.w a1,ft3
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
	.size	in0, 336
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
	.word	1082130432
	.word	1074790400
	.word	1048576000
	.word	4
	.word	4194304
	.word	1647462400
	.word	1159572403
	.word	2136919296
	.word	1085886439
	.word	201326592
	.word	447367060
	.word	459057969
	.word	142218240
	.word	2131944800
	.word	199103995
	.word	471504702
	.word	718407816
	.word	2818656
	.word	1397967881
	.word	1089470464
	.word	1213191961
	.word	202782678
	.word	811139533
	.word	1957109035
	.word	255473379
	.word	1694905907
	.word	1098765006
	.word	1058326493
	.word	2131192615
	.word	1857006289
	.word	91054080
	.word	1497346893
	.word	4108357
	.word	511705088
	.word	100663296
	.word	5150193
	.word	1097787815
	.word	1205400477
	.word	865930330
	.word	668714734
	.word	2131742250
	.word	2032498530
	.word	99431269
	.word	312437984
	.word	1084705427
	.word	584980504
	.word	5156577
	.word	1052223964
	.word	1047046229
	.word	1051277159
	.word	249737731
	.word	1079560171
	.word	1403224155
	.word	4047296
	.word	25001984
	.word	653382806
	.word	1927510411
	.word	1825635192
	.word	1447656630
	.word	1170147417
	.word	2028854898
	.word	-686075040
	.word	-2031523866
	.word	-2031317558
	.word	-1552089088
	.type	in1, @object
	.size	in1, 96
in1:
	.word	1082130432
	.word	1074790400
	.word	1048576000
	.word	4
	.word	4194304
	.word	1647462400
	.word	1159572403
	.word	2136919296
	.word	1085886439
	.word	201326592
	.word	447367060
	.word	459057969
	.word	142218240
	.word	2131944800
	.word	199103995
	.word	471504702
	.word	718407816
	.word	2818656
	.word	1397967881
	.word	1089470464
	.word	1213191961
	.word	202782678
	.word	811139533
	.word	1957109035
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 4324
ct_out:
	.zero	4324
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
