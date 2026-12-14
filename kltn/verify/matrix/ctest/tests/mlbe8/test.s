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
	sw	s5,4(sp)
 #APP
# 135 "test.c" 1
	# ---- CASE 01 [normal]
# 0 "" 2
 #NO_APP
	lui	s0,%hi(.LANCHOR0)
	addi	a1,s0,%lo(.LANCHOR0)
	li	a0,0
	call	ct_set
	addi	s0,s0,%lo(.LANCHOR0)
	addi	a1,s0,64
	li	a0,3
	call	ct_set
	addi	a1,s0,128
	li	a0,1
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 140 "test.c" 1
	msettilemi 1
# 0 "" 2
# 142 "test.c" 1
	msettileni 4
# 0 "" 2
# 144 "test.c" 1
	msettileki 16
# 0 "" 2
 #NO_APP
	lui	s3,%hi(ct_src)
	addi	s3,s3,%lo(ct_src)
	addi	s5,s3,256
	mv	t0,s5
	li	t1,16
 #APP
# 146 "test.c" 1
	mlbe8 tr0, (t0), t1  # mlbe8 tr0, (t0), t1 - base +0x100, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4)
	lui	s1,%hi(ct_out)
	addi	a0,a0,%lo(ct_out+4)
	addi	s1,s1,%lo(ct_out)
	li	s2,1
	call	ct_dump
	sw	s2,0(s1)
 #APP
# 151 "test.c" 1
	# ---- CASE 02 [normal]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,192
	call	ct_set
	addi	a1,s0,256
	li	a0,3
	call	ct_set
	addi	a1,s0,320
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 156 "test.c" 1
	msettilemi 1
# 0 "" 2
# 158 "test.c" 1
	msettileni 4
# 0 "" 2
# 160 "test.c" 1
	msettileki 16
# 0 "" 2
 #NO_APP
	li	t1,32
	addi	t0,s3,512
 #APP
# 162 "test.c" 1
	mlbe8 tr0, (t0), t1  # mlbe8 tr0, (t0), t1 - base +0x200, stride 32
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+516)
	addi	a0,a0,%lo(ct_out+516)
	call	ct_dump
	li	a5,2
	sw	a5,0(s1)
 #APP
# 167 "test.c" 1
	# ---- CASE 03 [normal]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,384
	call	ct_set
	addi	a1,s0,448
	li	a0,3
	call	ct_set
	addi	a1,s0,512
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 172 "test.c" 1
	msettilemi 1
# 0 "" 2
# 174 "test.c" 1
	msettileni 3
# 0 "" 2
# 176 "test.c" 1
	msettileki 8
# 0 "" 2
 #NO_APP
	li	t1,24
	addi	t0,s3,832
 #APP
# 178 "test.c" 1
	mlbe8 tr0, (t0), t1  # mlbe8 tr0, (t0), t1 - base +0x340, stride 24
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1028)
	addi	a0,a0,%lo(ct_out+1028)
	li	s4,3
	call	ct_dump
	sw	s4,0(s1)
 #APP
# 183 "test.c" 1
	# ---- CASE 04 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,576
	call	ct_set
	addi	a1,s0,640
	mv	a0,s4
	call	ct_set
	addi	a1,s0,704
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 188 "test.c" 1
	msettilemi 1
# 0 "" 2
# 190 "test.c" 1
	msettileni 4
# 0 "" 2
# 192 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	li	t1,16
	addi	t0,s3,1024
 #APP
# 194 "test.c" 1
	mlbe8 tr0, (t0), t1  # mlbe8 tr0, (t0), t1 - base +0x400, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1540)
	addi	a0,a0,%lo(ct_out+1540)
	call	ct_dump
	li	a5,4
	sw	a5,0(s1)
 #APP
# 199 "test.c" 1
	# ---- CASE 05 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,768
	call	ct_set
	addi	a1,s0,832
	mv	a0,s4
	call	ct_set
	addi	a1,s0,896
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 204 "test.c" 1
	msettilemi 1
# 0 "" 2
# 206 "test.c" 1
	msettileni 4
# 0 "" 2
# 208 "test.c" 1
	msettileki 3
# 0 "" 2
 #NO_APP
	li	t1,16
	addi	t0,s3,1152
 #APP
# 210 "test.c" 1
	mlbe8 tr0, (t0), t1  # mlbe8 tr0, (t0), t1 - base +0x480, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	call	ct_dump
	li	a5,5
	sw	a5,0(s1)
 #APP
# 215 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,960
	call	ct_set
	addi	a1,s0,1024
	mv	a0,s4
	call	ct_set
	addi	a1,s0,1088
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 220 "test.c" 1
	msettilemi 1
