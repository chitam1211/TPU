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
 #APP
# 57 "test.c" 1
	# ---- CASE 01 [normal]
# 0 "" 2
 #NO_APP
	lui	s1,%hi(.LANCHOR0)
	addi	a1,s1,%lo(.LANCHOR0)
	li	a0,4
	call	ct_set
	addi	s1,s1,%lo(.LANCHOR0)
	addi	a1,s1,64
	li	a0,7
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
	msettilemi 4
# 0 "" 2
# 64 "test.c" 1
	msettileni 4
# 0 "" 2
# 66 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	lui	s0,%hi(ct_out)
	addi	s0,s0,%lo(ct_out)
	addi	t0,s0,260
	li	t1,16
 #APP
# 68 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - base +0x100, stride 16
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
	li	a0,4
	addi	a1,s1,128
	call	ct_set
	addi	a1,s1,192
	li	a0,7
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
	msettilemi 4
# 0 "" 2
# 80 "test.c" 1
	msettileni 4
# 0 "" 2
# 82 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t0,4096
	addi	t0,t0,-1020
	add	t0,s0,t0
	li	t1,32
 #APP
# 84 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - base +0x200, stride 32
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
	li	a0,4
	addi	a1,s1,256
	call	ct_set
	addi	a1,s1,320
	li	a0,7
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
	msettilemi 3
# 0 "" 2
# 96 "test.c" 1
	msettileni 3
# 0 "" 2
# 98 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t0,4096
	addi	t0,t0,1860
	add	t0,s0,t0
	li	t1,24
 #APP
# 100 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - base +0x340, stride 24
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+7172)
	addi	a0,a0,%lo(ct_out+7172)
	call	ct_dump
	li	a5,3
	sw	a5,0(s0)
 #APP
# 105 "test.c" 1
	# ---- CASE 04 [edge]
# 0 "" 2
 #NO_APP
	li	a0,4
	addi	a1,s1,384
	call	ct_set
	addi	a1,s1,448
	li	a0,7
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
	msettilemi 4
# 0 "" 2
# 112 "test.c" 1
	msettileni 1
# 0 "" 2
# 114 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t0,8192
	addi	t0,t0,516
	add	t0,s0,t0
	li	t1,16
 #APP
# 116 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - base +0x400, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+9732)
	addi	a0,a0,%lo(ct_out+9732)
	li	s2,4
	call	ct_dump
	sw	s2,0(s0)
 #APP
# 121 "test.c" 1
	# ---- CASE 05 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s1,512
	mv	a0,s2
	call	ct_set
	addi	a1,s1,576
	li	a0,7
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
	msettileni 2
# 0 "" 2
# 130 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t0,12288
	addi	t0,t0,-892
	add	t0,s0,t0
	li	t1,16
 #APP
# 132 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - base +0x480, stride 16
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
	addi	a1,s1,640
	mv	a0,s2
	call	ct_set
	addi	a1,s1,704
	li	a0,7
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
	msettilemi 4
# 0 "" 2
# 144 "test.c" 1
	msettileni 4
# 0 "" 2
# 146 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t0,12288
	addi	t0,t0,1796
	add	t0,s0,t0
 #APP
# 148 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - base +0x500, stride 0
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
	addi	a1,s1,768
	mv	a0,s2
	call	ct_set
	addi	a1,s1,832
	li	a0,7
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
	msettilemi 4
# 0 "" 2
# 160 "test.c" 1
	msettileni 4
# 0 "" 2
# 162 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t0,16384
	addi	t0,t0,964
	add	t0,s0,t0
	li	t1,16
 #APP
# 164 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - base +0x7C0, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+17412)
	addi	a0,a0,%lo(ct_out+17412)
	li	s3,7
	call	ct_dump
	sw	s3,0(s0)
 #APP
# 169 "test.c" 1
	# ---- CASE 08 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s1,896
	mv	a0,s2
	call	ct_set
	addi	a1,s1,960
	mv	a0,s3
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
	msettilemi 0
# 0 "" 2
# 176 "test.c" 1
	msettileni 4
