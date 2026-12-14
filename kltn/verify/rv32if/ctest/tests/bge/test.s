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
	bge a1,a0,1f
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
2:	bge a1,a0,1b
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
	bge a2,a1,1f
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
	bge a2,a1,1f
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
	bge a2,a2,1f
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
	.word	1606547588
	.word	1933374909
	.word	-1136988494
	.word	-1136988494
	.word	-733398848
	.word	-615116334
	.word	165593292
	.word	165593292
	.word	-1407236266
	.word	-1460829763
	.word	954699290
	.word	954699290
	.word	-1008008831
	.word	-744257194
	.word	-1424416490
	.word	-1424416490
	.word	-995687368
	.word	1827581884
	.word	-176491427
	.word	-176491427
	.word	-1194241706
	.word	1135181226
	.word	-2054507553
	.word	-2054507553
	.word	-1312795606
	.word	1175996826
	.word	933605716
	.word	933605716
	.word	2087597858
	.word	899690259
	.word	1735665914
	.word	1735665914
	.word	1810955351
	.word	-716033020
	.word	-2060396855
	.word	-2060396855
	.word	1630582123
	.word	1481963681
	.word	332351669
	.word	332351669
	.word	-364427426
	.word	-261571290
	.word	-546529498
	.word	-546529498
	.word	-274938005
	.word	732678444
	.word	-685215999
	.word	-685215999
	.word	-155603689
	.word	-636713733
	.word	-1610742732
	.word	-1610742732
	.word	-1685230694
	.word	-2063082460
	.word	-752853088
	.word	-752853088
	.word	-249699859
	.word	265341002
	.word	-1765745470
	.word	-1765745470
	.word	-2069536283
	.word	500747230
	.word	1086985687
	.word	1086985687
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