# 0 "" 2
# 222 "test.c" 1
	msettileni 4
# 0 "" 2
# 224 "test.c" 1
	msettileki 16
# 0 "" 2
 #NO_APP
	addi	t0,s3,1280
 #APP
# 226 "test.c" 1
	mlbe8 tr0, (t0), t1  # mlbe8 tr0, (t0), t1 - base +0x500, stride 0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2564)
	addi	a0,a0,%lo(ct_out+2564)
	call	ct_dump
	li	a5,6
	sw	a5,0(s1)
 #APP
# 231 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,1152
	call	ct_set
	addi	a1,s0,1216
	mv	a0,s4
	call	ct_set
	addi	a1,s0,1280
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 236 "test.c" 1
	msettilemi 1
# 0 "" 2
# 238 "test.c" 1
	msettileni 4
# 0 "" 2
# 240 "test.c" 1
	msettileki 16
# 0 "" 2
 #NO_APP
	li	t1,16
	addi	t0,s3,1984
 #APP
# 242 "test.c" 1
	mlbe8 tr0, (t0), t1  # mlbe8 tr0, (t0), t1 - base +0x7C0, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3076)
	addi	a0,a0,%lo(ct_out+3076)
	call	ct_dump
	li	a5,7
	sw	a5,0(s1)
 #APP
# 247 "test.c" 1
	# ---- CASE 08 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,1344
	call	ct_set
	addi	a1,s0,1408
	mv	a0,s4
	call	ct_set
	addi	a1,s0,1472
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 252 "test.c" 1
	msettilemi 1
# 0 "" 2
# 254 "test.c" 1
	msettileni 0
# 0 "" 2
# 256 "test.c" 1
	msettileki 16
# 0 "" 2
 #NO_APP
	li	t1,16
	mv	t0,s5
 #APP
# 258 "test.c" 1
	mlbe8 tr0, (t0), t1  # mlbe8 tr0, (t0), t1 - base +0x100, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3588)
	addi	a0,a0,%lo(ct_out+3588)
	call	ct_dump
	li	a5,8
	sw	a5,0(s1)
 #APP
# 263 "test.c" 1
	# ---- CASE 09 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,1536
	call	ct_set
	addi	a1,s0,1600
	mv	a0,s4
	call	ct_set
	addi	a1,s0,1664
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 268 "test.c" 1
	msettilemi 1
# 0 "" 2
# 270 "test.c" 1
	msettileni 4
# 0 "" 2
# 272 "test.c" 1
	msettileki 0
# 0 "" 2
 #NO_APP
	li	t1,16
	mv	t0,s5
 #APP
# 274 "test.c" 1
	mlbe8 tr0, (t0), t1  # mlbe8 tr0, (t0), t1 - base +0x100, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4100)
	addi	a0,a0,%lo(ct_out+4100)
	call	ct_dump
	li	a5,9
	sw	a5,0(s1)
 #APP
# 279 "test.c" 1
	# ---- CASE 10 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,1728
	call	ct_set
	addi	a1,s0,1792
	mv	a0,s4
	call	ct_set
	addi	a1,s0,1856
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 284 "test.c" 1
	msettilemi 1
# 0 "" 2
# 286 "test.c" 1
	msettileni 9
# 0 "" 2
# 288 "test.c" 1
	msettileki 20
# 0 "" 2
 #NO_APP
	li	t1,16
	addi	t0,s3,1536
 #APP
# 290 "test.c" 1
	mlbe8 tr0, (t0), t1  # mlbe8 tr0, (t0), t1 - base +0x600, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4612)
	addi	a0,a0,%lo(ct_out+4612)
	call	ct_dump
	li	a5,10
	sw	a5,0(s1)
 #APP
# 295 "test.c" 1
	# ---- CASE 11 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,1920
	call	ct_set
	addi	a1,s0,1984
	mv	a0,s4
	lui	s0,%hi(.LANCHOR1)
	call	ct_set
	addi	s0,s0,%lo(.LANCHOR1)
	mv	a0,s2
	addi	a1,s0,-2048
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 300 "test.c" 1
	msettilemi 1
# 0 "" 2
# 302 "test.c" 1
	msettileni 4
# 0 "" 2
# 304 "test.c" 1
	msettileki 16
# 0 "" 2
 #NO_APP
	li	t1,16
	addi	t0,s3,1792
 #APP
# 306 "test.c" 1
	mlbe8 tr3, (t0), t1  # mlbe8 tr3, (t0), t1 - base +0x700, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+5124)
	addi	a0,a0,%lo(ct_out+5124)
	call	ct_dump
	li	a5,11
	sw	a5,0(s1)
 #APP
