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
	msettilemi 4
# 0 "" 2
# 142 "test.c" 1
	msettileni 2
# 0 "" 2
# 144 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	lui	s3,%hi(ct_src)
	addi	s3,s3,%lo(ct_src)
	addi	s5,s3,256
	mv	t0,s5
	li	t1,16
 #APP
# 146 "test.c" 1
	mlae32 tr0, (t0), t1  # mlae32 tr0, (t0), t1 - base +0x100, stride 16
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
	msettilemi 4
# 0 "" 2
# 158 "test.c" 1
	msettileni 2
# 0 "" 2
# 160 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	li	t1,32
	addi	t0,s3,512
 #APP
# 162 "test.c" 1
	mlae32 tr0, (t0), t1  # mlae32 tr0, (t0), t1 - base +0x200, stride 32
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
	msettilemi 3
# 0 "" 2
# 174 "test.c" 1
	msettileni 2
# 0 "" 2
# 176 "test.c" 1
	msettileki 3
# 0 "" 2
 #NO_APP
	li	t1,24
	addi	t0,s3,832
 #APP
# 178 "test.c" 1
	mlae32 tr0, (t0), t1  # mlae32 tr0, (t0), t1 - base +0x340, stride 24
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
	msettilemi 4
# 0 "" 2
# 190 "test.c" 1
	msettileni 2
# 0 "" 2
# 192 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t1,16
	addi	t0,s3,1024
 #APP
# 194 "test.c" 1
	mlae32 tr0, (t0), t1  # mlae32 tr0, (t0), t1 - base +0x400, stride 16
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
	msettileni 2
# 0 "" 2
# 208 "test.c" 1
	msettileki 2
# 0 "" 2
 #NO_APP
	li	t1,16
	addi	t0,s3,1152
 #APP
# 210 "test.c" 1
	mlae32 tr0, (t0), t1  # mlae32 tr0, (t0), t1 - base +0x480, stride 16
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
	msettilemi 4
# 0 "" 2
# 222 "test.c" 1
	msettileni 2
# 0 "" 2
# 224 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	addi	t0,s3,1280
 #APP
# 226 "test.c" 1
	mlae32 tr0, (t0), t1  # mlae32 tr0, (t0), t1 - base +0x500, stride 0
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
	msettilemi 4
# 0 "" 2
# 238 "test.c" 1
	msettileni 2
# 0 "" 2
# 240 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	li	t1,16
	addi	t0,s3,1984
 #APP
# 242 "test.c" 1
	mlae32 tr0, (t0), t1  # mlae32 tr0, (t0), t1 - base +0x7C0, stride 16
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
	msettilemi 0
# 0 "" 2
# 254 "test.c" 1
	msettileni 2
# 0 "" 2
# 256 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	li	t1,16
	mv	t0,s5
 #APP
# 258 "test.c" 1
	mlae32 tr0, (t0), t1  # mlae32 tr0, (t0), t1 - base +0x100, stride 16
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
	msettilemi 4
# 0 "" 2
# 270 "test.c" 1
	msettileni 2
# 0 "" 2
# 272 "test.c" 1
	msettileki 0
# 0 "" 2
 #NO_APP
	li	t1,16
	mv	t0,s5
 #APP
# 274 "test.c" 1
	mlae32 tr0, (t0), t1  # mlae32 tr0, (t0), t1 - base +0x100, stride 16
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
	msettilemi 9
# 0 "" 2
# 286 "test.c" 1
	msettileni 2
# 0 "" 2
# 288 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	li	t1,16
	addi	t0,s3,1536
 #APP
# 290 "test.c" 1
	mlae32 tr0, (t0), t1  # mlae32 tr0, (t0), t1 - base +0x600, stride 16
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
	msettilemi 4
# 0 "" 2
# 302 "test.c" 1
	msettileni 2
# 0 "" 2
# 304 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	li	t1,20
	addi	t0,s3,1792
 #APP
