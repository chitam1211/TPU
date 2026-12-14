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
	fcvt.s.wu ft3,a2,rne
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
	fcvt.s.wu ft3,a2,rtz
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
	fcvt.s.wu ft3,a2,rdn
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
	fcvt.s.wu ft3,a2,rup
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
	fcvt.s.wu ft3,a2,rmm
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
	fcvt.s.wu ft3,a2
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
	fcvt.s.wu ft3,a2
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
	fcvt.s.wu ft3,a2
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
	fcvt.s.wu ft3,a2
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
	fcvt.s.wu ft3,a3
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
	.word	677599
	.word	4975
	.word	3708394
	.word	108549636
	.word	48172291
	.word	71847
	.word	1477920
	.word	67298
	.word	15127511
	.word	1045
	.word	-1397278245
	.word	3660
	.word	238681
	.word	151323
	.word	46661
	.word	1702646
	.word	165878
	.word	127435
	.word	186333980
	.word	30580
	.word	5086
	.word	10798174
	.word	6492853
	.word	5720319
	.word	6668684
	.word	16182315
	.word	119703
	.word	1044469965
	.word	1689947
	.word	330855789
	.word	254357
	.word	53010468
	.word	1775
	.word	746216
	.word	35113045
	.word	6867871
	.word	155
	.word	33854
	.word	7256
	.word	3615304
	.word	2228
	.word	34077545
	.word	12222971
	.word	53831725
	.word	2477486
	.word	891867596
	.word	833
	.word	11035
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
	.word	677599
	.word	4975
	.word	3708394
	.word	108549636
	.word	48172291
	.word	71847
	.word	1477920
	.word	67298
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 3524
ct_out:
	.zero	3524
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
