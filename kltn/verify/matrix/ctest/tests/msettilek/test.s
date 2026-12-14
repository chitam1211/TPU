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
	addi	sp,sp,-32
	sw	ra,28(sp)
	sw	s0,24(sp)
	sw	s1,20(sp)
	sw	s2,16(sp)
	sw	s3,12(sp)
	sw	s4,8(sp)
 #APP
# 47 "test.c" 1
	# ---- CASE 01 [normal]
# 0 "" 2
 #NO_APP
	lui	s0,%hi(.LANCHOR0)
	addi	a1,s0,%lo(.LANCHOR0)
	li	a0,4
	call	ct_set
	addi	s0,s0,%lo(.LANCHOR0)
	addi	a1,s0,64
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 51 "test.c" 1
	msettilemi 2
# 0 "" 2
# 53 "test.c" 1
	msettileni 3
# 0 "" 2
# 55 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	li	t0,3
 #APP
# 57 "test.c" 1
	msettilek t0  # msettilek t0 - t0 = 0x00000003
# 0 "" 2
 #NO_APP
	lui	s3,%hi(ct_out+4)
	li	a1,-1515872256
	addi	a0,s3,%lo(ct_out+4)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s2,%hi(ct_out+68)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s2,%lo(ct_out+68)
	li	a2,16
	call	ct_fill
	lui	s1,%hi(ct_out)
	addi	t0,s3,%lo(ct_out+4)
	addi	s1,s1,%lo(ct_out)
	li	t1,16
 #APP
# 61 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s2,%lo(ct_out+68)
 #APP
# 63 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+132)
	addi	a0,a0,%lo(ct_out+132)
	li	s2,1
	call	ct_dump
	sw	s2,0(s1)
 #APP
# 68 "test.c" 1
	# ---- CASE 02 [normal]
# 0 "" 2
 #NO_APP
	li	a0,4
	addi	a1,s0,128
	call	ct_set
	addi	a1,s0,192
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 72 "test.c" 1
	msettilemi 2
# 0 "" 2
# 74 "test.c" 1
	msettileni 3
# 0 "" 2
# 76 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	li	t0,16
 #APP
# 78 "test.c" 1
	msettilek t0  # msettilek t0 - t0 = 0x00000010
# 0 "" 2
 #NO_APP
	lui	s4,%hi(ct_out+644)
	li	a1,-1515872256
	mv	a2,t0
	addi	a0,s4,%lo(ct_out+644)
	addi	a1,a1,1445
	call	ct_fill
	lui	s3,%hi(ct_out+708)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s3,%lo(ct_out+708)
	li	a2,16
	call	ct_fill
	addi	t0,s4,%lo(ct_out+644)
	li	t1,16
 #APP
# 82 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s3,%lo(ct_out+708)
 #APP
# 84 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+772)
	addi	a0,a0,%lo(ct_out+772)
	call	ct_dump
	li	a5,2
	sw	a5,0(s1)
 #APP
# 89 "test.c" 1
	# ---- CASE 03 [normal]
# 0 "" 2
 #NO_APP
	li	a0,4
	addi	a1,s0,256
	call	ct_set
	addi	a1,s0,320
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 93 "test.c" 1
	msettilemi 2
# 0 "" 2
# 95 "test.c" 1
	msettileni 3
# 0 "" 2
# 97 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	mv	t0,s2
 #APP
# 99 "test.c" 1
	msettilek t0  # msettilek t0 - t0 = 0x00000001
# 0 "" 2
 #NO_APP
	lui	s3,%hi(ct_out+1284)
	li	a1,-1515872256
	addi	a0,s3,%lo(ct_out+1284)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s2,%hi(ct_out+1348)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s2,%lo(ct_out+1348)
	li	a2,16
	call	ct_fill
	addi	t0,s3,%lo(ct_out+1284)
	li	t1,16
 #APP
# 103 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s2,%lo(ct_out+1348)
 #APP
# 105 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1412)
	addi	a0,a0,%lo(ct_out+1412)
	call	ct_dump
	li	a5,3
	sw	a5,0(s1)
 #APP
# 110 "test.c" 1
	# ---- CASE 04 [edge]