# 306 "test.c" 1
	mlae32 tr3, (t0), t1  # mlae32 tr3, (t0), t1 - base +0x700, stride 20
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
	msettilemi 4
# 0 "" 2
# 318 "test.c" 1
	msettileni 2
# 0 "" 2
# 320 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	li	t1,16
	mv	t0,s5
 #APP
# 322 "test.c" 1
	.word 0x0462842b  # mlae32 tr0, (t0), t1 [d_size=1] - base +0x100, stride 16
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
	.word	-1294326582
	.word	-1355572903
	.word	-1958693540
	.word	-198510030
	.word	1659622847
	.word	490365368
	.word	-123210096
	.word	-839399545
	.word	795232430
	.word	-1625132505
	.word	2122228220
	.word	396203809
	.word	551823820
	.word	240951332
	.word	-1772028983
	.word	-670661755
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-1433194326
	.word	-1232399179
	.word	-58342567
	.word	1367848857
	.word	-1104367277
	.word	-146334792
	.word	-1252977893
	.word	-116266325
	.word	1599656948
	.word	-1840476514
	.word	-62232240
	.word	931048717
	.word	-199817535
	.word	1253240779
	.word	2006963513
	.word	-1844164952
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-745335578
	.word	1049642676
	.word	-1385171875
	.word	1359128172
	.word	-1496518262
	.word	-213295978
	.word	-2039014803
	.word	526823968
	.word	516133898
	.word	473526084
	.word	341453632
	.word	-2011221658
	.word	-2103863317
	.word	-1078476384
	.word	-1688268300
	.word	-2018664972
	.type	d3, @object
	.size	d3, 64
d3:
	.word	-2143830507
	.word	-1747949223
	.word	1167656813
	.word	1416666032
	.word	-1993060664
	.word	676097514
	.word	-691321567
	.word	-576190868
	.word	1293391949
	.word	1700645684
	.word	447688205
	.word	2112192001
	.word	-757579252
	.word	1437800382
	.word	-575712570
	.word	1626741765
	.type	d4, @object
	.size	d4, 64
d4:
	.word	517512577
	.word	-834799473
	.word	954642145
	.word	1804727798
	.word	1568932748
	.word	586225743
	.word	904105242
	.word	-1276991584
	.word	893963055
	.word	2016125573
	.word	-850731565
	.word	-27782502
	.word	1634967862
	.word	1703162675
	.word	-174298340
	.word	1052326920
	.type	d5, @object
	.size	d5, 64
d5:
	.word	1205870346
	.word	1579404181
	.word	901930098
	.word	-215892750
	.word	-892554141
	.word	-289754005
	.word	-342164284
	.word	-758052793
	.word	-1257051428
	.word	-885133748
	.word	2145461109
	.word	-338080836
	.word	-1602045904
	.word	1572296292
	.word	164717304
	.word	1463659322
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-2114326322
	.word	-1364797125
	.word	-1699620467
	.word	-217615414
	.word	536680945
	.word	82014665
	.word	1253444282
	.word	124217725
	.word	1199000989
	.word	1407438766
	.word	1371991823
	.word	-1437925341
	.word	-1227272321
	.word	-1582626742
	.word	-1915967968
	.word	-1807635923
	.type	d7, @object
	.size	d7, 64
d7:
	.word	1581017624
	.word	1045515636
	.word	-1322828634
	.word	340801193
	.word	-830864240
	.word	-351799748
	.word	-721800820
	.word	2760300
	.word	912297702
	.word	-1038721818
	.word	865527885
	.word	-612148347
	.word	1825390886
	.word	346543068
	.word	1671367478
	.word	-1037116559
	.type	d8, @object
	.size	d8, 64
