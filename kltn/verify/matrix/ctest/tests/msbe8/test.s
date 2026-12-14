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
	sw	s1,4(sp)
	sw	s2,0(sp)
 #APP
# 57 "test.c" 1
	# ---- CASE 01 [normal]
# 0 "" 2
 #NO_APP
	lui	s1,%hi(.LANCHOR0)
	addi	a1,s1,%lo(.LANCHOR0)
	li	a0,0
	call	ct_set
	addi	s1,s1,%lo(.LANCHOR0)
	addi	a1,s1,64
	li	a0,3
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+4)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+4)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 62 "test.c" 1
	msettilemi 1
# 0 "" 2
# 64 "test.c" 1
	msettileni 4
# 0 "" 2
# 66 "test.c" 1
	msettileki 16
# 0 "" 2
 #NO_APP
	lui	s0,%hi(ct_out)
	addi	s0,s0,%lo(ct_out)
	addi	t0,s0,260
	li	t1,16
 #APP
# 68 "test.c" 1
	msbe8 tr0, (t0), t1  # msbe8 tr0, (t0), t1 - base +0x100, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	call	ct_dump
	li	a5,1
	sw	a5,0(s0)
 #APP
# 73 "test.c" 1
	# ---- CASE 02 [normal]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s1,128
	call	ct_set
	addi	a1,s1,192
	li	a0,3
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+2564)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+2564)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 78 "test.c" 1
	msettilemi 1
# 0 "" 2
# 80 "test.c" 1
	msettileni 4
# 0 "" 2
# 82 "test.c" 1
	msettileki 16
# 0 "" 2
 #NO_APP
	li	t0,4096
	addi	t0,t0,-1020
	add	t0,s0,t0
	li	t1,32
 #APP
# 84 "test.c" 1
	msbe8 tr0, (t0), t1  # msbe8 tr0, (t0), t1 - base +0x200, stride 32
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4612)
	addi	a0,a0,%lo(ct_out+4612)
	call	ct_dump
	li	a5,2
	sw	a5,0(s0)
 #APP
# 89 "test.c" 1
	# ---- CASE 03 [normal]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s1,256
	call	ct_set
	addi	a1,s1,320
	li	a0,3
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+5124)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+5124)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 94 "test.c" 1
	msettilemi 1
# 0 "" 2
# 96 "test.c" 1
	msettileni 3
# 0 "" 2
# 98 "test.c" 1
	msettileki 8
# 0 "" 2
 #NO_APP
	li	t0,4096
	addi	t0,t0,1860
	add	t0,s0,t0
	li	t1,24
 #APP
# 100 "test.c" 1
	msbe8 tr0, (t0), t1  # msbe8 tr0, (t0), t1 - base +0x340, stride 24
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+7172)
	addi	a0,a0,%lo(ct_out+7172)
	li	s2,3
	call	ct_dump
	sw	s2,0(s0)
 #APP
# 105 "test.c" 1
	# ---- CASE 04 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s1,384
	call	ct_set
	addi	a1,s1,448
	mv	a0,s2
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+7684)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+7684)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 110 "test.c" 1
	msettilemi 1
# 0 "" 2
# 112 "test.c" 1
	msettileni 4
# 0 "" 2
# 114 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	li	t0,8192
	addi	t0,t0,516
	add	t0,s0,t0
	li	t1,16
 #APP
# 116 "test.c" 1
	msbe8 tr0, (t0), t1  # msbe8 tr0, (t0), t1 - base +0x400, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+9732)
	addi	a0,a0,%lo(ct_out+9732)
	call	ct_dump
	li	a5,4
	sw	a5,0(s0)
 #APP
# 121 "test.c" 1
	# ---- CASE 05 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s1,512
	call	ct_set
	addi	a1,s1,576
	mv	a0,s2
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+10244)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+10244)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 126 "test.c" 1
	msettilemi 1
# 0 "" 2
# 128 "test.c" 1
	msettileni 4
# 0 "" 2
# 130 "test.c" 1
	msettileki 3
