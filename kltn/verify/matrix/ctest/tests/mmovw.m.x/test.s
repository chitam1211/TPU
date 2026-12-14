# Sinh boi gen_asm.py: riscv64-unknown-elf-gcc -march=rv32if -mabi=ilp32 -O2 -ffreestanding -nostdlib -nostartfiles -fno-builtin -Wall -I runtime -S test.c -o test.s   [riscv64-unknown-elf-gcc (14.2.0+19) 14.2.0]
# FILE SINH TU DONG tu test.c (sua file C roi chay lai gen_asm.py). Build chi assemble + link file nay.
	.file	"test.c"
	.option nopic
	.attribute arch, "rv32i2p1_f2p2_zicsr2p0"
	.attribute unaligned_access, 0
	.attribute stack_align, 16
	.text
 #APP
	.include "matrix_insn.inc"
 #NO_APP
	.section	.text.startup,"ax",@progbits
	.align	2
	.globl	main
	.type	main, @function
main:
	addi	sp,sp,-16
	sw	ra,12(sp)
	sw	s0,8(sp)
 #APP
# 36 "test.c" 1
	# ---- CASE 01 [normal]
# 0 "" 2
 #NO_APP
	lui	s0,%hi(.LANCHOR0)
	addi	a1,s0,%lo(.LANCHOR0)
	li	a0,0
	addi	s0,s0,%lo(.LANCHOR0)
	call	ct_set
	addi	a1,s0,64
	li	a0,1
	call	ct_set
	addi	a1,s0,128
	li	a0,2
	call	ct_set
	addi	a1,s0,192
	li	a0,3
	call	ct_set
	addi	a1,s0,256
	li	a0,4
	call	ct_set
	addi	a1,s0,320
	li	a0,5
	call	ct_set
	addi	a1,s0,384
	li	a0,6
	call	ct_set
	addi	a1,s0,448
	li	a0,7
	call	ct_set
	li	t1,305418240
	addi	t1,t1,1656
	li	t0,0
 #APP
# 46 "test.c" 1
	mmovw.m.x tr0, t1, t0  # mmovw.m.x tr0, t1, t0 - t0 = 0, t1 = 0x12345678
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4)
	addi	a0,a0,%lo(ct_out+4)
	call	ct_dump
	lui	s0,%hi(ct_out)
	addi	s0,s0,%lo(ct_out)
	li	a5,1
	sw	a5,0(s0)
 #APP
# 51 "test.c" 1
	# ---- CASE 02 [normal]
# 0 "" 2
 #NO_APP
	li	t1,-889274368
	addi	t1,t1,-1346
	li	t0,9
 #APP
# 53 "test.c" 1
	mmovw.m.x acc2, t1, t0  # mmovw.m.x acc2, t1, t0 - t0 = 9, t1 = 0xCAFEBABE
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+516)
	addi	a0,a0,%lo(ct_out+516)
	call	ct_dump
	li	a5,2
	sw	a5,0(s0)
 #APP
# 58 "test.c" 1
	# ---- CASE 03 [normal]
# 0 "" 2
 #NO_APP
	li	t0,6
	li	t1,66
 #APP
# 60 "test.c" 1
	mmovw.m.x tr1, t1, t0  # mmovw.m.x tr1, t1, t0 - t0 = 6, t1 = 0x00000042
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1028)
	addi	a0,a0,%lo(ct_out+1028)
	call	ct_dump
	li	a5,3
	sw	a5,0(s0)
 #APP
# 65 "test.c" 1
	# ---- CASE 04 [edge]
# 0 "" 2
 #NO_APP
	li	t0,15
	li	t1,-1
 #APP
# 67 "test.c" 1
	mmovw.m.x acc3, t1, t0  # mmovw.m.x acc3, t1, t0 - t0 = 15, t1 = 0xFFFFFFFF
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1540)
	addi	a0,a0,%lo(ct_out+1540)
	call	ct_dump
	li	a5,4
	sw	a5,0(s0)
 #APP
# 72 "test.c" 1
	# ---- CASE 05 [edge]
# 0 "" 2
 #NO_APP
	li	t0,5
	li	t1,0
 #APP
# 74 "test.c" 1
	mmovw.m.x tr3, t1, t0  # mmovw.m.x tr3, t1, t0 - t0 = 5, t1 = 0x00000000
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	call	ct_dump
	li	a5,5
	sw	a5,0(s0)
 #APP
# 79 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	li	t0,0
	li	t1,0
 #APP
# 81 "test.c" 1
	msettilemi 1