d8:
	.word	174016565
	.word	827750428
	.word	1394778313
	.word	-1782890961
	.word	-802516741
	.word	1688325870
	.word	947699221
	.word	-2131575148
	.word	1357753936
	.word	1719476494
	.word	495829278
	.word	581232597
	.word	-981805014
	.word	-1521218995
	.word	871457953
	.word	-1761685468
	.type	d9, @object
	.size	d9, 64
d9:
	.word	-98818686
	.word	710559027
	.word	-949495626
	.word	478626313
	.word	-420420944
	.word	-45254249
	.word	-1680803831
	.word	331170046
	.word	349231695
	.word	-1152423129
	.word	1171575000
	.word	1387201742
	.word	-618817773
	.word	-374170549
	.word	-955889294
	.word	-2033435339
	.type	d10, @object
	.size	d10, 64
d10:
	.word	-54426934
	.word	-392902919
	.word	760844714
	.word	-775785181
	.word	-1373118750
	.word	-1703183251
	.word	-1003235453
	.word	-239769520
	.word	2016950035
	.word	1056063193
	.word	-1437569809
	.word	1463300961
	.word	-481851887
	.word	-180900903
	.word	-457695859
	.word	-1957440699
	.type	d11, @object
	.size	d11, 64
d11:
	.word	-1706329696
	.word	245338303
	.word	2043284056
	.word	-803520136
	.word	692008742
	.word	965745372
	.word	-1554675590
	.word	-1990412806
	.word	498753468
	.word	-411743193
	.word	-1558656794
	.word	-1752656456
	.word	-757863297
	.word	1813067310
	.word	-1945071796
	.word	690309103
	.type	d12, @object
	.size	d12, 64
d12:
	.word	681601742
	.word	165034137
	.word	999478184
	.word	-35815469
	.word	-345320420
	.word	-1681182932
	.word	-1279294260
	.word	971485110
	.word	224738151
	.word	-10083014
	.word	773272394
	.word	210890463
	.word	917915770
	.word	-161217204
	.word	-1479775771
	.word	-417573468
	.type	d13, @object
	.size	d13, 64
d13:
	.word	764375488
	.word	1263668323
	.word	526575143
	.word	-346124565
	.word	2050858279
	.word	-1221779582
	.word	223714140
	.word	2013620082
	.word	-1588604760
	.word	-1048053545
	.word	-266746388
	.word	-1727704922
	.word	1037469875
	.word	1912305713
	.word	2024261103
	.word	-1531048777
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-455122308
	.word	1339233143
	.word	34203963
	.word	-1594086604
	.word	-1762052975
	.word	1344443254
	.word	-111578625
	.word	1419343983
	.word	879745218
	.word	1679740868
	.word	693650140
	.word	-76115882
	.word	-1700975717
	.word	83159586
	.word	154432089
	.word	1562783483
	.type	d15, @object
	.size	d15, 64
d15:
	.word	211160003
	.word	-1543123382
	.word	1425363575
	.word	-620325385
	.word	-1974271248
	.word	-2112809386
	.word	-589777264
	.word	-1473748555
	.word	-1864792125
	.word	-1345169178
	.word	742162569
	.word	-431872598
	.word	-1289825539
	.word	-1323406797
	.word	-1779960592
	.word	1809806990
	.type	d16, @object
	.size	d16, 64
d16:
	.word	955841474
	.word	1176270553
	.word	837241567
	.word	-856913666
	.word	795348166
	.word	-29953568
	.word	-608841574
	.word	351590456
	.word	1982238175
	.word	-666364149
	.word	1930815526
	.word	2012576276
	.word	-2034758256
	.word	-291910819
	.word	-150867597
	.word	1169248547
	.type	d17, @object
	.size	d17, 64
d17:
	.word	1141361793
	.word	1755034694
	.word	46681901
	.word	702356350
	.word	-1818195460
	.word	227084054
	.word	500598191
	.word	1398974674
	.word	1811070445
	.word	1022025827
	.word	65337210
	.word	-1406705052
	.word	-1582265187
	.word	1341547819
	.word	-1757287039
	.word	-871985802
	.type	d18, @object
	.size	d18, 64
