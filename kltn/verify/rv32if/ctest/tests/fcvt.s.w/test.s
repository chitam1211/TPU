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
	lui	a5,%hi(.LANCHOR0+256)
	addi	a6,a4,%lo(.LANCHOR0)
	addi	a3,a3,%lo(ct_out+4)
	addi	a4,a4,%lo(.LANCHOR0)
	addi	a5,a5,%lo(.LANCHOR0+256)
.L2:
	lw	a2,0(a4)
 #APP
# 52 "test.c" 1
	csrw fflags,zero
	fcvt.s.w ft3,a2,rne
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
	lui	a4,%hi(ct_out+516)
	sw	a3,0(a7)
	addi	a4,a4,%lo(ct_out+516)
	mv	a3,a6
.L3:
	lw	a2,0(a3)
 #APP
# 63 "test.c" 1
	csrw fflags,zero
	fcvt.s.w ft3,a2,rtz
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
	lui	a4,%hi(ct_out+1028)
	sw	a3,0(a7)
	addi	a4,a4,%lo(ct_out+1028)
	mv	a3,a6
.L4:
	lw	a2,0(a3)
 #APP
# 74 "test.c" 1
	csrw fflags,zero
	fcvt.s.w ft3,a2,rdn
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
	lui	a4,%hi(ct_out+1540)
	sw	a3,0(a7)
	addi	a4,a4,%lo(ct_out+1540)
	mv	a3,a6
.L5:
	lw	a2,0(a3)
 #APP
# 85 "test.c" 1
	csrw fflags,zero
	fcvt.s.w ft3,a2,rup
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
	lui	a4,%hi(ct_out+2052)
	sw	a3,0(a7)
	addi	a4,a4,%lo(ct_out+2052)
	mv	a3,a6
.L6:
	lw	a2,0(a3)
 #APP
# 96 "test.c" 1
	csrw fflags,zero
	fcvt.s.w ft3,a2,rmm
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
# 105 "test.c" 1
	fsrm a4
# 0 "" 2
 #NO_APP
	lui	a4,%hi(ct_out+2564)
	mv	a3,a5
	addi	t1,a6,352
	addi	a4,a4,%lo(ct_out+2564)
.L7:
	lw	a2,0(a3)
 #APP
# 108 "test.c" 1
	csrw fflags,zero
	fcvt.s.w ft3,a2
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
# 111 "test.c" 1
	fsrm zero
# 0 "" 2
 #NO_APP
	li	a4,6
	sw	a4,0(a7)
	li	a4,1
 #APP
# 118 "test.c" 1
	fsrm a4
# 0 "" 2
 #NO_APP
	lui	a4,%hi(ct_out+2756)
	mv	a3,a5
	addi	t1,a6,352
	addi	a4,a4,%lo(ct_out+2756)
.L8:
	lw	a2,0(a3)
 #APP
# 121 "test.c" 1
	csrw fflags,zero
	fcvt.s.w ft3,a2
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
# 124 "test.c" 1
	fsrm zero
# 0 "" 2
 #NO_APP
	li	a4,7
	sw	a4,0(a7)
	li	a4,2
 #APP
# 131 "test.c" 1
	fsrm a4
# 0 "" 2
 #NO_APP
	lui	a4,%hi(ct_out+2948)
	mv	a3,a5
	addi	t1,a6,352
	addi	a4,a4,%lo(ct_out+2948)
.L9:
	lw	a2,0(a3)
 #APP
# 134 "test.c" 1
	csrw fflags,zero
	fcvt.s.w ft3,a2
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
# 137 "test.c" 1
	fsrm zero
# 0 "" 2
 #NO_APP
	li	a4,8
	sw	a4,0(a7)
	li	a4,3
 #APP
# 144 "test.c" 1
	fsrm a4
# 0 "" 2
 #NO_APP
	lui	a4,%hi(ct_out+3140)
	mv	a3,a5
	addi	t1,a6,352
	addi	a4,a4,%lo(ct_out+3140)
.L10:
	lw	a2,0(a3)
 #APP
# 147 "test.c" 1
	csrw fflags,zero
	fcvt.s.w ft3,a2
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
# 150 "test.c" 1
	fsrm zero
# 0 "" 2
 #NO_APP
	li	a4,9
	sw	a4,0(a7)
	li	a4,4
 #APP
# 157 "test.c" 1
	fsrm a4
# 0 "" 2
 #NO_APP
	lui	a4,%hi(ct_out+3332)
	addi	a6,a6,352
	addi	a4,a4,%lo(ct_out+3332)
.L11:
	lw	a3,0(a5)
 #APP
# 160 "test.c" 1
	csrw fflags,zero
	fcvt.s.w ft3,a3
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
# 163 "test.c" 1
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
	.size	in0, 256
in0:
	.word	0
	.word	1
	.word	-1
	.word	2147483647
	.word	-2147483648
	.word	-2147483647
	.word	16777216
	.word	16777217
	.word	16777219
	.word	16777215
	.word	-16777215
	.word	2147483584
	.word	2147483583
	.word	-128
	.word	16
	.word	-16
	.word	3463252
	.word	1858810
	.word	1057904896
	.word	16250896
	.word	525
	.word	7607843
	.word	26719565
	.word	20188
	.word	24588346
	.word	521062570
	.word	85499
	.word	5228
	.word	656501873
	.word	48361601
	.word	36829196
	.word	209306611
	.word	291606072
	.word	199043
	.word	92163379
	.word	206994
	.word	148665597
	.word	396297
	.word	35630
	.word	69440558
	.word	7335150
	.word	41965
	.word	5700
	.word	182759861
	.word	3052
	.word	2051619
	.word	2975
	.word	36652651
	.word	41528560
	.word	10446963
	.word	1656695942
	.word	6910612
	.word	463583
	.word	63106
	.word	37740
	.word	12090
	.word	6022035
	.word	306
	.word	3633
	.word	5515464
	.word	498881304
	.word	76916043
	.word	5136554
	.word	14186
	.type	in1, @object
	.size	in1, 96
in1:
	.word	0
	.word	1
	.word	-1
	.word	2147483647
	.word	-2147483648
	.word	-2147483647
	.word	16777216
	.word	16777217
	.word	16777219
	.word	16777215
	.word	-16777215
	.word	2147483584
	.word	2147483583
	.word	-128
	.word	16
	.word	-16
	.word	3463252
	.word	1858810
	.word	1057904896
	.word	16250896
	.word	525
	.word	7607843
	.word	26719565
	.word	20188
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 3524
ct_out:
	.zero	3524
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