# 0 "" 2
# 178 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t0,16384
	addi	t0,t0,1796
	add	t0,s0,t0
	li	t1,16
 #APP
# 180 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - base +0x100, stride 16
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
	addi	a1,s1,1024
	mv	a0,s2
	call	ct_set
	addi	a1,s1,1088
	mv	a0,s3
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
	msettilemi 4
# 0 "" 2
# 192 "test.c" 1
	msettileni 0
# 0 "" 2
# 194 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t0,20480
	addi	t0,t0,260
	add	t0,s0,t0
	li	t1,16
 #APP
# 196 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - base +0x100, stride 16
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
	addi	a1,s1,1152
	mv	a0,s2
	call	ct_set
	addi	a1,s1,1216
	mv	a0,s3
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
	msettilemi 9
# 0 "" 2
# 208 "test.c" 1
	msettileni 4
# 0 "" 2
# 210 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t0,24576
	add	t0,t0,s2
	add	t0,s0,t0
	li	t1,16
 #APP
# 212 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - base +0x600, stride 16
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
	addi	a1,s1,1280
	mv	a0,s2
	call	ct_set
	addi	a1,s1,1344
	mv	a0,s3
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
	msettilemi 4
# 0 "" 2
# 224 "test.c" 1
	msettileni 4
# 0 "" 2
# 226 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t0,28672
	addi	t0,t0,-1276
	add	t0,s0,t0
	li	t1,20
 #APP
# 228 "test.c" 1
	msce32 acc3, (t0), t1  # msce32 acc3, (t0), t1 - base +0x700, stride 20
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
	mv	a0,s2
	addi	a1,s1,1408
	call	ct_set
	addi	a1,s1,1472
	mv	a0,s3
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
	msettilemi 4
# 0 "" 2
# 240 "test.c" 1
	msettileni 4
# 0 "" 2
# 242 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t0,28672
	addi	t0,t0,-252
	add	t0,s0,t0
	li	t1,16
 #APP
# 244 "test.c" 1
	.word 0x2662862b  # msce32 acc0, (t0), t1 [d_size=1] - base +0x100, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+30212)
	addi	a0,a0,%lo(ct_out+30212)
	call	ct_dump
	li	a5,12
	lw	ra,28(sp)
	sw	a5,0(s0)
	lw	s0,24(sp)
	lw	s1,20(sp)
	lw	s2,16(sp)
	lw	s3,12(sp)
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
	.word	292453027
	.word	1778596909
	.word	1005830036
	.word	-120475248
	.word	-362070382
	.word	1124818882
	.word	-590736378
	.word	378680264
	.word	870207327
	.word	-510488733
	.word	-1396790140
	.word	1699747211
	.word	-1696801348
	.word	-485872956
	.word	1063533574
	.word	-694956797
	.type	d1, @object
	.size	d1, 64
d1:
	.word	1387781159
	.word	-428457752
	.word	801299383
	.word	-2034015130
	.word	1985178008
	.word	-1188025593
	.word	1409117367
	.word	-1753614038
	.word	496963508
	.word	-833153596
	.word	-131280240
	.word	-732435547
	.word	635739457
	.word	-394961347
	.word	-188040039
	.word	811257867
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-1554403522
	.word	-7084776
	.word	-1470167739
	.word	-41086889
	.word	-1244965238
	.word	-727058206
	.word	746921570
	.word	379429361
	.word	1310321184
	.word	-760642990
	.word	2129370207
	.word	546172609
	.word	1536171249
	.word	1308432409
	.word	-1854058185
	.word	927680840
	.type	d3, @object
	.size	d3, 64
d3:
	.word	-92767298
	.word	938549282
	.word	901045135
	.word	-232529719
	.word	839552304
	.word	-1471379821
	.word	-206193366
	.word	-326115210
	.word	908558105
	.word	1027713924
	.word	1059015151
	.word	444410371
	.word	1438496326
	.word	389909935
	.word	457986824
	.word	-1271649230
	.type	d4, @object
	.size	d4, 64