# 311 "test.c" 1
	# ---- CASE 12 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,-1984
	call	ct_set
	mv	a0,s4
	addi	a1,s0,-1920
	call	ct_set
	addi	a1,s0,-1856
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 316 "test.c" 1
	msettilemi 1
# 0 "" 2
# 318 "test.c" 1
	msettileni 4
# 0 "" 2
# 320 "test.c" 1
	msettileki 16
# 0 "" 2
 #NO_APP
	li	t1,16
	mv	t0,s5
 #APP
# 322 "test.c" 1
	.word 0x1462842b  # mlbe8 tr0, (t0), t1 [d_size=1] - base +0x100, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+5636)
	addi	a0,a0,%lo(ct_out+5636)
	call	ct_dump
	lw	ra,28(sp)
	lw	s0,24(sp)
	li	a5,12
	sw	a5,0(s1)
	lw	s2,16(sp)
	lw	s1,20(sp)
	lw	s3,12(sp)
	lw	s4,8(sp)
	lw	s5,4(sp)
	li	a0,0
	addi	sp,sp,32
	jr	ra
	.size	main, .-main
	.globl	ct_out
	.section	.rodata
	.align	4
	.set	.LANCHOR0,. + 0
	.set	.LANCHOR1,. + 4096
	.type	d0, @object
	.size	d0, 64
d0:
	.word	-1911276350
	.word	1989451856
	.word	170737951
	.word	-1266224242
	.word	1382583252
	.word	-1747027037
	.word	-1234637034
	.word	48360724
	.word	-2143192596
	.word	907288236
	.word	-655658239
	.word	-1122659964
	.word	-1041118477
	.word	389561051
	.word	2102438248
	.word	-294959094
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-1535937773
	.word	1994315707
	.word	1123264107
	.word	-1814727643
	.word	1415327002
	.word	455627410
	.word	-454502519
	.word	-1359124302
	.word	-1233006004
	.word	500733242
	.word	109202621
	.word	-1949164023
	.word	273579427
	.word	1383425374
	.word	-1404176853
	.word	-1591298174
	.type	d2, @object
	.size	d2, 64
d2:
	.word	1298865372
	.word	-278102368
	.word	478612122
	.word	-783177914
	.word	-465861253
	.word	1526635276
	.word	-1077233218
	.word	676628976
	.word	1771341241
	.word	11343101
	.word	1392988634
	.word	-294338817
	.word	-1617771288
	.word	1947043860
	.word	1538913659
	.word	1980449599
	.type	d3, @object
	.size	d3, 64
d3:
	.word	-1971689623
	.word	249084314
	.word	-450256822
	.word	283155726
	.word	-1067300270
	.word	681597992
	.word	-1240465199
	.word	-931987752
	.word	-1000312711
	.word	300084711
	.word	1564115212
	.word	-1069737027
	.word	1071336853
	.word	-447874665
	.word	1270600102
	.word	-802934335
	.type	d4, @object
	.size	d4, 64
d4:
	.word	351643723
	.word	256111818
	.word	231868300
	.word	934192315
	.word	-135411549
	.word	237341514
	.word	-1104153939
	.word	-1897763680
	.word	1799012665
	.word	1093530065
	.word	-59826432
	.word	-732080277
	.word	-1053946531
	.word	1419639065
	.word	76866006
	.word	283691384
	.type	d5, @object
	.size	d5, 64
d5:
	.word	2013746853
	.word	-1450213143
	.word	-1643600724
	.word	1262607774
	.word	172324769
	.word	266035182
	.word	-1040111836
	.word	143639624
	.word	264175443
	.word	-1689266529
	.word	-1631993896
	.word	-385972850
	.word	-189513454
	.word	-234762884
	.word	-1624518980
	.word	-150565833
	.type	d6, @object
	.size	d6, 64
d6:
	.word	1997155930
	.word	697402591
	.word	-1576808296
	.word	-1488735463
	.word	-2006679294
	.word	1275487378
	.word	463172964
	.word	-499971950
	.word	-131812221
	.word	808531292
	.word	-134662004
	.word	263545890
	.word	-177367586
	.word	-1810208577
	.word	-1574493288
	.word	1675490236
	.type	d7, @object
	.size	d7, 64
d7:
	.word	1449049099
	.word	-150842122
	.word	1835138293
	.word	-1890097192
	.word	-46098130
	.word	-59464733
	.word	-1813071851
	.word	-1623676005
	.word	1583899150
	.word	-1058455741
	.word	1161975113
	.word	1151368999
	.word	-583262088
	.word	-1030786041
	.word	-2081942817
	.word	137227981
	.type	d8, @object
	.size	d8, 64
