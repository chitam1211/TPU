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
# 44 "test.c" 1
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
# 48 "test.c" 1
	msettilemi 2
# 0 "" 2
# 50 "test.c" 1
	msettileni 3
# 0 "" 2
# 52 "test.c" 1
	msettileki 5
# 0 "" 2
# 54 "test.c" 1
	msettilemi 4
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
# 58 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s2,%lo(ct_out+68)
 #APP
# 60 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+132)
	addi	a0,a0,%lo(ct_out+132)
	call	ct_dump
	li	a5,1
	sw	a5,0(s1)
 #APP
# 65 "test.c" 1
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
# 69 "test.c" 1
	msettilemi 2
# 0 "" 2
# 71 "test.c" 1
	msettileni 3
# 0 "" 2
# 73 "test.c" 1
	msettileki 5
# 0 "" 2
# 75 "test.c" 1
	msettilemi 2
# 0 "" 2
 #NO_APP
	lui	s3,%hi(ct_out+644)
	li	a1,-1515872256
	addi	a0,s3,%lo(ct_out+644)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s2,%hi(ct_out+708)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s2,%lo(ct_out+708)
	li	a2,16
	call	ct_fill
	addi	t0,s3,%lo(ct_out+644)
	li	t1,16
 #APP
# 79 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s2,%lo(ct_out+708)
 #APP
# 81 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+772)
	addi	a0,a0,%lo(ct_out+772)
	call	ct_dump
	li	a5,2
	sw	a5,0(s1)
 #APP
# 86 "test.c" 1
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
# 90 "test.c" 1
	msettilemi 2
# 0 "" 2
# 92 "test.c" 1
	msettileni 3
# 0 "" 2
# 94 "test.c" 1
	msettileki 5
# 0 "" 2
# 96 "test.c" 1
	msettilemi 1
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
# 100 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s2,%lo(ct_out+1348)
 #APP
# 102 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1412)
	addi	a0,a0,%lo(ct_out+1412)
	call	ct_dump
	li	a5,3
	sw	a5,0(s1)
 #APP
# 107 "test.c" 1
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
# 111 "test.c" 1
	msettilemi 2
# 0 "" 2
# 113 "test.c" 1
	msettileni 3
# 0 "" 2
# 115 "test.c" 1
	msettileki 5
# 0 "" 2
# 117 "test.c" 1
	msettilemi 0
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
# 121 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s2,%lo(ct_out+1988)
 #APP
# 123 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	li	s2,4
	call	ct_dump
	sw	s2,0(s1)
 #APP
# 128 "test.c" 1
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
# 132 "test.c" 1
	msettilemi 2
# 0 "" 2
# 134 "test.c" 1
	msettileni 3
# 0 "" 2
# 136 "test.c" 1
	msettileki 5
# 0 "" 2
# 138 "test.c" 1
	msettilemi 5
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
# 142 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s3,%lo(ct_out+2628)
 #APP
# 144 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2692)
	addi	a0,a0,%lo(ct_out+2692)
	call	ct_dump
	li	a5,5
	sw	a5,0(s1)
 #APP
# 149 "test.c" 1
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
# 153 "test.c" 1
	msettilemi 2
# 0 "" 2
# 155 "test.c" 1
	msettileni 3
# 0 "" 2
# 157 "test.c" 1
	msettileki 5
# 0 "" 2
# 159 "test.c" 1
	msettilemi 1023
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
# 163 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s3,%lo(ct_out+3268)
 #APP
# 165 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3332)
	addi	a0,a0,%lo(ct_out+3332)
	call	ct_dump
	li	a5,6
	sw	a5,0(s1)
 #APP
# 170 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s2
	addi	a1,s0,768
	call	ct_set
	addi	a1,s0,832
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 174 "test.c" 1
	msettilemi 2
# 0 "" 2
# 176 "test.c" 1
	msettileni 3
# 0 "" 2
# 178 "test.c" 1
	msettileki 5
# 0 "" 2
# 180 "test.c" 1
	msettilemi 7
# 0 "" 2
 #NO_APP
	lui	s2,%hi(ct_out+3844)
	li	a1,-1515872256
	addi	a0,s2,%lo(ct_out+3844)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s0,%hi(ct_out+3908)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s0,%lo(ct_out+3908)
	li	a2,16
	call	ct_fill
	addi	t0,s2,%lo(ct_out+3844)
	li	t1,16
 #APP
# 184 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s0,%lo(ct_out+3908)
 #APP
# 186 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3972)
	addi	a0,a0,%lo(ct_out+3972)
	call	ct_dump
	lw	ra,28(sp)
	lw	s0,24(sp)
	li	a5,7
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
	.word	-368011184
	.word	-402387996
	.word	1401172158
	.word	1444512085
	.word	995732294
	.word	-584912769
	.word	-883740554
	.word	679300485
	.word	-186871561
	.word	754999812
	.word	-1408403490
	.word	-1788342828
	.word	-1062651448
	.word	336153515
	.word	-1032430932
	.word	716662471
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-2097486469
	.word	1802102084
	.word	102527534
	.word	1114714721
	.word	-1359708385
	.word	-242994504
	.word	-1749187687
	.word	589690869
	.word	208920268
	.word	1826749762
	.word	240085803
	.word	593718456
	.word	662133625
	.word	-320832236
	.word	1071724144
	.word	-1658802042
	.type	d2, @object
	.size	d2, 64
