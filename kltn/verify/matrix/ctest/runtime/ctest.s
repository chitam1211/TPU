# Sinh boi gen_asm.py: riscv64-unknown-elf-gcc -march=rv32if -mabi=ilp32 -O2 -ffreestanding -nostdlib -nostartfiles -fno-builtin -Wall -I runtime -S ctest.c -o ctest.s   [riscv64-unknown-elf-gcc (14.2.0+19) 14.2.0]
# FILE SINH TU DONG tu ctest.c (sua file C roi chay lai gen_asm.py). Build chi assemble + link file nay.
	.file	"ctest.c"
	.option nopic
	.attribute arch, "rv32i2p1_f2p2_zicsr2p0"
	.attribute unaligned_access, 0
	.attribute stack_align, 16
	.text
 #APP
	.include "matrix_insn.inc"
 #NO_APP
	.align	2
	.globl	ct_tile444
	.type	ct_tile444, @function
ct_tile444:
 #APP
# 8 "ctest.c" 1
	msettilemi 4
	msettileni 4
	msettileki 4
# 0 "" 2
 #NO_APP
	ret
	.size	ct_tile444, .-ct_tile444
	.align	2
	.globl	ct_set
	.type	ct_set, @function
ct_set:
	mv	t0,a1
 #APP
# 8 "ctest.c" 1
	msettilemi 4
	msettileni 4
	msettileki 4
# 0 "" 2
 #NO_APP
	li	a5,7
	li	t1,16
	bgtu	a0,a5,.L3
	lui	a5,%hi(.L6)
	addi	a5,a5,%lo(.L6)
	slli	a0,a0,2
	add	a0,a0,a5
	lw	a5,0(a0)
	jr	a5
	.section	.rodata
	.align	2
	.align	2
.L6:
	.word	.L13
	.word	.L12
	.word	.L11
	.word	.L10
	.word	.L9
	.word	.L8
	.word	.L7
	.word	.L5
	.text
.L5:
 #APP
# 24 "ctest.c" 1
	mlce32 acc3, (t0), t1
# 0 "" 2
 #NO_APP
.L3:
	ret
.L7:
 #APP
# 23 "ctest.c" 1
	mlce32 acc2, (t0), t1
# 0 "" 2
 #NO_APP
	ret
.L13:
 #APP
# 17 "ctest.c" 1
	mlae32 tr0, (t0), t1
# 0 "" 2
 #NO_APP
	ret
.L12:
 #APP
# 18 "ctest.c" 1
	mlae32 tr1, (t0), t1
# 0 "" 2
 #NO_APP
	ret
.L11:
 #APP
# 19 "ctest.c" 1
	mlae32 tr2, (t0), t1
# 0 "" 2
 #NO_APP
	ret
.L10:
 #APP
# 20 "ctest.c" 1
	mlae32 tr3, (t0), t1
# 0 "" 2
 #NO_APP
	ret
.L9:
 #APP
# 21 "ctest.c" 1
	mlce32 acc0, (t0), t1
# 0 "" 2
 #NO_APP
	ret
.L8:
 #APP
# 22 "ctest.c" 1
	mlce32 acc1, (t0), t1
# 0 "" 2
 #NO_APP
	ret
	.size	ct_set, .-ct_set
	.align	2
	.globl	ct_dump
	.type	ct_dump, @function
ct_dump:
 #APP
# 8 "ctest.c" 1
	msettilemi 4
	msettileni 4
	msettileki 4
# 0 "" 2
 #NO_APP
	li	t1,16
	mv	t0,a0
 #APP
# 34 "ctest.c" 1
	msae32 tr0, (t0), t1
# 0 "" 2
 #NO_APP
	addi	t0,a0,64
 #APP
# 36 "ctest.c" 1
	msae32 tr1, (t0), t1
# 0 "" 2
 #NO_APP
	addi	t0,a0,128
 #APP
# 38 "ctest.c" 1
	msae32 tr2, (t0), t1
# 0 "" 2
 #NO_APP
	addi	t0,a0,192
 #APP
# 40 "ctest.c" 1
	msae32 tr3, (t0), t1
# 0 "" 2
 #NO_APP
	addi	t0,a0,256
 #APP
# 42 "ctest.c" 1
	msce32 acc0, (t0), t1
# 0 "" 2
 #NO_APP
	addi	t0,a0,320
 #APP
# 44 "ctest.c" 1
	msce32 acc1, (t0), t1
# 0 "" 2
 #NO_APP
	addi	t0,a0,384
 #APP
# 46 "ctest.c" 1
	msce32 acc2, (t0), t1
# 0 "" 2
 #NO_APP
	addi	t0,a0,448
 #APP
# 48 "ctest.c" 1
	msce32 acc3, (t0), t1
# 0 "" 2
 #NO_APP
	ret
	.size	ct_dump, .-ct_dump
	.align	2
	.globl	ct_fill
	.type	ct_fill, @function
ct_fill:
	ble	a2,zero,.L15
	slli	a2,a2,2
	add	a5,a0,a2
.L17:
	sw	a1,0(a0)
	addi	a0,a0,4
	bne	a0,a5,.L17
.L15:
	ret
	.size	ct_fill, .-ct_fill
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
