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
	lui	a4,%hi(.LANCHOR1)
	addi	a0,a0,%lo(.LANCHOR0)
	lui	a5,%hi(.LANCHOR1+128)
	addi	a6,a4,%lo(.LANCHOR1)
	addi	a3,a0,4
	addi	a4,a4,%lo(.LANCHOR1)
	addi	a5,a5,%lo(.LANCHOR1+128)
.L2:
	lw	a1,0(a4)
 #APP
# 50 "test.c" 1
	sltiu a2,a1,0
# 0 "" 2
 #NO_APP
	sw	a2,0(a3)
	addi	a4,a4,4
	addi	a3,a3,4
	bne	a4,a5,.L2
	li	a4,1
	sw	a4,0(a0)
	addi	a3,a0,132
	mv	a4,a6
.L3:
	lw	a1,0(a4)
 #APP
# 61 "test.c" 1
	sltiu a2,a1,1
# 0 "" 2
 #NO_APP
	sw	a2,0(a3)
	addi	a4,a4,4
	addi	a3,a3,4
	bne	a4,a5,.L3
	li	a4,2
	sw	a4,0(a0)
	addi	a3,a0,260
	mv	a4,a6
.L4:
	lw	a1,0(a4)
 #APP
# 72 "test.c" 1
	sltiu a2,a1,-1
# 0 "" 2
 #NO_APP
	sw	a2,0(a3)
	addi	a4,a4,4
	addi	a3,a3,4
	bne	a4,a5,.L4
	li	a4,3
	sw	a4,0(a0)
	addi	a3,a0,388
	mv	a4,a6
.L5:
	lw	a1,0(a4)
 #APP
# 83 "test.c" 1
	sltiu a2,a1,2047
# 0 "" 2
 #NO_APP
	sw	a2,0(a3)
	addi	a4,a4,4
	addi	a3,a3,4
	bne	a4,a5,.L5
	li	a4,4
	sw	a4,0(a0)
	addi	a3,a0,516
	mv	a4,a6
.L6:
	lw	a1,0(a4)
 #APP
# 94 "test.c" 1
	sltiu a2,a1,-2048
# 0 "" 2
 #NO_APP
	sw	a2,0(a3)
	addi	a4,a4,4
	addi	a3,a3,4
	bne	a4,a5,.L6
	li	a4,5
	sw	a4,0(a0)
	addi	a3,a0,644
	mv	a4,a6
.L7:
	lw	a1,0(a4)
 #APP
# 105 "test.c" 1
	sltiu a2,a1,1365
# 0 "" 2
 #NO_APP
	sw	a2,0(a3)
	addi	a4,a4,4
	addi	a3,a3,4
	bne	a4,a5,.L7
	li	a4,6
	sw	a4,0(a0)
	addi	a3,a0,772
	mv	a4,a6
.L8:
	lw	a1,0(a4)
 #APP
# 116 "test.c" 1
	sltiu a2,a1,-1366
# 0 "" 2
 #NO_APP
	sw	a2,0(a3)
	addi	a4,a4,4
	addi	a3,a3,4
	bne	a4,a5,.L8
	li	a4,7
	sw	a4,0(a0)
	addi	a3,a0,900
	mv	a4,a6
.L9:
	lw	a1,0(a4)
 #APP
# 127 "test.c" 1
	sltiu a2,a1,127
# 0 "" 2
 #NO_APP
	sw	a2,0(a3)
	addi	a4,a4,4
	addi	a3,a3,4
	bne	a4,a5,.L9
	li	a5,8
	sw	a5,0(a0)
	addi	a1,a6,192
	addi	a5,a0,1028
.L10:
	lw	a2,0(a4)
 #APP
# 138 "test.c" 1
	mv t0,a2
	sltiu t0,t0,-7
	mv a3,t0
# 0 "" 2
 #NO_APP
	sw	a3,0(a5)
	addi	a4,a4,4
	addi	a5,a5,4
	bne	a4,a1,.L10
	li	a5,9
	sw	a5,0(a0)
	addi	a6,a6,224
	addi	a5,a0,1092
.L11:
	lw	a2,0(a4)
 #APP
# 149 "test.c" 1
	sltiu zero,a2,3
	mv a3,zero
# 0 "" 2
 #NO_APP
	sw	a3,0(a5)
	addi	a4,a4,4
	addi	a5,a5,4
	bne	a4,a6,.L11
	li	a5,10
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
	.word	36338281
	.word	-1580310587
	.word	610070788
	.word	1175418621
	.word	-1859549521
	.word	1473601153
	.word	-1817507543
	.word	412329573
	.word	-1582672991
	.word	2041322135
	.word	1676982511
	.word	-1867245944
	.word	2077113676
	.word	2062229213
	.word	-1329592038
	.word	734449737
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
	.size	ct_out, 1124
ct_out:
	.zero	1124
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