d2:
	.word	1033957375
	.word	1472635585
	.word	113837926
	.word	-1882933207
	.word	1743785147
	.word	1409242603
	.word	-890942418
	.word	-167943536
	.word	385003086
	.word	-687274694
	.word	-914772579
	.word	-691644124
	.word	794479650
	.word	-1508234629
	.word	-1894223470
	.word	-1597321315
	.type	d3, @object
	.size	d3, 64
d3:
	.word	2133231411
	.word	-966963589
	.word	1219346734
	.word	1886061061
	.word	-408435470
	.word	72476679
	.word	894929509
	.word	1181919356
	.word	2114846174
	.word	-1340594298
	.word	-1769380632
	.word	-1206646854
	.word	515953774
	.word	-1437372917
	.word	987222333
	.word	-1887981349
	.type	d4, @object
	.size	d4, 64
d4:
	.word	71542716
	.word	1899841071
	.word	-2085233167
	.word	-1683255279
	.word	1398505235
	.word	1165476535
	.word	-1078447710
	.word	-1060832194
	.word	2077949178
	.word	-1261391770
	.word	1816536997
	.word	-1634740669
	.word	1422074723
	.word	-61404400
	.word	-1228674096
	.word	2011816243
	.type	d5, @object
	.size	d5, 64
d5:
	.word	-1567488736
	.word	-556646842
	.word	1042029358
	.word	-1468700325
	.word	-961392490
	.word	1533127343
	.word	-816921205
	.word	-70221035
	.word	1435862412
	.word	-854682140
	.word	848372316
	.word	-192812552
	.word	-724878992
	.word	455287580
	.word	1089613522
	.word	-2009598253
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-429705815
	.word	115589385
	.word	846548833
	.word	-1867541789
	.word	821404470
	.word	1164850495
	.word	1593571090
	.word	1258083930
	.word	-989300545
	.word	-840057624
	.word	1958834714
	.word	-1695097000
	.word	804593019
	.word	1300015228
	.word	-1447908039
	.word	1064736055
	.type	d7, @object
	.size	d7, 64
d7:
	.word	-1063566715
	.word	581325854
	.word	-349655742
	.word	580541881
	.word	1137139585
	.word	1654561547
	.word	-354866584
	.word	443227927
	.word	-920427022
	.word	1234113294
	.word	104501071
	.word	492607678
	.word	1205976775
	.word	-1482512325
	.word	-394287550
	.word	1630172457
	.type	d8, @object
	.size	d8, 64
d8:
	.word	572550072
	.word	-1059754075
	.word	1153530389
	.word	-1248461669
	.word	733039663
	.word	-1858269989
	.word	1960536386
	.word	636467209
	.word	-607673493
	.word	-1880571729
	.word	-1068519186
	.word	200815458
	.word	931812506
	.word	-531719472
	.word	-577124680
	.word	-1238206768
	.type	d9, @object
	.size	d9, 64
d9:
	.word	173097325
	.word	2128653470
	.word	684108025
	.word	2078068772
	.word	28920617
	.word	1246852025
	.word	744526218
	.word	150023290
	.word	933498342
	.word	1539806361
	.word	150705795
	.word	733517632
	.word	1677705236
	.word	-1286720456
	.word	-1790275427
	.word	-497188290
	.type	d10, @object
	.size	d10, 64
d10:
	.word	1836773048
	.word	896576170
	.word	1535703850
	.word	-1576576778
	.word	1396663401
	.word	465981388
	.word	611793617
	.word	785653525
	.word	2056193927
	.word	-22924025
	.word	911512923
	.word	1712683519
	.word	119438781
	.word	206607730
	.word	665429852
	.word	1162627714
	.type	d11, @object
	.size	d11, 64
d11:
	.word	1844898157
	.word	-825220398
	.word	-1271691531
	.word	-2114563324
	.word	1291659521
	.word	445107798
	.word	1213005733
	.word	1586097827
	.word	-1594484999
	.word	376587811
	.word	2121047438
	.word	274257424
	.word	-1849345204
	.word	117691694
	.word	-485751241
	.word	-628589791
	.type	d12, @object
	.size	d12, 64
d12:
	.word	949064240
	.word	1686600125
	.word	-176381925
	.word	-2114164009
	.word	373581794
	.word	-2026882976
	.word	-354588873
	.word	-421788968
	.word	1964469862
	.word	-1882706094
	.word	1081642865
	.word	-1793231886
	.word	196904202
	.word	-563887867
	.word	761259864
	.word	406967941
	.type	d13, @object
	.size	d13, 64
d13:
	.word	1378749610
	.word	-1174083586
	.word	1583312649
	.word	1440932178
	.word	-1794778096
	.word	-915959582
	.word	-1615653954
	.word	1058831658
	.word	-1036892987
	.word	302208676
	.word	-492813592
	.word	681085648
	.word	219616215
	.word	-1968864089
	.word	2018777205
	.word	-1030946933
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 4484
ct_out:
	.zero	4484
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