d8:
	.word	1167127794
	.word	407999012
	.word	805053
	.word	437812011
	.word	1580821197
	.word	-1443906549
	.word	-1456940469
	.word	-1805592658
	.word	1402205333
	.word	-966348864
	.word	1840288699
	.word	-1435494814
	.word	1405077500
	.word	-1085705682
	.word	-1560521715
	.word	-1266716283
	.type	d9, @object
	.size	d9, 64
d9:
	.word	-1117495304
	.word	1840949240
	.word	1456374157
	.word	-382651808
	.word	1400670385
	.word	-778316440
	.word	1221002125
	.word	625179836
	.word	267898894
	.word	1351190669
	.word	-1243876479
	.word	-1057477159
	.word	1366728408
	.word	583673
	.word	1910931668
	.word	96866190
	.type	d10, @object
	.size	d10, 64
d10:
	.word	286748346
	.word	-1092863629
	.word	-605745356
	.word	-756377445
	.word	29120753
	.word	-595666683
	.word	-262196050
	.word	-1670281431
	.word	1358739527
	.word	-2097907844
	.word	337779716
	.word	1449284201
	.word	946633503
	.word	2125962832
	.word	-470931301
	.word	66045294
	.type	d11, @object
	.size	d11, 64
d11:
	.word	-497511241
	.word	795411034
	.word	1067335879
	.word	1600093144
	.word	2101201382
	.word	-2036447945
	.word	1313603410
	.word	-565726800
	.word	1671637220
	.word	-208660159
	.word	-397554225
	.word	1969490455
	.word	1671527954
	.word	-284864390
	.word	-952068086
	.word	1511761991
	.type	d12, @object
	.size	d12, 64
d12:
	.word	1977505056
	.word	250345316
	.word	-1340172980
	.word	-1315027072
	.word	-1440417437
	.word	1187386826
	.word	189844380
	.word	420915813
	.word	-640701063
	.word	988430861
	.word	1219797330
	.word	1827698194
	.word	1268234218
	.word	75441157
	.word	-807541356
	.word	-983736418
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-300704043
	.word	-1567078377
	.word	744914932
	.word	-314191096
	.word	778659379
	.word	1222473716
	.word	-720228207
	.word	-709974615
	.word	-1496734348
	.word	-1268802962
	.word	1254234207
	.word	1535137195
	.word	-286380257
	.word	-906223731
	.word	1363558719
	.word	-1372144315
	.type	d14, @object
	.size	d14, 64
d14:
	.word	1026249414
	.word	-1766680302
	.word	-1081317651
	.word	-1709725697
	.word	790384213
	.word	-393849561
	.word	-1909725925
	.word	1933958979
	.word	-272542525
	.word	-914111520
	.word	2142580382
	.word	-851560105
	.word	-1006375744
	.word	-2096190169
	.word	1819470658
	.word	-1629626124
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-1590771379
	.word	636690547
	.word	1561696435
	.word	-1041523174
	.word	16365853
	.word	767997515
	.word	308407762
	.word	-540549836
	.word	-315986858
	.word	1660695895
	.word	-827523750
	.word	156361448
	.word	1290326781
	.word	1959469417
	.word	1622470422
	.word	1464105129
	.type	d16, @object
	.size	d16, 64
d16:
	.word	1442605396
	.word	-786030402
	.word	1790633529
	.word	-273723272
	.word	2030029534
	.word	725924766
	.word	-2010854164
	.word	-1389118471
	.word	9421158
	.word	-1468436549
	.word	729012982
	.word	-1321751353
	.word	1785535525
	.word	155151061
	.word	-1370208767
	.word	1926651982
	.type	d17, @object
	.size	d17, 64
d17:
	.word	1409640003
	.word	1841356067
	.word	1990496224
	.word	-1559833280
	.word	-1601690252
	.word	-661825774
	.word	357691334
	.word	2104954377
	.word	2017166820
	.word	768553066
	.word	-1201600372
	.word	-2068781752
	.word	-1596444742
	.word	-624384463
	.word	-846275721
	.word	302759045
	.type	d18, @object
	.size	d18, 64
d18:
	.word	-291064087
	.word	2046461735
	.word	-1301101706
	.word	-1764737778
	.word	-823854182
	.word	-453165812
	.word	-77891643
	.word	-597886031
	.word	1918628152
	.word	44977987
	.word	848767487
	.word	1699352224
	.word	1614193879
	.word	-2056323901
	.word	-351122327
	.word	2036631076
	.type	d19, @object
	.size	d19, 64