d4:
	.word	319670365
	.word	-772212202
	.word	199075992
	.word	-2031628803
	.word	213765593
	.word	1911882925
	.word	-1670408201
	.word	-2032036953
	.word	-580257688
	.word	228559575
	.word	-429732857
	.word	-600091447
	.word	-498724904
	.word	1839664418
	.word	1896305228
	.word	-1271108293
	.type	d5, @object
	.size	d5, 64
d5:
	.word	-102272760
	.word	-331785829
	.word	1829596137
	.word	-456709709
	.word	471623439
	.word	-938314306
	.word	-145074020
	.word	-1510872686
	.word	-1359272359
	.word	336103448
	.word	32604327
	.word	-889694057
	.word	-2013229339
	.word	-1819512778
	.word	-841337951
	.word	1326429734
	.type	d6, @object
	.size	d6, 64
d6:
	.word	557671089
	.word	254439964
	.word	-1356246794
	.word	728533359
	.word	-311693521
	.word	-926271811
	.word	-3755607
	.word	766690841
	.word	-321521904
	.word	-1933768743
	.word	2073919545
	.word	1903121580
	.word	-1234446085
	.word	-416332317
	.word	-1690802591
	.word	-2120456946
	.type	d7, @object
	.size	d7, 64
d7:
	.word	1172098203
	.word	2057486981
	.word	-1742422462
	.word	1266697447
	.word	-628546128
	.word	257980378
	.word	428179378
	.word	-2144672205
	.word	1510252666
	.word	1443631772
	.word	-1450464312
	.word	-2011508819
	.word	-1899594674
	.word	415597773
	.word	-629871222
	.word	-843034248
	.type	d8, @object
	.size	d8, 64
d8:
	.word	1263974014
	.word	-697920550
	.word	1403909583
	.word	-1568225679
	.word	1900232083
	.word	-1504863719
	.word	-1624636261
	.word	197820015
	.word	-15543876
	.word	800304295
	.word	1389944894
	.word	-133945249
	.word	609550750
	.word	-68532954
	.word	-1988856733
	.word	156803867
	.type	d9, @object
	.size	d9, 64
d9:
	.word	-344846151
	.word	1965798438
	.word	-839347269
	.word	1822225712
	.word	1115263073
	.word	-1620295517
	.word	248421325
	.word	-632122514
	.word	-1760654335
	.word	-37885320
	.word	1508383200
	.word	-789261658
	.word	1127783690
	.word	-1291092927
	.word	-1761646314
	.word	151126091
	.type	d10, @object
	.size	d10, 64
d10:
	.word	128688760
	.word	-1435656440
	.word	-851874912
	.word	850400206
	.word	1048446287
	.word	1114629796
	.word	966741317
	.word	-1032603020
	.word	-853998719
	.word	410320451
	.word	-653104405
	.word	2138678687
	.word	1004878831
	.word	1966494578
	.word	522799601
	.word	-2036663087
	.type	d11, @object
	.size	d11, 64
d11:
	.word	972412080
	.word	179100574
	.word	-1873380569
	.word	471011657
	.word	1464131104
	.word	-961471180
	.word	-826795917
	.word	1984371545
	.word	-1485422850
	.word	1243176734
	.word	-1659317431
	.word	-1875293873
	.word	1627238101
	.word	1615299129
	.word	-1853284493
	.word	1490028170
	.type	d12, @object
	.size	d12, 64
d12:
	.word	2141057388
	.word	-1736830809
	.word	-63832712
	.word	-6384844
	.word	-2123766623
	.word	2010501424
	.word	-445642423
	.word	-1521712716
	.word	1504550789
	.word	-2706552
	.word	925048845
	.word	993728254
	.word	1484393588
	.word	-1916289479
	.word	1567576338
	.word	-599212723
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-229758407
	.word	-1358045083
	.word	-1032775467
	.word	1075417061
	.word	1127873614
	.word	1243660981
	.word	93365119
	.word	-1679581455
	.word	348176946
	.word	-542930056
	.word	-910382368
	.word	993764522
	.word	1141414405
	.word	826979685
	.word	-1920180490
	.word	-970254490
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-741271226
	.word	-880796362
	.word	-1672508522
	.word	-1172423536
	.word	-2018599334
	.word	-1472789279
	.word	-1797424494
	.word	-1559499198
	.word	-1005398045
	.word	-251262424
	.word	1904020512
	.word	1809127805
	.word	-1620727077
	.word	562799969
	.word	-1632022788
	.word	1588213641
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-820448882
	.word	847643460
	.word	1007914451
	.word	2096797905
	.word	-430623443
	.word	-957351575
	.word	362750609
	.word	1406134159
	.word	1209023787
	.word	234863217
	.word	-579316095
	.word	1531718638
	.word	1641897896
	.word	-1632705636
	.word	-1194396642
	.word	1546059901
	.type	d16, @object
	.size	d16, 64