# 0 "" 2
# 83 "test.c" 1
	msettileni 1
# 0 "" 2
# 85 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t0,14
	li	t1,-2147483648
 #APP
# 87 "test.c" 1
	mmovw.m.x acc0, t1, t0  # mmovw.m.x acc0, t1, t0 - t0 = 14, t1 = 0x80000000
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2564)
	addi	a0,a0,%lo(ct_out+2564)
	call	ct_dump
	li	a5,6
	sw	a5,0(s0)
 #APP
# 92 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	li	t1,1515872256
	addi	t1,t1,-1446
	li	t0,18
 #APP
# 94 "test.c" 1
	mmovw.m.x acc1, t1, t0  # mmovw.m.x acc1, t1, t0 - t0 = 18, t1 = 0x5A5A5A5A
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3076)
	addi	a0,a0,%lo(ct_out+3076)
	call	ct_dump
	li	a5,7
	lw	ra,12(sp)
	sw	a5,0(s0)
	lw	s0,8(sp)
	li	a0,0
	addi	sp,sp,16
	jr	ra
	.size	main, .-main
	.globl	ct_out
	.section	.rodata
	.align	4
	.set	.LANCHOR0,. + 0
	.type	d0, @object
	.size	d0, 64
d0:
	.word	1482728953
	.word	1672046374
	.word	-809273409
	.word	-1989931152
	.word	-1681393318
	.word	-4051714
	.word	837674636
	.word	1245269948
	.word	-1076104973
	.word	-798639209
	.word	1223237218
	.word	-429246277
	.word	-1297442007
	.word	-593853824
	.word	-1771212776
	.word	1758768029
	.type	d1, @object
	.size	d1, 64
d1:
	.word	838593460
	.word	-1264623591
	.word	128795783
	.word	-1867074732
	.word	-1775545185
	.word	-405676294
	.word	1146299657
	.word	-1506830743
	.word	-771297353
	.word	244075851
	.word	16097072
	.word	-178935914
	.word	-930587365
	.word	-1360588860
	.word	755068745
	.word	-1819224345
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-1950321725
	.word	227207568
	.word	-1141475801
	.word	1979306505
	.word	2140899905
	.word	469777056
	.word	2031040288
	.word	2079709276
	.word	687011893
	.word	159449307
	.word	654596892
	.word	805466636
	.word	905741264
	.word	1799508059
	.word	-311632872
	.word	1141966432
	.type	d3, @object
	.size	d3, 64
d3:
	.word	858644498
	.word	-514930568
	.word	884956254
	.word	1650574818
	.word	959254852
	.word	1637422051
	.word	1772491539
	.word	67566860
	.word	66726971
	.word	-103954503
	.word	-1361878943
	.word	-351266083
	.word	2082571229
	.word	1012081226
	.word	-794810422
	.word	-1632158420
	.type	d4, @object
	.size	d4, 64
d4:
	.word	-315678226
	.word	444997333
	.word	276710981
	.word	-934681137
	.word	-1478144275
	.word	-226365386
	.word	-984755590
	.word	-1301610688
	.word	1522223192
	.word	-1269803793
	.word	857462217
	.word	-801294498
	.word	436783022
	.word	1417580681
	.word	651771803
	.word	890432369
	.type	d5, @object
	.size	d5, 64
d5:
	.word	-1288185864
	.word	-190886725
	.word	340628961
	.word	1113794618
	.word	-1233066822
	.word	1696087720
	.word	-2100866957
	.word	-505938423
	.word	-1344855873
	.word	1722176281
	.word	346400754
	.word	428483485
	.word	193462212
	.word	1761295912
	.word	660060837
	.word	138044151
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-799603105
	.word	432806021
	.word	139808191
	.word	306750829
	.word	252897873
	.word	-153650157
	.word	-572514984
	.word	-1205037481
	.word	-217248025
	.word	-1496198247
	.word	1094632564
	.word	-1833177258
	.word	1620082509
	.word	-1470727527
	.word	1591592356
	.word	-1523036654
	.type	d7, @object
	.size	d7, 64
d7:
	.word	1238202823
	.word	-278188994
	.word	-41880598
	.word	1820143679
	.word	-1626067812
	.word	-932759335
	.word	244161651
	.word	-383857887
	.word	496374542
	.word	-1976591185
	.word	-297150300
	.word	-1460590911
	.word	-489165326
	.word	-422313041
	.word	1583999131
	.word	-1610707686
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 3588
ct_out:
	.zero	3588
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