d19:
	.word	-749239898
	.word	84908828
	.word	1352461181
	.word	963633390
	.word	-1744684822
	.word	1372104540
	.word	142194780
	.word	-1134276942
	.word	-1234211776
	.word	-614335397
	.word	1854973406
	.word	-486572969
	.word	714865744
	.word	2033245379
	.word	-1231965886
	.word	-2027143451
	.type	d20, @object
	.size	d20, 64
d20:
	.word	-887368705
	.word	2010514634
	.word	1037085506
	.word	113997713
	.word	-442756814
	.word	999972738
	.word	1190801028
	.word	-1325755645
	.word	-1615150557
	.word	-1011473209
	.word	-281072715
	.word	-1125912105
	.word	-1974880729
	.word	-1988893375
	.word	-227807451
	.word	-2022214705
	.type	d21, @object
	.size	d21, 64
d21:
	.word	242064810
	.word	1092819811
	.word	-2132542170
	.word	-170382299
	.word	-788458177
	.word	1865880460
	.word	13001557
	.word	-1676178060
	.word	-1821815989
	.word	-592170388
	.word	-1455987642
	.word	1989003747
	.word	332011499
	.word	1925410491
	.word	164107192
	.word	-1902148259
	.type	d22, @object
	.size	d22, 64
d22:
	.word	423179031
	.word	-1175181992
	.word	-1706445823
	.word	-815278014
	.word	-1401368167
	.word	1617290631
	.word	1022615007
	.word	2099238227
	.word	1370908670
	.word	-1019966246
	.word	-1714192573
	.word	1896859583
	.word	-1617323259
	.word	-1623621171
	.word	1309488725
	.word	296988555
	.type	d23, @object
	.size	d23, 64
d23:
	.word	1233133410
	.word	-1107036227
	.word	-2042761709
	.word	316568822
	.word	-1048585752
	.word	2069762811
	.word	-338724214
	.word	1772967962
	.word	1360095267
	.word	1592163888
	.word	-107043784
	.word	1169001627
	.word	1268511166
	.word	638171434
	.word	-2208694
	.word	518767688
	.type	d24, @object
	.size	d24, 64
d24:
	.word	221869490
	.word	779912354
	.word	-1282197603
	.word	-1308108773
	.word	-1664302782
	.word	-537707881
	.word	86947581
	.word	-315353044
	.word	-1264746409
	.word	1000731381
	.word	-1952087531
	.word	659888618
	.word	1612183891
	.word	1966867616
	.word	-1535862630
	.word	853931043
	.type	d25, @object
	.size	d25, 64
d25:
	.word	94236326
	.word	-1671416035
	.word	-780423725
	.word	1348492862
	.word	2024675072
	.word	-1502590909
	.word	-421795390
	.word	-751105523
	.word	-276840397
	.word	877578816
	.word	-2001400071
	.word	-1847158444
	.word	-1850758269
	.word	1407373137
	.word	1937692369
	.word	-1163330519
	.type	d26, @object
	.size	d26, 64
d26:
	.word	-801353525
	.word	398903025
	.word	1679214599
	.word	392292065
	.word	543445846
	.word	1510152180
	.word	-508306949
	.word	-1787349466
	.word	-1874697784
	.word	1200338593
	.word	2023350173
	.word	525076274
	.word	-1526035694
	.word	-617344979
	.word	-2131275370
	.word	1332298125
	.type	d27, @object
	.size	d27, 64
d27:
	.word	242786487
	.word	553913030
	.word	287131244
	.word	-534806402
	.word	607634655
	.word	-1543479669
	.word	-771465991
	.word	959961985
	.word	-93265971
	.word	-415043085
	.word	1590333763
	.word	-1669967942
	.word	-737699030
	.word	-1159998737
	.word	46249008
	.word	334632438
	.type	d28, @object
	.size	d28, 64
d28:
	.word	1920522820
	.word	355763468
	.word	-779157331
	.word	-2027762850
	.word	316103514
	.word	-1650514270
	.word	-473210312
	.word	1458104294
	.word	-1261797070
	.word	1637518164
	.word	1203968147
	.word	463922771
	.word	-737502459
	.word	-2082845723
	.word	-583771316
	.word	-1036616489
	.type	d29, @object
	.size	d29, 64
d29:
	.word	1884664535
	.word	-1402035166
	.word	1410186464
	.word	-948094823
	.word	-2024732083
	.word	1540629909
	.word	-431853458
	.word	-460262747
	.word	-464710024
	.word	312715879
	.word	-2119895546
	.word	1635919057
	.word	13646232
	.word	-1500592280
	.word	-1024270315
	.word	-302460156
	.type	d30, @object
	.size	d30, 64