# 0 "" 2
 #NO_APP
	li	a0,4
	addi	a1,s0,384
	call	ct_set
	addi	a1,s0,448
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 114 "test.c" 1
	msettilemi 2
# 0 "" 2
# 116 "test.c" 1
	msettileni 3
# 0 "" 2
# 118 "test.c" 1
	msettileki 5
# 0 "" 2
# 120 "test.c" 1
	msettilek t0  # msettilek t0 - t0 = 0x00000000
# 0 "" 2
 #NO_APP
	lui	s3,%hi(ct_out+1924)
	li	a1,-1515872256
	addi	a0,s3,%lo(ct_out+1924)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s2,%hi(ct_out+1988)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s2,%lo(ct_out+1988)
	li	a2,16
	call	ct_fill
	addi	t0,s3,%lo(ct_out+1924)
	li	t1,16
 #APP
# 124 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s2,%lo(ct_out+1988)
 #APP
# 126 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	li	s2,4
	call	ct_dump
	sw	s2,0(s1)
 #APP
# 131 "test.c" 1
	# ---- CASE 05 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,512
	mv	a0,s2
	call	ct_set
	addi	a1,s0,576
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 135 "test.c" 1
	msettilemi 2
# 0 "" 2
# 137 "test.c" 1
	msettileni 3
# 0 "" 2
# 139 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	li	t0,17
 #APP
# 141 "test.c" 1
	msettilek t0  # msettilek t0 - t0 = 0x00000011
# 0 "" 2
 #NO_APP
	lui	s4,%hi(ct_out+2564)
	li	a1,-1515872256
	addi	a0,s4,%lo(ct_out+2564)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s3,%hi(ct_out+2628)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s3,%lo(ct_out+2628)
	li	a2,16
	call	ct_fill
	addi	t0,s4,%lo(ct_out+2564)
	li	t1,16
 #APP
# 145 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s3,%lo(ct_out+2628)
 #APP
# 147 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2692)
	addi	a0,a0,%lo(ct_out+2692)
	call	ct_dump
	li	a5,5
	sw	a5,0(s1)
 #APP
# 152 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,640
	mv	a0,s2
	call	ct_set
	addi	a1,s0,704
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 156 "test.c" 1
	msettilemi 2
# 0 "" 2
# 158 "test.c" 1
	msettileni 3
# 0 "" 2
# 160 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	li	t0,-1
 #APP
# 162 "test.c" 1
	msettilek t0  # msettilek t0 - t0 = 0xFFFFFFFF
# 0 "" 2
 #NO_APP
	lui	s4,%hi(ct_out+3204)
	li	a1,-1515872256
	addi	a0,s4,%lo(ct_out+3204)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s3,%hi(ct_out+3268)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s3,%lo(ct_out+3268)
	li	a2,16
	call	ct_fill
	addi	t0,s4,%lo(ct_out+3204)
	li	t1,16
 #APP
# 166 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s3,%lo(ct_out+3268)
 #APP
# 168 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3332)
	addi	a0,a0,%lo(ct_out+3332)
	call	ct_dump
	li	a5,6
	sw	a5,0(s1)
 #APP
# 173 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,768
	mv	a0,s2
	call	ct_set
	addi	a1,s0,832
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 177 "test.c" 1
	msettilemi 2
# 0 "" 2
# 179 "test.c" 1
	msettileni 3
# 0 "" 2
# 181 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	li	t0,-2147483648
 #APP
# 183 "test.c" 1
	msettilek t0  # msettilek t0 - t0 = 0x80000000
# 0 "" 2
 #NO_APP
	lui	s4,%hi(ct_out+3844)
	li	a1,-1515872256
	addi	a0,s4,%lo(ct_out+3844)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s3,%hi(ct_out+3908)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s3,%lo(ct_out+3908)
	li	a2,16
	call	ct_fill
	addi	t0,s4,%lo(ct_out+3844)
	li	t1,16
 #APP
# 187 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s3,%lo(ct_out+3908)
 #APP
# 189 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3972)
	addi	a0,a0,%lo(ct_out+3972)
	call	ct_dump
	li	a5,7
	sw	a5,0(s1)
 #APP