# 0 "" 2
 #NO_APP
	li	t0,12288
	addi	t0,t0,-892
	add	t0,s0,t0
	li	t1,16
 #APP
# 132 "test.c" 1
	msbe8 tr0, (t0), t1  # msbe8 tr0, (t0), t1 - base +0x480, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+12292)
	addi	a0,a0,%lo(ct_out+12292)
	call	ct_dump
	li	a5,5
	sw	a5,0(s0)
 #APP
# 137 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s1,640
	call	ct_set
	addi	a1,s1,704
	mv	a0,s2
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+12804)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+12804)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 142 "test.c" 1
	msettilemi 1
# 0 "" 2
# 144 "test.c" 1
	msettileni 4
# 0 "" 2
# 146 "test.c" 1
	msettileki 16
# 0 "" 2
 #NO_APP
	li	t0,12288
	addi	t0,t0,1796
	add	t0,s0,t0
 #APP
# 148 "test.c" 1
	msbe8 tr0, (t0), t1  # msbe8 tr0, (t0), t1 - base +0x500, stride 0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+14852)
	addi	a0,a0,%lo(ct_out+14852)
	call	ct_dump
	li	a5,6
	sw	a5,0(s0)
 #APP
# 153 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s1,768
	call	ct_set
	addi	a1,s1,832
	mv	a0,s2
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+15364)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+15364)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 158 "test.c" 1
	msettilemi 1
# 0 "" 2
# 160 "test.c" 1
	msettileni 4
# 0 "" 2
# 162 "test.c" 1
	msettileki 16
# 0 "" 2
 #NO_APP
	li	t0,16384
	addi	t0,t0,964
	add	t0,s0,t0
	li	t1,16
 #APP
# 164 "test.c" 1
	msbe8 tr0, (t0), t1  # msbe8 tr0, (t0), t1 - base +0x7C0, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+17412)
	addi	a0,a0,%lo(ct_out+17412)
	call	ct_dump
	li	a5,7
	sw	a5,0(s0)
 #APP
# 169 "test.c" 1
	# ---- CASE 08 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s1,896
	call	ct_set
	addi	a1,s1,960
	mv	a0,s2
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+17924)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+17924)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 174 "test.c" 1
	msettilemi 1
# 0 "" 2
# 176 "test.c" 1
	msettileni 0
# 0 "" 2
# 178 "test.c" 1
	msettileki 16
# 0 "" 2
 #NO_APP
	li	t0,16384
	addi	t0,t0,1796
	add	t0,s0,t0
	li	t1,16
 #APP
# 180 "test.c" 1
	msbe8 tr0, (t0), t1  # msbe8 tr0, (t0), t1 - base +0x100, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+19972)
	addi	a0,a0,%lo(ct_out+19972)
	call	ct_dump
	li	a5,8
	sw	a5,0(s0)
 #APP
# 185 "test.c" 1
	# ---- CASE 09 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s1,1024
	call	ct_set
	addi	a1,s1,1088
	mv	a0,s2
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+20484)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+20484)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 190 "test.c" 1
	msettilemi 1
# 0 "" 2
# 192 "test.c" 1
	msettileni 4
# 0 "" 2
# 194 "test.c" 1
	msettileki 0
# 0 "" 2
 #NO_APP
	li	t0,20480
	addi	t0,t0,260
	add	t0,s0,t0
	li	t1,16
 #APP
# 196 "test.c" 1
	msbe8 tr0, (t0), t1  # msbe8 tr0, (t0), t1 - base +0x100, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+22532)
	addi	a0,a0,%lo(ct_out+22532)
	call	ct_dump
	li	a5,9
	sw	a5,0(s0)
 #APP
# 201 "test.c" 1
	# ---- CASE 10 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s1,1152
	call	ct_set
	addi	a1,s1,1216
	mv	a0,s2
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+23044)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+23044)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 206 "test.c" 1
	msettilemi 1
# 0 "" 2
# 208 "test.c" 1
	msettileni 9
# 0 "" 2
# 210 "test.c" 1
	msettileki 20
# 0 "" 2
 #NO_APP
	li	t0,24576
	addi	t0,t0,4
	add	t0,s0,t0
	li	t1,16
 #APP