d30:
	.word	970483540
	.word	378322578
	.word	1341833802
	.word	436205980
	.word	-827218787
	.word	-180913492
	.word	1088374298
	.word	-1728199507
	.word	-687047797
	.word	-818893553
	.word	-636582526
	.word	-879182334
	.word	1280251137
	.word	2070561972
	.word	-490812197
	.word	-2079374371
	.type	d31, @object
	.size	d31, 64
d31:
	.word	-1781072597
	.word	-475488014
	.word	1494959184
	.word	-115590343
	.word	-961567975
	.word	1404384432
	.word	-64428696
	.word	-2072705176
	.word	1378395670
	.word	-413921895
	.word	-72120713
	.word	-2000760188
	.word	-496839873
	.word	-2141216510
	.word	99179651
	.word	1662196473
	.type	d32, @object
	.size	d32, 64
d32:
	.word	928740980
	.word	1715151321
	.word	1475285487
	.word	1833155185
	.word	-1063968723
	.word	-59313507
	.word	-48893123
	.word	-1897409469
	.word	1293233019
	.word	1168240976
	.word	1436903444
	.word	-732270879
	.word	261572200
	.word	-31738980
	.word	773685136
	.word	557752882
	.type	d33, @object
	.size	d33, 64
d33:
	.word	-749906705
	.word	-1869957747
	.word	-1938052324
	.word	-867760787
	.word	-1562863170
	.word	1589226248
	.word	1852945894
	.word	-38244082
	.word	-1509422010
	.word	-2132066890
	.word	220768048
	.word	-2073335230
	.word	488536900
	.word	-169216273
	.word	1414431241
	.word	1630787638
	.type	d34, @object
	.size	d34, 64
d34:
	.word	-2041751452
	.word	-2048875707
	.word	-33397275
	.word	-671703474
	.word	21162357
	.word	-77610644
	.word	260022720
	.word	-1304947332
	.word	-934830406
	.word	224656049
	.word	-1342452191
	.word	620696503
	.word	267384547
	.word	1074696112
	.word	97605676
	.word	-956234779
	.type	d35, @object
	.size	d35, 64
d35:
	.word	1203311788
	.word	-619913871
	.word	121488654
	.word	1978333706
	.word	-1500354991
	.word	1885858649
	.word	-1699358826
	.word	813491754
	.word	1105159769
	.word	-360817904
	.word	1416876075
	.word	1521011037
	.word	-1207705960
	.word	731213756
	.word	-142725263
	.word	-322521865
	.type	ct_src, @object
	.size	ct_src, 2048
