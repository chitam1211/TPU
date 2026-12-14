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
	lui	a0,%hi(.LANCHOR0)
	lui	a5,%hi(.LANCHOR1)
	addi	a0,a0,%lo(.LANCHOR0)
	lui	a4,%hi(.LANCHOR1+128)
	addi	a6,a5,%lo(.LANCHOR1)
	addi	a3,a0,4
	addi	a5,a5,%lo(.LANCHOR1)
	addi	a4,a4,%lo(.LANCHOR1+128)
.L2:
	lw	a1,0(a5)
 #APP
# 49 "test.c" 1
	slli a2,a1,0
# 0 "" 2
 #NO_APP
	sw	a2,0(a3)
	addi	a5,a5,4
	addi	a3,a3,4
	bne	a5,a4,.L2
	li	a5,1
	sw	a5,0(a0)
	addi	a3,a0,132
	mv	a5,a6
.L3:
	lw	a1,0(a5)
 #APP
# 60 "test.c" 1
	slli a2,a1,1
# 0 "" 2
 #NO_APP
	sw	a2,0(a3)
	addi	a5,a5,4
	addi	a3,a3,4
	bne	a5,a4,.L3
	li	a5,2
	sw	a5,0(a0)
	addi	a3,a0,260
	mv	a5,a6
.L4:
	lw	a1,0(a5)
 #APP
# 71 "test.c" 1
	slli a2,a1,2
# 0 "" 2
 #NO_APP
	sw	a2,0(a3)
	addi	a5,a5,4
	addi	a3,a3,4
	bne	a5,a4,.L4
	li	a5,3
	sw	a5,0(a0)
	addi	a3,a0,388
	mv	a5,a6
.L5:
	lw	a1,0(a5)
 #APP
# 82 "test.c" 1
	slli a2,a1,15
# 0 "" 2
 #NO_APP
	sw	a2,0(a3)
	addi	a5,a5,4
	addi	a3,a3,4
	bne	a5,a4,.L5
	li	a5,4
	sw	a5,0(a0)
	addi	a3,a0,516
	mv	a5,a6
.L6:
	lw	a1,0(a5)
 #APP
# 93 "test.c" 1
	slli a2,a1,16
# 0 "" 2
 #NO_APP
	sw	a2,0(a3)
	addi	a5,a5,4
	addi	a3,a3,4
	bne	a5,a4,.L6
	li	a5,5
	sw	a5,0(a0)
	addi	a3,a0,644
	mv	a5,a6
.L7:
	lw	a1,0(a5)
 #APP
# 104 "test.c" 1
	slli a2,a1,30
# 0 "" 2
 #NO_APP
	sw	a2,0(a3)
	addi	a5,a5,4
	addi	a3,a3,4
	bne	a5,a4,.L7
	li	a5,6
	sw	a5,0(a0)
	addi	a3,a0,772
	mv	a5,a6
.L8:
	lw	a1,0(a5)
 #APP
# 115 "test.c" 1
	slli a2,a1,31
# 0 "" 2
 #NO_APP
	sw	a2,0(a3)
	addi	a5,a5,4
	addi	a3,a3,4
	bne	a5,a4,.L8
	li	a4,7
	sw	a4,0(a0)
	addi	a1,a6,192
	addi	a4,a0,900
.L9:
	lw	a2,0(a5)
 #APP
# 126 "test.c" 1
	mv t0,a2
	slli t0,t0,5
	mv a3,t0
# 0 "" 2
 #NO_APP
	sw	a3,0(a4)
	addi	a5,a5,4
	addi	a4,a4,4
	bne	a5,a1,.L9
	li	a4,8
	sw	a4,0(a0)
	addi	a6,a6,224
	addi	a4,a0,964
.L10:
	lw	a2,0(a5)
 #APP
# 137 "test.c" 1
	slli zero,a2,3
	mv a3,zero
# 0 "" 2
 #NO_APP
	sw	a3,0(a4)
	addi	a5,a5,4
	addi	a4,a4,4
	bne	a5,a6,.L10
	li	a5,9
	sw	a5,0(a0)
	li	a0,0
	ret
	.size	main, .-main
	.globl	ct_out
	.section	.rodata
	.align	2
	.set	.LANCHOR1,. + 0
	.type	in0, @object
	.size	in0, 128
in0:
	.word	0
	.word	1
	.word	2
	.word	2147483647
	.word	-2147483648
	.word	-2147483647
	.word	-1
	.word	-2
	.word	1431655765
	.word	-1431655766
	.word	65535
	.word	-65536
	.word	305419896
	.word	31
	.word	32
	.word	2147483646
	.word	-1764921949
	.word	1129487921
	.word	200259344
	.word	-759690105
	.word	1538631826
	.word	-594010497
	.word	242582133
	.word	-516966455
	.word	-1345210750
	.word	-1863357051
	.word	-2014625120
	.word	905534912
	.word	-1454986863
	.word	-1494886425
	.word	2140247290
	.word	-1670963474
	.type	in1, @object
	.size	in1, 64
in1:
	.word	0
	.word	1
	.word	2
	.word	2147483647
	.word	-2147483648
	.word	-2147483647
	.word	-1
	.word	-2
	.word	1431655765
	.word	-1431655766
	.word	65535
	.word	-65536
	.word	305419896
	.word	31
	.word	32
	.word	2147483646
	.type	in2, @object
	.size	in2, 32
in2:
	.word	0
	.word	1
	.word	2
	.word	2147483647
	.word	-2147483648
	.word	-2147483647
	.word	-1
	.word	-2
	.bss
	.align	4
	.set	.LANCHOR0,. + 0
	.type	ct_out, @object
	.size	ct_out, 996
ct_out:
	.zero	996
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
