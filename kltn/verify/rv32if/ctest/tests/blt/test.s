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
	lui	a6,%hi(.LANCHOR0)
	lui	a5,%hi(.LANCHOR1)
	addi	a6,a6,%lo(.LANCHOR0)
	lui	a3,%hi(.LANCHOR1+512)
	addi	a7,a5,%lo(.LANCHOR1)
	addi	a4,a6,4
	addi	a5,a5,%lo(.LANCHOR1)
	addi	a3,a3,%lo(.LANCHOR1+512)
.L2:
	lw	a1,0(a5)
	lw	a0,4(a5)
 #APP
# 74 "test.c" 1
	li a2,1
	blt a1,a0,1f
	li a2,0
1:
# 0 "" 2
 #NO_APP
	sw	a2,0(a4)
	addi	a5,a5,8
	addi	a4,a4,4
	bne	a5,a3,.L2
	li	a5,1
	sw	a5,0(a6)
	addi	a4,a6,260
	mv	a5,a7
.L3:
	lw	a1,0(a5)
	lw	a0,4(a5)
 #APP
# 85 "test.c" 1
	li a2,0
	j 2f
1:	li a2,1
	j 3f
2:	blt a1,a0,1b
3:
# 0 "" 2
 #NO_APP
	sw	a2,0(a4)
	addi	a5,a5,8
	addi	a4,a4,4
	bne	a5,a3,.L3
	li	a4,2
	sw	a4,0(a6)
	addi	a0,a7,768
	addi	a4,a6,516
.L4:
	lw	a2,0(a5)
	lw	a1,4(a5)
 #APP
# 96 "test.c" 1
	li a3,1
	blt a2,a1,1f
	li a3,0
1:
# 0 "" 2
 #NO_APP
	sw	a3,0(a4)
	addi	a5,a5,8
	addi	a4,a4,4
	bne	a5,a0,.L4
	li	a4,3
	sw	a4,0(a6)
	addi	a0,a7,832
	addi	a4,a6,644
.L5:
	lw	a2,0(a5)
	lw	a1,4(a5)
 #APP
# 107 "test.c" 1
	li a3,1
	blt a2,a1,1f
	.fill 700,4,0x00000013
	li a3,0
1:
# 0 "" 2
 #NO_APP
	sw	a3,0(a4)
	addi	a5,a5,8
	addi	a4,a4,4
	bne	a5,a0,.L5
	li	a4,4
	sw	a4,0(a6)
	addi	a7,a7,864
	addi	a4,a6,676
.L6:
	lw	a2,0(a5)
 #APP
# 118 "test.c" 1
	li a3,1
	blt a2,a2,1f
	li a3,0
1:
# 0 "" 2
 #NO_APP
	sw	a3,0(a4)
	addi	a5,a5,4
	addi	a4,a4,4
	bne	a5,a7,.L6
	li	a5,5
	sw	a5,0(a6)
	li	a0,0
	ret
	.size	main, .-main
	.globl	ct_out
	.section	.rodata
	.align	2
	.set	.LANCHOR1,. + 0
	.type	in0, @object
	.size	in0, 512