# 194 "test.c" 1
	# ---- CASE 08 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s2
	addi	a1,s0,896
	call	ct_set
	addi	a1,s0,960
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 198 "test.c" 1
	msettilemi 2
# 0 "" 2
# 200 "test.c" 1
	msettileni 3
# 0 "" 2
# 202 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	li	t0,65536
	addi	t0,t0,2
 #APP
# 204 "test.c" 1
	msettilek t0  # msettilek t0 - t0 = 0x00010002
# 0 "" 2
 #NO_APP
	lui	s2,%hi(ct_out+4484)
	li	a1,-1515872256
	addi	a0,s2,%lo(ct_out+4484)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s0,%hi(ct_out+4548)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s0,%lo(ct_out+4548)
	li	a2,16
	call	ct_fill
	addi	t0,s2,%lo(ct_out+4484)
	li	t1,16
 #APP
# 208 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s0,%lo(ct_out+4548)
 #APP
# 210 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4612)
	addi	a0,a0,%lo(ct_out+4612)
	call	ct_dump
	lw	ra,28(sp)
	lw	s0,24(sp)
	li	a5,8
	sw	a5,0(s1)
	lw	s2,16(sp)
	lw	s1,20(sp)
	lw	s3,12(sp)
	lw	s4,8(sp)
	li	a0,0
	addi	sp,sp,32
	jr	ra
	.size	main, .-main
	.globl	ct_out
	.section	.rodata
	.align	4
	.set	.LANCHOR0,. + 0
	.type	d0, @object
	.size	d0, 64
d0:
	.word	-1231442964
	.word	-242434812
	.word	-446412345
	.word	1214869423
	.word	537009399
	.word	-1739699227
	.word	-37875850
	.word	453924817
	.word	409735243
	.word	1209469490
	.word	-1112905082
	.word	-69773104
	.word	192902914
	.word	-1099834040
	.word	1226015851
	.word	974061955
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-14371311
	.word	443438935
	.word	-1945088889
	.word	1022959403
	.word	1561048660
	.word	1701917774
	.word	2050550658
	.word	-812661503
	.word	1825763696
	.word	1545643934
	.word	-269888143
	.word	-378455150
	.word	1201481521
	.word	252867523
	.word	1105197164
	.word	-499704885
	.type	d2, @object
	.size	d2, 64
d2:
	.word	1536387605
	.word	-1177613292
	.word	-1514198568
	.word	1307187210
	.word	-91631955
	.word	-631153125
	.word	-1604524830
	.word	-1674427315
	.word	539207151
	.word	-93508420
	.word	-1344612228
	.word	-572558000
	.word	585451765
	.word	471071062
	.word	1201641136
	.word	1730890160
	.type	d3, @object
	.size	d3, 64
d3:
	.word	-1836681117
	.word	-1505509944
	.word	708351334
	.word	-1172460181
	.word	129831505
	.word	-1145491423
	.word	1919871772
	.word	-530750303
	.word	-2005532031
	.word	771209226
	.word	1183133869
	.word	1600476169
	.word	1168000792
	.word	1818232986
	.word	-1773498582
	.word	1447634122
	.type	d4, @object
	.size	d4, 64
d4:
	.word	-381511495
	.word	-1242465558
	.word	-1492268664
	.word	-1347104241
	.word	-1816790572
	.word	-605921987
	.word	1132414559
	.word	-798228591
	.word	-1069315724
	.word	722513529
	.word	-1472738663
	.word	-470825345
	.word	-850583780
	.word	1596541972
	.word	1382318774
	.word	423052833
	.type	d5, @object
	.size	d5, 64
d5:
	.word	-1366745873
	.word	485039480
	.word	-792389152
	.word	-2091835441
	.word	1750181237
	.word	2004191240
	.word	-1343760592
	.word	974726826
	.word	-1860644856
	.word	-421096660
	.word	1251305608
	.word	-685659350
	.word	1509371957
	.word	-76183323
	.word	-2092760730
	.word	-1120163741
	.type	d6, @object
	.size	d6, 64