d18:
	.word	-1082530090
	.word	161900328
	.word	-1732200256
	.word	1344829776
	.word	-292418183
	.word	1372006255
	.word	2097952356
	.word	689444778
	.word	1370741196
	.word	7982088
	.word	1384969805
	.word	-1683171307
	.word	-1117932935
	.word	-966506976
	.word	20361443
	.word	1924074556
	.type	d19, @object
	.size	d19, 64
d19:
	.word	1445214711
	.word	1405189616
	.word	553541495
	.word	-431950838
	.word	1370647254
	.word	-176753508
	.word	246530651
	.word	1292372205
	.word	894654680
	.word	1640529865
	.word	-1635723913
	.word	-1956592443
	.word	1739777555
	.word	-276801404
	.word	1449832202
	.word	1027055157
	.type	d20, @object
	.size	d20, 64
d20:
	.word	-590002404
	.word	867446632
	.word	-1641462464
	.word	1797174299
	.word	558374896
	.word	-989844102
	.word	310554346
	.word	1581057379
	.word	-76541781
	.word	-732092325
	.word	-2068913134
	.word	142329269
	.word	-1727323620
	.word	-410774378
	.word	412541501
	.word	-776875542
	.type	d21, @object
	.size	d21, 64
d21:
	.word	1421196682
	.word	2100940455
	.word	-508407947
	.word	152219465
	.word	-1612179083
	.word	2041389600
	.word	1587468823
	.word	1372749299
	.word	-980981394
	.word	775126384
	.word	1811945773
	.word	1998898282
	.word	-1117128516
	.word	1823800438
	.word	-1703496285
	.word	999080479
	.type	d22, @object
	.size	d22, 64
d22:
	.word	617646512
	.word	147408039
	.word	1414767753
	.word	1054863699
	.word	-958732063
	.word	1303231387
	.word	-475941520
	.word	-831112942
	.word	-1642542722
	.word	166375719
	.word	-1959589923
	.word	-1711265233
	.word	565368357
	.word	740097707
	.word	1263667795
	.word	472404231
	.type	d23, @object
	.size	d23, 64
d23:
	.word	1767444082
	.word	-70568790
	.word	-1609037007
	.word	564577220
	.word	1021398950
	.word	1003420335
	.word	-109837562
	.word	-459613072
	.word	-350488082
	.word	-689428786
	.word	651671103
	.word	902441156
	.word	272352608
	.word	-846162736
	.word	93249798
	.word	1796082110
	.type	d24, @object
	.size	d24, 64
d24:
	.word	915793685
	.word	766381166
	.word	-1506203676
	.word	1313016639
	.word	-617004737
	.word	-703725815
	.word	-897658763
	.word	-425529005
	.word	-398175688
	.word	1211843954
	.word	-2055495973
	.word	-1902233440
	.word	195616317
	.word	1664920755
	.word	-596864362
	.word	1854391796
	.type	d25, @object
	.size	d25, 64
d25:
	.word	387070083
	.word	2097742597
	.word	1269782259
	.word	-367234387
	.word	-600038960
	.word	1763358642
	.word	-1143507975
	.word	1691708570
	.word	-1487741222
	.word	-1637496255
	.word	-191634385
	.word	-970477629
	.word	-1521220498
	.word	1007692090
	.word	-994692264
	.word	-1254923138
	.type	d26, @object
	.size	d26, 64
d26:
	.word	519446903
	.word	1791813677
	.word	-743052606
	.word	277510935
	.word	-764709318
	.word	879984485
	.word	-1209595043
	.word	367590994
	.word	1364502008
	.word	-1270214761
	.word	1071723929
	.word	1994006951
	.word	-412112045
	.word	1602500228
	.word	1221292669
	.word	-266837602
	.type	d27, @object
	.size	d27, 64