in0:
	.word	0
	.word	0
	.word	0
	.word	1
	.word	0
	.word	-1
	.word	0
	.word	2147483647
	.word	0
	.word	-2147483648
	.word	0
	.word	-2147483647
	.word	0
	.word	305419896
	.word	0
	.word	-2
	.word	1
	.word	0
	.word	1
	.word	1
	.word	1
	.word	-1
	.word	1
	.word	2147483647
	.word	1
	.word	-2147483648
	.word	1
	.word	-2147483647
	.word	1
	.word	305419896
	.word	1
	.word	-2
	.word	-1
	.word	0
	.word	-1
	.word	1
	.word	-1
	.word	-1
	.word	-1
	.word	2147483647
	.word	-1
	.word	-2147483648
	.word	-1
	.word	-2147483647
	.word	-1
	.word	305419896
	.word	-1
	.word	-2
	.word	2147483647
	.word	0
	.word	2147483647
	.word	1
	.word	2147483647
	.word	-1
	.word	2147483647
	.word	2147483647
	.word	2147483647
	.word	-2147483648
	.word	2147483647
	.word	-2147483647
	.word	2147483647
	.word	305419896
	.word	2147483647
	.word	-2
	.word	-2147483648
	.word	0
	.word	-2147483648
	.word	1
	.word	-2147483648
	.word	-1
	.word	-2147483648
	.word	2147483647
	.word	-2147483648
	.word	-2147483648
	.word	-2147483648
	.word	-2147483647
	.word	-2147483648
	.word	305419896
	.word	-2147483648
	.word	-2
	.word	-2147483647
	.word	0
	.word	-2147483647
	.word	1
	.word	-2147483647
	.word	-1
	.word	-2147483647
	.word	2147483647
	.word	-2147483647
	.word	-2147483648
	.word	-2147483647
	.word	-2147483647
	.word	-2147483647
	.word	305419896
	.word	-2147483647
	.word	-2
	.word	305419896
	.word	0
	.word	305419896
	.word	1
	.word	305419896
	.word	-1
	.word	305419896
	.word	2147483647
	.word	305419896
	.word	-2147483648
	.word	305419896
	.word	-2147483647
	.word	305419896
	.word	305419896
	.word	305419896
	.word	-2
	.word	-2
	.word	0
	.word	-2
	.word	1
	.word	-2
	.word	-1
	.word	-2
	.word	2147483647
	.word	-2
	.word	-2147483648
	.word	-2
	.word	-2147483647
	.word	-2
	.word	305419896
	.word	-2
	.word	-2
	.type	in1, @object
	.size	in1, 256
in1:
	.word	-1453573731
	.word	-1265304810
	.word	-1798934371
	.word	-1798934371
	.word	1255389091
	.word	-907110151
	.word	1404339652
	.word	1404339652
	.word	-1524051045
	.word	1288061978
	.word	1042356377
	.word	1042356377
	.word	120005174
	.word	-136972563
	.word	611229277
	.word	611229277
	.word	-2141761985
	.word	351394553
	.word	252253891
	.word	252253891
	.word	1345333688
	.word	1049267901
	.word	-1769209928
	.word	-1769209928
	.word	1068254789
	.word	-932294903
	.word	-193449805
	.word	-193449805
	.word	-1676827655
	.word	1887795963
	.word	206179312
	.word	206179312
	.word	414789705
	.word	1853411131
	.word	2100043001
	.word	2100043001
	.word	855832875
	.word	-1055467545
	.word	1561299969
	.word	1561299969
	.word	84110472
	.word	539553112
	.word	1974487877
	.word	1974487877
	.word	1659034987
	.word	-613889703
	.word	889556876
	.word	889556876
	.word	-1709741644
	.word	-2079906085
	.word	381725912
	.word	381725912
	.word	1274095975
	.word	-808394760
	.word	2059081773
	.word	2059081773
	.word	1539845066
	.word	1994388667
	.word	-334904908
	.word	-334904908
	.word	-900217432
	.word	968032684
	.word	-1831643776
	.word	-1831643776
	.type	in2, @object
	.size	in2, 64
in2:
	.word	0
	.word	0
	.word	1
	.word	1
	.word	-1
	.word	-1
	.word	2147483647
	.word	2147483647
	.word	-2147483648
	.word	-2147483648
	.word	-2147483647
	.word	-2147483647
	.word	305419896
	.word	305419896
	.word	-2
	.word	-2
	.type	in3, @object
	.size	in3, 32
in3:
	.word	0
	.word	1
	.word	-1
	.word	2147483647
	.word	-2147483648
	.word	-2147483647
	.word	305419896
	.word	-2
	.bss
	.align	4
	.set	.LANCHOR0,. + 0
	.type	ct_out, @object
	.size	ct_out, 708
ct_out:
	.zero	708
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
