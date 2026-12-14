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
	bne a1,a0,1f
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
2:	bne a1,a0,1b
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
	bne a2,a1,1f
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
	bne a2,a1,1f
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
	bne a2,a2,1f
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
	.word	1709244309
	.word	-2143774411
	.word	-2124772614
	.word	-2124772614
	.word	-837301524
	.word	1208673057
	.word	-615246801
	.word	-615246801
	.word	-1598145533
	.word	-451859296
	.word	-844761363
	.word	-844761363
	.word	-238261892
	.word	35704592
	.word	1727004279
	.word	1727004279
	.word	488863560
	.word	-252918531
	.word	-1755357134
	.word	-1755357134
	.word	-1808367926
	.word	-1683159632
	.word	-436195498
	.word	-436195498
	.word	1514111295
	.word	1948874092
	.word	-967323997
	.word	-967323997
	.word	622615169
	.word	-1702286043
	.word	1880752598
	.word	1880752598
	.word	-1416563354
	.word	-2129353123
	.word	2145053224
	.word	2145053224
	.word	1262699574
	.word	-918419945
	.word	-921777272
	.word	-921777272
	.word	-371052156
	.word	-609036033
	.word	-1677041328
	.word	-1677041328
	.word	1261679194
	.word	-644825785
	.word	951709181
	.word	951709181
	.word	1207091862
	.word	1385717065
	.word	544327674
	.word	544327674
	.word	979655412
	.word	-259003475
	.word	1137069601
	.word	1137069601
	.word	913526430
	.word	663536577
	.word	388155219
	.word	388155219
	.word	1805147337
	.word	132660573
	.word	-1938412989
	.word	-1938412989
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