ct_src:
	.word	-589516527
	.word	267445678
	.word	-1602931225
	.word	-1007887420
	.word	-824752262
	.word	2147005234
	.word	89117319
	.word	-917094304
	.word	-859431365
	.word	442063098
	.word	1473857947
	.word	2114009771
	.word	1574759082
	.word	1468679692
	.word	1117321811
	.word	674445855
	.word	683711996
	.word	-525844334
	.word	32106556
	.word	-1718755538
	.word	1777707148
	.word	-1666918904
	.word	-1723800904
	.word	1772421282
	.word	556624303
	.word	1331945718
	.word	-1044543606
	.word	-1214032305
	.word	1867439750
	.word	-2068480747
	.word	108704462
	.word	39862187
	.word	298663935
	.word	910890962
	.word	-1110696094
	.word	-793093332
	.word	-588543755
	.word	-238451761
	.word	1471412025
	.word	1350303067
	.word	840049141
	.word	1114989441
	.word	-1475516195
	.word	-157693781
	.word	-1633929866
	.word	1917907745
	.word	1034785508
	.word	-164816898
	.word	-647041004
	.word	-2007823199
	.word	1862060305
	.word	-866759051
	.word	2141093093
	.word	-858120844
	.word	2062299192
	.word	-1307701736
	.word	-1107202487
	.word	-80059690
	.word	1846805851
	.word	1755816339
	.word	-1325401226
	.word	-206429221
	.word	949582704
	.word	-279774149
	.word	1657097987
	.word	2038387691
	.word	-1027523377
	.word	-1480727673
	.word	-429899556
	.word	-527837110
	.word	-1239776408
	.word	69199484
	.word	-1075684855
	.word	2051521797
	.word	552920710
	.word	-1310034841
	.word	-1793903351
	.word	-1868419812
	.word	-723493218
	.word	-144758792
	.word	1311444156
	.word	-324237541
	.word	1418603757
	.word	1174370979
	.word	-1372999314
	.word	1629831663
	.word	1369037468
	.word	2076912909
	.word	128146320
	.word	1594456737
	.word	1102515437
	.word	-1539534393
	.word	-259472787
	.word	1103223605
	.word	-1693549946
	.word	-32477390
	.word	1076915348
	.word	-1709713886
	.word	-1361831457
	.word	228411622
	.word	-1041470663
	.word	-445941635
	.word	352375496
	.word	142011752
	.word	-2064270082
	.word	-782954875
	.word	1940992747
	.word	-211848353
	.word	-533491531
	.word	-2142300774
	.word	1146661869
	.word	155227128
	.word	919622112
	.word	1136258946
	.word	-473669844
	.word	494258952
	.word	-576736612
	.word	-320657162
	.word	701997763
	.word	-816563799
	.word	467993811
	.word	-1905540666
	.word	-330484200
	.word	1768159335
	.word	1297692428
	.word	-403190354
	.word	530755268
	.word	-1442534209
	.word	1818273920
	.word	828133603
	.word	-312027731
	.word	-7625297
	.word	-1865734164
	.word	954221414
	.word	1572235703
	.word	2052585248
	.word	1855722917
	.word	1279546777
	.word	1773619034
	.word	268165255
	.word	1091771766
	.word	872325224
	.word	-554657871
	.word	359150404
	.word	1415377926
	.word	1246421443
	.word	-703992419
	.word	822383353
	.word	595349876
	.word	1434037354
	.word	-1834767040
	.word	-1564752942
	.word	2089018803
	.word	-88844991
	.word	-1799623811
	.word	-1338531071
	.word	665257558
	.word	-281340788
	.word	-1195084749
	.word	1707366671
	.word	-383814104
	.word	-2103100030
	.word	646217900
	.word	1119623764
	.word	1775966235
	.word	-976542330
	.word	-1592915277
	.word	1476547017
	.word	2062791059
	.word	-949141489
	.word	-2098838495
	.word	1173419598
	.word	-507326359
	.word	-1513920938
	.word	87051726
	.word	-243107138
	.word	-278475645
	.word	1926367164
	.word	957492070
	.word	1334830374
	.word	1506072314
	.word	1913764069
	.word	1551916470
	.word	2101943381
	.word	195815556
	.word	474227786
	.word	588113759
	.word	2054155020
	.word	2026005545
	.word	1603636854
	.word	1727390139
	.word	1135414235
	.word	461350792
	.word	2064147929
	.word	-184744971
	.word	-1636616001
	.word	1650836794
	.word	-163629618
	.word	800091116
	.word	-1139225314
	.word	1419257745
	.word	-357678547
	.word	-985192417
	.word	1067347653
	.word	-973925932
	.word	-1944717341
	.word	1386141781
	.word	1887209905
	.word	125851330
	.word	-934071923
	.word	-1407778153
	.word	-1011295378
	.word	1124638773
	.word	1987164865
	.word	-1273034882
	.word	1630684089
	.word	-528866605
	.word	-1338551631
	.word	2005211427
	.word	-1804073514
	.word	-155379721
	.word	1511337039
	.word	-1774442045
	.word	-282181447
	.word	-81740940
	.word	-1007476756
	.word	-883554272
	.word	272620087
	.word	1587752375
	.word	-1550159371
	.word	-965581481
	.word	-154494239
	.word	708090130
	.word	143986554
	.word	165444027
	.word	1611777720
	.word	518755346
	.word	957503108
	.word	-707581758
	.word	243523256
	.word	514534704
	.word	596677279
	.word	-1006091518
	.word	-729056357
	.word	1586618797
	.word	1189412694
	.word	1397767559
	.word	1778191970
	.word	330021317
	.word	-669671741
	.word	1976169549
	.word	-1802013786
	.word	-2866834
	.word	1572923525
	.word	171347749
	.word	2046166061
	.word	1422882760
	.word	-1658118364
	.word	933375076
	.word	-147817773
	.word	936611623
	.word	-2074203436
	.word	-996904942
	.word	1164726384
	.word	562973774
	.word	-540154720
	.word	1940020483
	.word	-1276468337
	.word	1533151583
	.word	-1954370034
	.word	1626963091
	.word	2009200727
	.word	2136939818
	.word	1107743388
	.word	-947657390
	.word	-1738806263
	.word	279304675
	.word	1546036465
	.word	-715456998
	.word	-1273362136
	.word	1812591855
	.word	-247483639
	.word	659669279
	.word	26422116
	.word	-1290603304
	.word	1607862984
	.word	1845393849
	.word	1360759466
	.word	2065276795
	.word	-634596621
	.word	-1317294586
	.word	-1752701373
	.word	-1386215611
	.word	737624889
	.word	-1732156580
	.word	-1964793393
	.word	-148666596
	.word	1155225423
	.word	-726109944
	.word	-1948097152
	.word	90159637
	.word	-2053915521
	.word	-1139939973
	.word	-1735999566
	.word	1095557683
	.word	418964416
	.word	1753576967
	.word	-591615063
	.word	1829840792
	.word	1952198823
	.word	73574773
	.word	559639607
	.word	-544160684
	.word	36553567
	.word	-173340305
	.word	-887910048
	.word	865685681
	.word	-1204318142
	.word	-1238597978
	.word	-908457219
	.word	398832449
	.word	2021573226
	.word	739254622
	.word	-820909293
	.word	67113808
	.word	1292814615
	.word	500065086
	.word	521381383
	.word	-722811038
	.word	-1453477390
	.word	-1995429830
	.word	1240067726
	.word	-1836380832
	.word	-168665640
	.word	-1705674376
	.word	14599987
	.word	-1751783637
	.word	1976729655
	.word	2033131412
	.word	-184452147
	.word	1184761472
	.word	-406041149
	.word	1118358076
	.word	-1413927538
	.word	778358038
	.word	-1752456849
	.word	1163131520
	.word	1808662160
	.word	1258751058
	.word	-2049663621
	.word	1137624115
	.word	-1028889191
	.word	1522715670
	.word	1183086061
	.word	-651605994
	.word	-104578128
	.word	-272122896
	.word	68589097
	.word	-738861103
	.word	87643379
	.word	-1709768109
	.word	-1032804692
	.word	602400224
	.word	1119667195
	.word	1028362906
	.word	1488657845
	.word	1372392724
	.word	1813088573
	.word	-293916042
	.word	-346486217
	.word	-382031782
	.word	1767222221
	.word	1504492264
	.word	-237331864
	.word	668888584
	.word	-1557296476
	.word	-1190800716
	.word	230694380
	.word	-1727339377
	.word	17495850
	.word	905623356
	.word	-844200187
	.word	-2049698066
	.word	-137409252
	.word	-558850067
	.word	-398133110
	.word	-847163143
	.word	-731774526
	.word	-877820671
	.word	-385158655
	.word	1897097324
	.word	453855510
	.word	-1592206080
	.word	-1965577106
	.word	373383724
	.word	237443990
	.word	-1571988478
	.word	-381345491
	.word	-153521228
	.word	-1653666336
	.word	72498167
	.word	-1104135203
	.word	-2124537789
	.word	-121063802
	.word	-996545674
	.word	-1721768459
	.word	-1684968542
	.word	-1416805914
	.word	492389111
	.word	-1483752470
	.word	441188165
	.word	-1581616181
	.word	928832503
	.word	2112023218
	.word	-1679927452
	.word	-1175852254
	.word	-1821292288
	.word	-741045201
	.word	2118636437
	.word	1007138796
	.word	-548873761
	.word	659328252
	.word	-776918905
	.word	554017228
	.word	-1334180086
	.word	1013754717
	.word	1884264718
	.word	1712177953
	.word	-281194790
	.word	-70528141
	.word	742951884
	.word	-1076487805
	.word	1737465832
	.word	1201086229
	.word	2027887379
	.word	-1111069082
	.word	-640407199
	.word	-129514459
	.word	913690772
	.word	-1927171280
	.word	278529257
	.word	-717126321
	.word	-1794991883
	.word	1223108334
	.word	-1483180546
	.word	-1735272767
	.word	-605331223
	.word	-648779480
	.word	-755635811
	.word	1947943481
	.word	-1419586749
	.word	-1313590951
	.word	776559363
	.word	90722919
	.word	1753315086
	.word	-609771848
	.word	1656079544
	.word	577380293
	.word	1420721149
	.word	285866844
	.word	31523508
	.word	-690518265
	.word	683764998
	.word	1273853350
	.word	1333006960
	.word	406927501
	.word	-1991759819
	.word	-1070102791
	.word	-912455753
	.word	-250234749
	.word	2059157655
	.word	1218460147
	.word	-823965479
	.word	-253704687
	.word	-997600381
	.word	-1851524052
	.word	-430010364
	.word	892977736
	.word	1365216750
	.word	433171096
	.word	-1114525455
	.word	2061305870
	.word	-531830891
	.word	1842332493
	.word	-19990554
	.word	-2097056325
	.word	1284239829
	.word	196140535
	.word	81732350
	.word	952887958
	.word	293289510
	.word	136774904
	.word	1835757535
	.word	784424818
	.word	-550665338
	.word	-1308268379
	.word	-1511932928
	.word	941468413
	.word	1539485118
	.word	-1894123104
	.word	2040402052
	.word	818609365
	.word	1155272845
	.word	2052065014
	.word	159403134
	.word	955651412
	.word	-1348581464
	.word	821459335
	.word	2085204720
	.word	1347631719
	.word	-335923801
	.word	26103630
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 6148
ct_out:
	.zero	6148
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