# 212 "test.c" 1
	msbe8 tr0, (t0), t1  # msbe8 tr0, (t0), t1 - base +0x600, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+25092)
	addi	a0,a0,%lo(ct_out+25092)
	call	ct_dump
	li	a5,10
	sw	a5,0(s0)
 #APP
# 217 "test.c" 1
	# ---- CASE 11 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s1,1280
	call	ct_set
	addi	a1,s1,1344
	mv	a0,s2
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+25604)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+25604)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 222 "test.c" 1
	msettilemi 1
# 0 "" 2
# 224 "test.c" 1
	msettileni 4
# 0 "" 2
# 226 "test.c" 1
	msettileki 16
# 0 "" 2
 #NO_APP
	li	t0,28672
	addi	t0,t0,-1276
	add	t0,s0,t0
	li	t1,16
 #APP
# 228 "test.c" 1
	msbe8 tr3, (t0), t1  # msbe8 tr3, (t0), t1 - base +0x700, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+27652)
	addi	a0,a0,%lo(ct_out+27652)
	call	ct_dump
	li	a5,11
	sw	a5,0(s0)
 #APP
# 233 "test.c" 1
	# ---- CASE 12 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s1,1408
	call	ct_set
	addi	a1,s1,1472
	mv	a0,s2
	call	ct_set
	li	a1,-1515872256
	lui	a0,%hi(ct_out+28164)
	addi	a1,a1,1445
	addi	a0,a0,%lo(ct_out+28164)
	li	a2,512
	call	ct_fill
	li	t0,0
	li	t1,0
 #APP
# 238 "test.c" 1
	msettilemi 1
# 0 "" 2
# 240 "test.c" 1
	msettileni 4
# 0 "" 2
# 242 "test.c" 1
	msettileki 16
# 0 "" 2
 #NO_APP
	li	t0,28672
	addi	t0,t0,-252
	add	t0,s0,t0
	li	t1,16
 #APP
# 244 "test.c" 1
	.word 0x1662842b  # msbe8 tr0, (t0), t1 [d_size=1] - base +0x100, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+30212)
	addi	a0,a0,%lo(ct_out+30212)
	call	ct_dump
	li	a5,12
	lw	ra,12(sp)
	sw	a5,0(s0)
	lw	s0,8(sp)
	lw	s1,4(sp)
	lw	s2,0(sp)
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
	.word	2004760368
	.word	-223197793
	.word	-1481326295
	.word	1393800695
	.word	1074147375
	.word	1124364979
	.word	1694440548
	.word	-865704097
	.word	-1870205154
	.word	1786318225
	.word	1001034542
	.word	-581714116
	.word	-1898389819
	.word	-1518403516
	.word	117291149
	.word	1048220
	.type	d1, @object
	.size	d1, 64
d1:
	.word	200045174
	.word	312278314
	.word	-1213615606
	.word	-33209753
	.word	1776965908
	.word	-2143202151
	.word	-664212387
	.word	-1842993912
	.word	-1905913576
	.word	-187902735
	.word	604583254
	.word	-604899778
	.word	-458950592
	.word	1343796300
	.word	-1250738132
	.word	-1449493740
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-275527127
	.word	-1507364877
	.word	-1308785745
	.word	1228215359
	.word	-992014236
	.word	-368673591
	.word	-1406069863
	.word	1242993912
	.word	497993914
	.word	1321783614
	.word	1688151077
	.word	2124521143
	.word	-583663678
	.word	-1215298267
	.word	-1252312435
	.word	-359686456
	.type	d3, @object
	.size	d3, 64
d3:
	.word	-1925156389
	.word	-1816278718
	.word	1999849048
	.word	900138169
	.word	1211244587
	.word	-1334814666
	.word	1953746436
	.word	120549201
	.word	-1593406730
	.word	-320698839
	.word	-2049639646
	.word	1477384985
	.word	-1215460714
	.word	941453966
	.word	-1204706399
	.word	1979324456
	.type	d4, @object
	.size	d4, 64