d6:
	.word	78196641
	.word	-658043318
	.word	-1826242237
	.word	1938506680
	.word	1569042075
	.word	-1543668296
	.word	1707186446
	.word	-76134656
	.word	-459463629
	.word	881360531
	.word	1739878207
	.word	-1084511957
	.word	1269879399
	.word	-1386202461
	.word	-1972477966
	.word	-1811185582
	.type	d7, @object
	.size	d7, 64
d7:
	.word	1243072127
	.word	-1529353978
	.word	-1585215070
	.word	191876474
	.word	1177255742
	.word	1316569
	.word	4727747
	.word	383923830
	.word	-1890295312
	.word	-1416676857
	.word	-644576826
	.word	-565757708
	.word	1769030702
	.word	-1163875357
	.word	-917089386
	.word	985393578
	.type	d8, @object
	.size	d8, 64
d8:
	.word	-1931060004
	.word	-1909300133
	.word	1241268806
	.word	1450997541
	.word	-587127461
	.word	-2145499106
	.word	-1497408052
	.word	-1565436537
	.word	470525203
	.word	-1325468391
	.word	-612931200
	.word	617262647
	.word	-642910303
	.word	-1754676157
	.word	160404650
	.word	-1748617077
	.type	d9, @object
	.size	d9, 64
d9:
	.word	188533377
	.word	-1975519848
	.word	-978456073
	.word	1774356941
	.word	-1951746440
	.word	-167591623
	.word	-1280121733
	.word	1918686076
	.word	1216426492
	.word	2085423423
	.word	1993570770
	.word	-1888918138
	.word	1504713230
	.word	-1195458163
	.word	-1375072422
	.word	-814173366
	.type	d10, @object
	.size	d10, 64
d10:
	.word	415390709
	.word	1116711284
	.word	-1459674883
	.word	963202474
	.word	-1978662579
	.word	-234314696
	.word	829782471
	.word	431748758
	.word	-2145379529
	.word	-1583682677
	.word	1274263560
	.word	278643751
	.word	3986606
	.word	1622051699
	.word	-1628362677
	.word	-1473586400
	.type	d11, @object
	.size	d11, 64
d11:
	.word	1593026715
	.word	-1748809720
	.word	1853178991
	.word	-1570067204
	.word	976653621
	.word	-598299059
	.word	2002190927
	.word	-118588475
	.word	697956664
	.word	227269315
	.word	-273886608
	.word	1036644626
	.word	2086752831
	.word	-14153247
	.word	-1123039624
	.word	1002510136
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-1547481380
	.word	-1705341021
	.word	1662147468
	.word	1099872013
	.word	1297165103
	.word	-849643607
	.word	913866563
	.word	770053131
	.word	-1204153340
	.word	-1248238870
	.word	-2134070038
	.word	-2045954929
	.word	-2001280405
	.word	-1833893776
	.word	144715741
	.word	-2103902064
	.type	d13, @object
	.size	d13, 64
d13:
	.word	996031449
	.word	1666107540
	.word	-1755091371
	.word	2097198740
	.word	-1390671809
	.word	1956884205
	.word	-1144217469
	.word	972672471
	.word	-679777543
	.word	-1280253778
	.word	66666443
	.word	2024201240
	.word	-1839298433
	.word	1724370142
	.word	306436412
	.word	-1786412324
	.type	d14, @object
	.size	d14, 64
d14:
	.word	503151970
	.word	-828341485
	.word	170223887
	.word	-746979107
	.word	1553283131
	.word	-1436991286
	.word	-809606866
	.word	-2126850579
	.word	-2064187014
	.word	254237199
	.word	-509737051
	.word	2003882092
	.word	1019016818
	.word	17539890
	.word	-63338064
	.word	-1024688406
	.type	d15, @object
	.size	d15, 64
d15:
	.word	1222698279
	.word	-690343832
	.word	832898729
	.word	702736881
	.word	-1825175094
	.word	-1567725732
	.word	1564256841
	.word	-1964102202
	.word	-1827026657
	.word	784755536
	.word	-800075954
	.word	1095626046
	.word	1766722464
	.word	-2088770201
	.word	-1682649208
	.word	2026758122
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5124
ct_out:
	.zero	5124
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