d27:
	.word	1259535981
	.word	-1978836255
	.word	-10689756
	.word	-1695338498
	.word	-806877256
	.word	1908798841
	.word	-1580768295
	.word	2007953604
	.word	-433673399
	.word	1164454307
	.word	1715729970
	.word	-1202671396
	.word	693440410
	.word	-793498841
	.word	1021970524
	.word	256195365
	.type	d28, @object
	.size	d28, 64
d28:
	.word	-1325106369
	.word	-1206471478
	.word	240263707
	.word	-1615757693
	.word	-489646875
	.word	409288204
	.word	-1329038572
	.word	-949755015
	.word	-328159598
	.word	1200414864
	.word	-318711955
	.word	-1942672589
	.word	-1717137837
	.word	328618768
	.word	-449913703
	.word	860599710
	.type	d29, @object
	.size	d29, 64
d29:
	.word	1083838845
	.word	-1571212368
	.word	1106288752
	.word	-1781666813
	.word	757721935
	.word	-2068294828
	.word	1842124942
	.word	-1895688734
	.word	-1370689605
	.word	1984749399
	.word	-1732370753
	.word	-1636597288
	.word	1417458733
	.word	1564797072
	.word	-782713545
	.word	-1937881837
	.type	d30, @object
	.size	d30, 64
d30:
	.word	-605835516
	.word	-163340994
	.word	721843144
	.word	229539299
	.word	-1131605844
	.word	134602795
	.word	766263211
	.word	-627153655
	.word	-1574262504
	.word	-677765759
	.word	-770548541
	.word	-1561187805
	.word	402896157
	.word	1546107371
	.word	1132737036
	.word	742960565
	.type	d31, @object
	.size	d31, 64
d31:
	.word	-739935931
	.word	-1800715202
	.word	825559055
	.word	-88504930
	.word	-1743162512
	.word	1252215140
	.word	1793518981
	.word	-405800893
	.word	-1949869624
	.word	-1234485414
	.word	-1579805191
	.word	2134942354
	.word	-1232104271
	.word	1050446840
	.word	1443400702
	.word	1553278171
	.type	d32, @object
	.size	d32, 64
d32:
	.word	1041365900
	.word	-1057583242
	.word	983296486
	.word	-1508529387
	.word	-1004142875
	.word	1743133558
	.word	1546538026
	.word	1417505465
	.word	-1286015280
	.word	554396278
	.word	209585631
	.word	931391585
	.word	-921768443
	.word	-1291592085
	.word	-743899682
	.word	-470155108
	.type	d33, @object
	.size	d33, 64
d33:
	.word	-1728532589
	.word	-805413407
	.word	-213412250
	.word	1499281722
	.word	-259506435
	.word	-1732673120
	.word	-1009196022
	.word	1228649996
	.word	-1434961390
	.word	-2078727723
	.word	-925168250
	.word	1990191286
	.word	694955288
	.word	-1994369408
	.word	1237439394
	.word	-889449730
	.type	d34, @object
	.size	d34, 64
d34:
	.word	-1829048802
	.word	-1883937088
	.word	-75007787
	.word	1897310009
	.word	-1164054994
	.word	-673475105
	.word	153922503
	.word	1279280180
	.word	1280423563
	.word	-1655451062
	.word	-1086206739
	.word	1999308734
	.word	-2024151729
	.word	1403367977
	.word	-1783494489
	.word	629623854
	.type	d35, @object
	.size	d35, 64
d35:
	.word	1049865976
	.word	-2144432819
	.word	-1834652967
	.word	310942812
	.word	1981214183
	.word	1886010932
	.word	-1972297152
	.word	-1979535288
	.word	-969587778
	.word	1898597753
	.word	687046436
	.word	-261789871
	.word	-1609388100
	.word	-351377987
	.word	2043592115
	.word	-1401874677
	.type	ct_src, @object
	.size	ct_src, 2048