d4:
	.word	224724646
	.word	2097341516
	.word	1774201428
	.word	-1385636708
	.word	1016095028
	.word	-2009450742
	.word	-1391881380
	.word	825125927
	.word	745557556
	.word	-8119824
	.word	-526527249
	.word	2081109810
	.word	-1487613968
	.word	-2127769488
	.word	-486329664
	.word	-414648370
	.type	d5, @object
	.size	d5, 64
d5:
	.word	-209398471
	.word	-2128350075
	.word	1895946997
	.word	-368051511
	.word	603974376
	.word	585227686
	.word	-1431636438
	.word	1621798619
	.word	1009623280
	.word	-2062041075
	.word	60446699
	.word	1478945128
	.word	755830894
	.word	629125316
	.word	-1060369185
	.word	894185040
	.type	d6, @object
	.size	d6, 64
d6:
	.word	1251446829
	.word	1565665879
	.word	-95784370
	.word	-251310071
	.word	-1482669497
	.word	-757039636
	.word	-933291142
	.word	68304143
	.word	-1592440873
	.word	-1085530630
	.word	-1893429770
	.word	237407078
	.word	-1295273639
	.word	-351578223
	.word	-433318821
	.word	-1801432063
	.type	d7, @object
	.size	d7, 64
d7:
	.word	-2127827505
	.word	2093370610
	.word	-1987427775
	.word	-231620926
	.word	-1753251524
	.word	-558550229
	.word	-779607524
	.word	986369097
	.word	419064763
	.word	-1707492483
	.word	-1770427933
	.word	-1190006535
	.word	-676515316
	.word	-250392218
	.word	1703823113
	.word	346944700
	.type	d8, @object
	.size	d8, 64
d8:
	.word	-1677639183
	.word	651303011
	.word	-469396834
	.word	-1431654190
	.word	247194441
	.word	1671403267
	.word	1578884143
	.word	-478980482
	.word	-457946712
	.word	-1438856252
	.word	515717687
	.word	-1026631121
	.word	1952609526
	.word	1440930798
	.word	-1761374733
	.word	-618944018
	.type	d9, @object
	.size	d9, 64
d9:
	.word	1612066360
	.word	-427950847
	.word	183102347
	.word	1198761668
	.word	-1237950253
	.word	-845367887
	.word	-1020331855
	.word	-310970167
	.word	83053525
	.word	817174004
	.word	-899467148
	.word	1561618501
	.word	1128283832
	.word	-2048652349
	.word	-297831542
	.word	986033621
	.type	d10, @object
	.size	d10, 64
d10:
	.word	-1440585548
	.word	759536870
	.word	-1431221107
	.word	-196954830
	.word	403284758
	.word	-171228380
	.word	1565176341
	.word	1353124113
	.word	-2061152879
	.word	658167830
	.word	2142938476
	.word	-1710893891
	.word	-1130484815
	.word	1060859718
	.word	437401193
	.word	1990716026
	.type	d11, @object
	.size	d11, 64
d11:
	.word	-117409381
	.word	1124377156
	.word	891181581
	.word	131742468
	.word	1076827571
	.word	1066054701
	.word	211777723
	.word	-685273871
	.word	-200896848
	.word	1717908019
	.word	-751827447
	.word	210740906
	.word	-627371897
	.word	-1209875900
	.word	1041637791
	.word	-779615335
	.type	d12, @object
	.size	d12, 64
d12:
	.word	1229340898
	.word	1323128951
	.word	-695086847
	.word	964279863
	.word	-1452295535
	.word	-1069361521
	.word	1768039656
	.word	-8200073
	.word	-961992625
	.word	56022208
	.word	1673230116
	.word	-2135150627
	.word	-1386864813
	.word	2008144801
	.word	2077090098
	.word	-1332002571
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-546930018
	.word	-2020824121
	.word	991353071
	.word	844546099
	.word	1022162779
	.word	2111257269
	.word	1356384893
	.word	-23979901
	.word	314727544
	.word	1071869499
	.word	779247169
	.word	938070955
	.word	699433913
	.word	1875483128
	.word	-941095195
	.word	-1078309982
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-1303996515
	.word	1689917879
	.word	738469240
	.word	-544946830
	.word	903130277
	.word	-1316475538
	.word	-1814860829
	.word	-822372976
	.word	-2139419501
	.word	721679069
	.word	237538766
	.word	310885994
	.word	-431857870
	.word	1739036859
	.word	2065260643
	.word	1232316446
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-845501164
	.word	-841119930
	.word	-1157263855
	.word	15094725
	.word	-489992090
	.word	443700888
	.word	-837442111
	.word	-498534512
	.word	1965580740
	.word	294844027
	.word	975266031
	.word	454439012
	.word	1768726713
	.word	-181476828
	.word	378850353
	.word	-1455715836
	.type	d16, @object
	.size	d16, 64