d16:
	.word	-1635083182
	.word	376104936
	.word	-567667288
	.word	1493017022
	.word	-2024837256
	.word	-1609491104
	.word	-1363357724
	.word	261366562
	.word	176252441
	.word	-768221001
	.word	-2038390560
	.word	-1566697325
	.word	116379594
	.word	2096004189
	.word	1538592355
	.word	-1140223137
	.type	d17, @object
	.size	d17, 64
d17:
	.word	-832164419
	.word	1400947142
	.word	-1811226276
	.word	-1218654188
	.word	-37189581
	.word	1626375878
	.word	-315442698
	.word	-1456366418
	.word	-992460045
	.word	429819916
	.word	1862496705
	.word	1029795712
	.word	-297123668
	.word	-1938471292
	.word	405789501
	.word	367782005
	.type	d18, @object
	.size	d18, 64
d18:
	.word	9766832
	.word	97881762
	.word	1451592165
	.word	-958732445
	.word	2059680415
	.word	-1747713165
	.word	28542049
	.word	-158189728
	.word	-1920588567
	.word	1470638910
	.word	1294856021
	.word	-852715633
	.word	-1011430799
	.word	1837428204
	.word	750976856
	.word	988965059
	.type	d19, @object
	.size	d19, 64
d19:
	.word	-264108169
	.word	-2132763816
	.word	1783472327
	.word	1049704656
	.word	-1336426517
	.word	278988340
	.word	316301243
	.word	-1063129471
	.word	626992555
	.word	-1215371254
	.word	-826951677
	.word	-644749996
	.word	-1283271917
	.word	1621534013
	.word	-1957301248
	.word	-602514082
	.type	d20, @object
	.size	d20, 64
d20:
	.word	106898758
	.word	1020153975
	.word	-1192835537
	.word	1658633412
	.word	-113935747
	.word	860262408
	.word	-1244101419
	.word	1413831137
	.word	-1326994542
	.word	478020749
	.word	-377163943
	.word	-1186470212
	.word	-455899188
	.word	2134016696
	.word	-663596650
	.word	-2138918595
	.type	d21, @object
	.size	d21, 64
d21:
	.word	-1521840525
	.word	699363621
	.word	-1105030009
	.word	-443136189
	.word	865101711
	.word	1630853757
	.word	491522029
	.word	171904507
	.word	599812637
	.word	-135182721
	.word	-333057835
	.word	1123856579
	.word	239140337
	.word	1436679363
	.word	-840690715
	.word	-1536146413
	.type	d22, @object
	.size	d22, 64
d22:
	.word	-836562781
	.word	1280096078
	.word	-757933340
	.word	-459265971
	.word	-2084181887
	.word	-492284682
	.word	-336893037
	.word	-1290668662
	.word	1338607717
	.word	256253020
	.word	-654258382
	.word	621567664
	.word	-1428612838
	.word	324210882
	.word	1553284891
	.word	-221057455
	.type	d23, @object
	.size	d23, 64
d23:
	.word	-1865115511
	.word	-663617456
	.word	-1346419960
	.word	224260633
	.word	1022804102
	.word	-1029422573
	.word	-1038465718
	.word	-42201850
	.word	-1316896252
	.word	126415124
	.word	1669465443
	.word	1313151182
	.word	829296498
	.word	-1587647633
	.word	-1124383019
	.word	1348655318
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 30724
ct_out:
	.zero	30724
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