ct_src:
	.word	-1479482557
	.word	-1112298280
	.word	525267013
	.word	1440178301
	.word	853104598
	.word	68047952
	.word	-476446475
	.word	1163958214
	.word	576265128
	.word	-1933312646
	.word	739986748
	.word	857649400
	.word	-1829042003
	.word	1912719596
	.word	1030336091
	.word	-1548658195
	.word	-2023707607
	.word	329282159
	.word	655120242
	.word	-1122219832
	.word	2056208934
	.word	-989660813
	.word	688594317
	.word	-1327629433
	.word	-1847488560
	.word	-1558371752
	.word	-379849089
	.word	-420722998
	.word	-1528044383
	.word	639823971
	.word	-613677208
	.word	-386754228
	.word	1256459115
	.word	1692446035
	.word	2062672173
	.word	-366243734
	.word	-136529799
	.word	-1977547339
	.word	1306315546
	.word	1609150596
	.word	-354589230
	.word	1951918693
	.word	-726723479
	.word	-813242392
	.word	1789318650
	.word	-1720493087
	.word	553493653
	.word	2075687135
	.word	1055995290
	.word	-2043433923
	.word	-2041988613
	.word	1941731348
	.word	1666153349
	.word	-1081378423
	.word	-695870915
	.word	1350444285
	.word	-1348358573
	.word	1631938418
	.word	91090171
	.word	734636371
	.word	-327624982
	.word	-131928115
	.word	-1545808537
	.word	-1156379447
	.word	1310163753
	.word	883366267
	.word	1576955444
	.word	-617366908
	.word	1876838239
	.word	1247226620
	.word	2044213650
	.word	671434013
	.word	84886193
	.word	694216393
	.word	-1871090240
	.word	-1350741013
	.word	-1400802022
	.word	-1732921315
	.word	-506036739
	.word	-1711550219
	.word	-690462380
	.word	-248034847
	.word	-1477724269
	.word	261623277
	.word	748507807
	.word	1944996489
	.word	269880243
	.word	1064527043
	.word	655982124
	.word	-1986003912
	.word	236976997
	.word	1798165671
	.word	122131395
	.word	-862536551
	.word	-1680317711
	.word	-1325358551
	.word	-1870488311
	.word	-244244653
	.word	1645718050
	.word	1108667019
	.word	2045110270
	.word	-1630536788
	.word	-368724451
	.word	850986599
	.word	-102634725
	.word	1881141386
	.word	996894924
	.word	1130396882
	.word	-1043058756
	.word	-518804362
	.word	-1031578217
	.word	-1606851358
	.word	82746575
	.word	-825791752
	.word	-1070429433
	.word	1837048419
	.word	-814107357
	.word	-1302547728
	.word	1198629163
	.word	-1081062316
	.word	1284053946
	.word	206949963
	.word	802107029
	.word	-125020720
	.word	1717123694
	.word	-1286886041
	.word	-312678098
	.word	-714005895
	.word	-1528710876
	.word	1808989900
	.word	-28101453
	.word	-348228032
	.word	-632849312
	.word	611502203
	.word	-1228902026
	.word	-1635763811
	.word	-651682794
	.word	696449738
	.word	1516844595
	.word	2077378983
	.word	1322178704
	.word	432373389
	.word	230297858
	.word	495730260
	.word	-1928809031
	.word	1642951135
	.word	-1401687012
	.word	1293701584
	.word	-1396032466
	.word	-1491083572
	.word	-30607779
	.word	1094910068
	.word	1178084215
	.word	883818255
	.word	621098624
	.word	-621236725
	.word	-1382346560
	.word	883005139
	.word	-893860506
	.word	-1885590063
	.word	1036026086
	.word	1301036537
	.word	1045167765
	.word	-541372305
	.word	491882743
	.word	-1604463900
	.word	-877728491
	.word	415043536
	.word	197446652
	.word	1092712856
	.word	-1427194820
	.word	283831075
	.word	148989811
	.word	-547673119
	.word	-1257143625
	.word	-1219316460
	.word	891409874
	.word	-1204027351
	.word	-374755167
	.word	143039523
	.word	1733893773
	.word	1514198841
	.word	-1472082020
	.word	1750615278
	.word	27825129
	.word	420704099
	.word	-444091750
	.word	-2084683518
	.word	-828562893
	.word	-2035605382
	.word	608240480
	.word	796717321
	.word	-1525349570
	.word	1336890401
	.word	1055386077
	.word	2052283995
	.word	-374687960
	.word	897674030
	.word	308024707
	.word	1931195727
	.word	1457829845
	.word	-367048939
	.word	911824677
	.word	893440523
	.word	-66814582
	.word	-560633137
	.word	-1746038726
	.word	932062020
	.word	-1266604829
	.word	437462870
	.word	-1857672381
	.word	-888909140
	.word	-833502113
	.word	860788001
	.word	2105155963
	.word	-2079831790
	.word	-870208545
	.word	-1553983659
	.word	1442555867
	.word	-1607767504
	.word	798447538
	.word	161068150
	.word	-1263899861
	.word	-964368799
	.word	-1477669002
	.word	1672415973
	.word	-1783613799
	.word	1585956841
	.word	-784134300
	.word	1036524589
	.word	1472696234
	.word	-275632659
	.word	-1456472758
	.word	-2079851803
	.word	1202503543
	.word	628726235
	.word	-1699501819
	.word	1839730418
	.word	930159272
	.word	-236554147
	.word	368845502
	.word	1032663442
	.word	1075812764
	.word	-160929067
	.word	-124750022
	.word	1317286030
	.word	-2036700731
	.word	1593664269
	.word	935537420
	.word	-369422063
	.word	-1493238640
	.word	684206034
	.word	1118813602
	.word	1089930637
	.word	-261789272
	.word	1190192729
	.word	-1000491420
	.word	657612724
	.word	-795577938
	.word	-1692254206
	.word	-808560208
	.word	1628167719
	.word	-1512791918
	.word	-1118557134
	.word	-1275196726
	.word	1625684832
	.word	471791110
	.word	1608292435
	.word	1988731192
	.word	-1816938536
	.word	2082490938
	.word	388228552
	.word	1405835297
	.word	1015015075
	.word	-1999565749
	.word	-1274969270
	.word	-2028545668
	.word	617068266
	.word	1667082665
	.word	1002795139
	.word	1120508033
	.word	817352715
	.word	-2091625696
	.word	200371469
	.word	-121298154
	.word	231959185
	.word	1295742145
	.word	-1860410608
	.word	462927197
	.word	-430023005
	.word	-465393448
	.word	-1750719383
	.word	2098285159
	.word	764494826
	.word	-735510619
	.word	-732072736
	.word	-731839226
	.word	-593018299
	.word	1034315399
	.word	963596933
	.word	-232576584
	.word	996515144
	.word	-1660177921
	.word	-741082325
	.word	-710275957
	.word	208246729
	.word	873005372
	.word	-436398100
	.word	1737651522
	.word	604418328
	.word	1886909430
	.word	-1236213483
	.word	-1360426508
	.word	1836776234
	.word	-843480030
	.word	2012537778
	.word	866430903
	.word	-29710517
	.word	-1747984460
	.word	-319713196
	.word	-164256383
	.word	-822746299
	.word	-968535446
	.word	-526268023
	.word	1894775274
	.word	768880414
	.word	1467684002
	.word	1626346630
	.word	360167488
	.word	189540691
	.word	-538123000
	.word	-1979097439
	.word	1556637909
	.word	929918505
	.word	742336207
	.word	-197206259
	.word	-772400245
	.word	-31528731
	.word	1761481005
	.word	307142460
	.word	-762572694
	.word	874612396
	.word	-1066248105
	.word	-602450483
	.word	-495241981
	.word	541310562
	.word	258394111
	.word	1348695760
	.word	1870962748
	.word	1702887102
	.word	-1495167020
	.word	-761587578
	.word	-819050311
	.word	38467337
	.word	1991834058
	.word	1358150976
	.word	-133018565
	.word	490881869
	.word	-1779531878
	.word	-298176103
	.word	-1331412444
	.word	-1937425324
	.word	1350234203
	.word	-1636497071
	.word	-1116244436
	.word	-384975357
	.word	-1861873713
	.word	-1242571700
	.word	-913100663
	.word	749943997
	.word	-1867880987
	.word	838940146
	.word	-1023584681
	.word	1760754207
	.word	-1861581239
	.word	-1403669473
	.word	-1638047776
	.word	870508679
	.word	301788109
	.word	-1162148310
	.word	490040158
	.word	456147415
	.word	-1576829424
	.word	1677103732
	.word	-110284183
	.word	555725128
	.word	-1069274292
	.word	757557568
	.word	973017100
	.word	1948776868
	.word	1645274019
	.word	-849072864
	.word	-1421004664
	.word	1416897159
	.word	-373136553
	.word	-1574196858
	.word	-688467429
	.word	-890816835
	.word	171662885
	.word	197869008
	.word	-1507397756
	.word	220643175
	.word	-1860906895
	.word	-1256239302
	.word	-623625851
	.word	1056666469
	.word	-2016943601
	.word	1743163022
	.word	-1246287992
	.word	-856384994
	.word	1881897535
	.word	1926234860
	.word	-1466901658
	.word	-1912712354
	.word	-1669749498
	.word	1742069747
	.word	315647422
	.word	659416571
	.word	-909820016
	.word	-1793715561
	.word	1552408852
	.word	-358886133
	.word	-1393751881
	.word	-194875948
	.word	1141857394
	.word	1277561601
	.word	-1626241652
	.word	1237033666
	.word	-1587187486
	.word	1561620149
	.word	1849487266
	.word	-1477956123
	.word	-2127542749
	.word	-1268589181
	.word	-1441272706
	.word	-1109480708
	.word	910641723
	.word	-1277656708
	.word	852527457
	.word	1310739752
	.word	-1726864056
	.word	756242702
	.word	-1979601093
	.word	1581884720
	.word	-1057507288
	.word	-1261842663
	.word	-1893859802
	.word	385069565
	.word	-1087414278
	.word	-793409542
	.word	507432882
	.word	1878842753
	.word	-752750872
	.word	440872340
	.word	2060543048
	.word	-1457315606
	.word	-325795015
	.word	-238044399
	.word	1682456583
	.word	-834702813
	.word	-2108234469
	.word	-1915428114
	.word	2134709755
	.word	1650855902
	.word	-1899919917
	.word	-1491507822
	.word	625833753
	.word	2060945885
	.word	-559896523
	.word	-1776545955
	.word	-1447470158
	.word	-1129218538
	.word	-1392382514
	.word	-1506220268
	.word	744121592
	.word	1738709868
	.word	1546209373
	.word	1107654392
	.word	2047215184
	.word	2047140872
	.word	-1967283497
	.word	-505531327
	.word	1731689032
	.word	-128019662
	.word	-208368874
	.word	-1773811904
	.word	-1096552006
	.word	941956537
	.word	-1606296277
	.word	-1519761837
	.word	2109809766
	.word	1904091965
	.word	133126476
	.word	-395923203
	.word	-476514622
	.word	-612073776
	.word	704578368
	.word	-1943880154
	.word	1429259339
	.word	1958004041
	.word	-1398947803
	.word	-330505817
	.word	712548842
	.word	-1712068333
	.word	1389182448
	.word	263406259
	.word	762688585
	.word	546327700
	.word	-1329467621
	.word	1386301006
	.word	-2060444534
	.word	221330283
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 6148
ct_out:
	.zero	6148
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