d16:
	.word	1310324429
	.word	-158357221
	.word	657167243
	.word	-702349924
	.word	110540765
	.word	719629535
	.word	2074676617
	.word	336388804
	.word	-1653269174
	.word	1512520310
	.word	1323561332
	.word	836080871
	.word	229896130
	.word	-1288603301
	.word	1288099844
	.word	1722591637
	.type	d17, @object
	.size	d17, 64
d17:
	.word	-833363000
	.word	-1796558709
	.word	1686974779
	.word	1157047893
	.word	93227528
	.word	-380102013
	.word	-1296315070
	.word	1431227618
	.word	-311491157
	.word	1893472276
	.word	891273832
	.word	1725288028
	.word	-1014588192
	.word	-773301271
	.word	-1780582848
	.word	2098874945
	.type	d18, @object
	.size	d18, 64
d18:
	.word	1463524495
	.word	-632639076
	.word	-1263648368
	.word	1220049695
	.word	1200085509
	.word	1935293951
	.word	-12902358
	.word	540743695
	.word	2095724505
	.word	692281176
	.word	-77119403
	.word	1613044100
	.word	2136452902
	.word	305778101
	.word	1238750579
	.word	437916283
	.type	d19, @object
	.size	d19, 64
d19:
	.word	566852090
	.word	637649084
	.word	1364349674
	.word	-2131662224
	.word	-299288336
	.word	551099167
	.word	-215777041
	.word	-663237653
	.word	-572423569
	.word	-859762630
	.word	-1187740106
	.word	2033569525
	.word	1466695342
	.word	870615451
	.word	-710518990
	.word	-1435247570
	.type	d20, @object
	.size	d20, 64
d20:
	.word	-62546714
	.word	1483788851
	.word	-1551309085
	.word	-1295317859
	.word	-765226291
	.word	1650360309
	.word	604207824
	.word	-1211334957
	.word	-509063639
	.word	-902910654
	.word	-2010735276
	.word	-1033289061
	.word	629702426
	.word	-1539505414
	.word	-555135440
	.word	733655507
	.type	d21, @object
	.size	d21, 64
d21:
	.word	2116173086
	.word	1546189948
	.word	865846796
	.word	-956676290
	.word	-1700770360
	.word	-672126640
	.word	-1361082719
	.word	539075223
	.word	1108588171
	.word	435197027
	.word	-2666215
	.word	-668861278
	.word	1005792557
	.word	-1584558397
	.word	-949535537
	.word	1582122503
	.type	d22, @object
	.size	d22, 64
d22:
	.word	1921286231
	.word	-97648300
	.word	-774736847
	.word	-521425497
	.word	-398484382
	.word	-694550090
	.word	-629840825
	.word	2081460347
	.word	-1163469217
	.word	-1753390168
	.word	437936702
	.word	1705170478
	.word	376882131
	.word	-1794463404
	.word	-278482433
	.word	2103340367
	.type	d23, @object
	.size	d23, 64
d23:
	.word	274998269
	.word	-511627049
	.word	635637872
	.word	522327822
	.word	-866103530
	.word	-1430857979
	.word	999648914
	.word	543686250
	.word	-139926859
	.word	721855514
	.word	-859192273
	.word	-1856182184
	.word	1166267231
	.word	314002905
	.word	-1774900518
	.word	1881526567
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 30724
ct_out:
	.zero	30724
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
