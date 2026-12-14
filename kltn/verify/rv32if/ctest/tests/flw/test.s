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
	addi	a4,a4,%lo(.LANCHOR0)
 #APP
# 22 "test.c" 1
	flw ft0,0(a4)
	fmv.x.w a3,ft0
# 0 "" 2
 #NO_APP
	lui	a5,%hi(.LANCHOR1)
	addi	a5,a5,%lo(.LANCHOR1)
	sw	a3,4(a5)
 #APP
# 23 "test.c" 1
	flw ft0,4(a4)
	fmv.x.w a3,ft0
# 0 "" 2
 #NO_APP
	sw	a3,8(a5)
	addi	a2,a4,12
 #APP
# 24 "test.c" 1
	flw ft0,-4(a2)
	fmv.x.w a3,ft0
# 0 "" 2
 #NO_APP
	sw	a3,12(a5)
	addi	a3,a4,-2032
 #APP
# 25 "test.c" 1
	flw ft0,2044(a3)
	fmv.x.w a1,ft0
# 0 "" 2
 #NO_APP
	li	a3,4096
	addi	a3,a3,-2032
	sw	a1,16(a5)
	add	a3,a4,a3
 #APP
# 26 "test.c" 1
	flw ft0,-2048(a3)
	fmv.x.w a1,ft0
# 0 "" 2
 #NO_APP
	sw	a1,20(a5)
 #APP
# 27 "test.c" 1
	flw ft0,8(a2)
	fmv.x.w a3,ft0
# 0 "" 2
 #NO_APP
	sw	a3,24(a5)
	addi	a2,a4,32
 #APP
# 28 "test.c" 1
	flw ft0,-8(a2)
	fmv.x.w a3,ft0
# 0 "" 2
 #NO_APP
	sw	a3,28(a5)
	addi	a3,a4,-72
 #APP
# 29 "test.c" 1
	flw ft0,100(a3)
	fmv.x.w a2,ft0
# 0 "" 2
 #NO_APP
	li	a3,1
	sw	a2,32(a5)
	sw	a3,0(a5)
 #APP
# 33 "test.c" 1
	flw ft0,20(a4)
	fadd.s ft1,ft0,ft0
	fmv.x.w a3,ft1
# 0 "" 2
 #NO_APP
	li	a4,2
	sw	a3,36(a5)
	sw	a4,0(a5)
	li	a0,0
	ret
	.size	main, .-main
	.globl	ct_out
	.section	.rodata
	.align	4
	.set	.LANCHOR0,. + 0
	.type	fl_buf, @object
	.size	fl_buf, 32
fl_buf:
	.word	2143289344
	.word	2139095041
	.word	-4119739
	.word	-2147483648
	.word	1
	.word	1065353216
	.word	-8388609
	.word	305419896
	.bss
	.align	4
	.set	.LANCHOR1,. + 0
	.type	ct_out, @object
	.size	ct_out, 40
ct_out:
	.zero	40
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
