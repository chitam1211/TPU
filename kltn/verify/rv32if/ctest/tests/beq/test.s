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
	beq a1,a0,1f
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
2:	beq a1,a0,1b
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
	beq a2,a1,1f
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
	beq a2,a1,1f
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
	beq a2,a2,1f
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
	.word	-1200055667
	.word	661496507
	.word	-44558075
	.word	-44558075
	.word	102043055
	.word	-1115081981
	.word	-267410882
	.word	-267410882
	.word	1169696481
	.word	-21647712
	.word	-252771276
	.word	-252771276
	.word	801433038
	.word	1844221458
	.word	97066599
	.word	97066599
	.word	256419876
	.word	710646980
	.word	873087519
	.word	873087519
	.word	-207827503
	.word	-1526471586
	.word	398000809
	.word	398000809
	.word	1334012578
	.word	1681029039
	.word	1134511631
	.word	1134511631
	.word	1418219598
	.word	875990570
	.word	-1271060516
	.word	-1271060516
	.word	-1532401341
	.word	298874978
	.word	738585123
	.word	738585123
	.word	97924618
	.word	-1956484061
	.word	1136746223
	.word	1136746223
	.word	-1937540538
	.word	2103312334
	.word	677727029
	.word	677727029
	.word	-888490252
	.word	-955838031
	.word	1736293438
	.word	1736293438
	.word	28533656
	.word	617148970
	.word	-878293883
	.word	-878293883
	.word	-778192158
	.word	-214407509
	.word	-34867611
	.word	-34867611
	.word	-1704564682
	.word	-181235722
	.word	2065483233
	.word	2065483233
	.word	2128898514
	.word	-1838038212
	.word	-902009832
	.word	-902009832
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
