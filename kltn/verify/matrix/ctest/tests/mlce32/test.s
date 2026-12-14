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
	sw	s6,0(sp)
 #APP
# 135 "test.c" 1
	# ---- CASE 01 [normal]
# 0 "" 2
 #NO_APP
	lui	s0,%hi(.LANCHOR0)
	addi	a1,s0,%lo(.LANCHOR0)
	li	a0,4
	call	ct_set
	addi	s0,s0,%lo(.LANCHOR0)
	addi	a1,s0,64
	li	a0,7
	call	ct_set
	addi	a1,s0,128
	li	a0,5
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 140 "test.c" 1
	msettilemi 4
# 0 "" 2
# 142 "test.c" 1
	msettileni 4
# 0 "" 2
# 144 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	lui	s2,%hi(ct_src)
	addi	s2,s2,%lo(ct_src)
	addi	s6,s2,256
	mv	t0,s6
	li	t1,16
 #APP
# 146 "test.c" 1
	mlce32 acc0, (t0), t1  # mlce32 acc0, (t0), t1 - base +0x100, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4)
	addi	a0,a0,%lo(ct_out+4)
	call	ct_dump
	lui	s1,%hi(ct_out)
	addi	s1,s1,%lo(ct_out)
	li	a5,1
	sw	a5,0(s1)
 #APP
# 151 "test.c" 1
	# ---- CASE 02 [normal]
# 0 "" 2
 #NO_APP
	li	a0,4
	addi	a1,s0,192
	call	ct_set
	addi	a1,s0,256
	li	a0,7
	call	ct_set
	addi	a1,s0,320
	li	a0,5
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 156 "test.c" 1
	msettilemi 4
# 0 "" 2
# 158 "test.c" 1
	msettileni 4
# 0 "" 2
# 160 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t1,32
	addi	t0,s2,512
 #APP
# 162 "test.c" 1
	mlce32 acc0, (t0), t1  # mlce32 acc0, (t0), t1 - base +0x200, stride 32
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
	li	a0,4
	addi	a1,s0,384
	call	ct_set
	addi	a1,s0,448
	li	a0,7
	call	ct_set
	addi	a1,s0,512
	li	a0,5
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 172 "test.c" 1
	msettilemi 3
# 0 "" 2
# 174 "test.c" 1
	msettileni 3
# 0 "" 2
# 176 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t1,24
	addi	t0,s2,832
 #APP
# 178 "test.c" 1
	mlce32 acc0, (t0), t1  # mlce32 acc0, (t0), t1 - base +0x340, stride 24
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1028)
	addi	a0,a0,%lo(ct_out+1028)
	call	ct_dump
	li	a5,3
	sw	a5,0(s1)
 #APP
# 183 "test.c" 1
	# ---- CASE 04 [edge]
# 0 "" 2
 #NO_APP
	li	a0,4
	addi	a1,s0,576
	call	ct_set
	addi	a1,s0,640
	li	a0,7
	call	ct_set
	addi	a1,s0,704
	li	a0,5
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 188 "test.c" 1
	msettilemi 4
# 0 "" 2
# 190 "test.c" 1
	msettileni 1
# 0 "" 2
# 192 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t1,16
	addi	t0,s2,1024
 #APP
# 194 "test.c" 1
	mlce32 acc0, (t0), t1  # mlce32 acc0, (t0), t1 - base +0x400, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1540)
	addi	a0,a0,%lo(ct_out+1540)
	li	s3,4
	call	ct_dump
	sw	s3,0(s1)
 #APP
# 199 "test.c" 1
	# ---- CASE 05 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,768
	mv	a0,s3
	call	ct_set
	addi	a1,s0,832
	li	a0,7
	call	ct_set
	addi	a1,s0,896
	li	a0,5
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
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t1,16
	addi	t0,s2,1152
 #APP
# 210 "test.c" 1
	mlce32 acc0, (t0), t1  # mlce32 acc0, (t0), t1 - base +0x480, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	li	s4,5
	call	ct_dump
	sw	s4,0(s1)
 #APP
# 215 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,960
	mv	a0,s3
	call	ct_set
	addi	a1,s0,1024
	li	a0,7
	call	ct_set
	addi	a1,s0,1088
	mv	a0,s4
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 220 "test.c" 1
	msettilemi 4
# 0 "" 2
# 222 "test.c" 1
	msettileni 4
# 0 "" 2
# 224 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	addi	t0,s2,1280
 #APP
# 226 "test.c" 1
	mlce32 acc0, (t0), t1  # mlce32 acc0, (t0), t1 - base +0x500, stride 0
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
	addi	a1,s0,1152
	mv	a0,s3
	call	ct_set
	addi	a1,s0,1216
	li	a0,7
	call	ct_set
	addi	a1,s0,1280
	mv	a0,s4
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 236 "test.c" 1
	msettilemi 4
# 0 "" 2
# 238 "test.c" 1
	msettileni 4
# 0 "" 2
# 240 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t1,16
	addi	t0,s2,1984
 #APP
# 242 "test.c" 1
	mlce32 acc0, (t0), t1  # mlce32 acc0, (t0), t1 - base +0x7C0, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3076)
	addi	a0,a0,%lo(ct_out+3076)
	li	s5,7
	call	ct_dump
	sw	s5,0(s1)
 #APP
# 247 "test.c" 1
	# ---- CASE 08 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,1344
	mv	a0,s3
	call	ct_set
	addi	a1,s0,1408
	mv	a0,s5
	call	ct_set
	addi	a1,s0,1472
	mv	a0,s4
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 252 "test.c" 1
	msettilemi 0
# 0 "" 2
# 254 "test.c" 1
	msettileni 4
# 0 "" 2
# 256 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t1,16
	mv	t0,s6
 #APP
# 258 "test.c" 1
	mlce32 acc0, (t0), t1  # mlce32 acc0, (t0), t1 - base +0x100, stride 16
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
	addi	a1,s0,1536
	mv	a0,s3
	call	ct_set
	addi	a1,s0,1600
	mv	a0,s5
	call	ct_set
	addi	a1,s0,1664
	mv	a0,s4
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 268 "test.c" 1
	msettilemi 4
# 0 "" 2
# 270 "test.c" 1
	msettileni 0
# 0 "" 2
# 272 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t1,16
	mv	t0,s6
 #APP
# 274 "test.c" 1
	mlce32 acc0, (t0), t1  # mlce32 acc0, (t0), t1 - base +0x100, stride 16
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
	addi	a1,s0,1728
	mv	a0,s3
	call	ct_set
	addi	a1,s0,1792
	mv	a0,s5
	call	ct_set
	addi	a1,s0,1856
	mv	a0,s4
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 284 "test.c" 1
	msettilemi 9
# 0 "" 2
# 286 "test.c" 1
	msettileni 4
# 0 "" 2
# 288 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t1,16
	addi	t0,s2,1536
 #APP
# 290 "test.c" 1
	mlce32 acc0, (t0), t1  # mlce32 acc0, (t0), t1 - base +0x600, stride 16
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
	addi	a1,s0,1920
	mv	a0,s3
	call	ct_set
	addi	a1,s0,1984
	mv	a0,s5
	lui	s0,%hi(.LANCHOR1)
	call	ct_set
	addi	s0,s0,%lo(.LANCHOR1)
	mv	a0,s4
	addi	a1,s0,-2048
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 300 "test.c" 1
	msettilemi 4
# 0 "" 2
# 302 "test.c" 1
	msettileni 4
# 0 "" 2
# 304 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t1,20
	addi	t0,s2,1792
 #APP
# 306 "test.c" 1
	mlce32 acc3, (t0), t1  # mlce32 acc3, (t0), t1 - base +0x700, stride 20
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
	mv	a0,s3
	addi	a1,s0,-1984
	call	ct_set
	mv	a0,s5
	addi	a1,s0,-1920
	call	ct_set
	addi	a1,s0,-1856
	mv	a0,s4
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 316 "test.c" 1
	msettilemi 4
# 0 "" 2
# 318 "test.c" 1
	msettileni 4
# 0 "" 2
# 320 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t1,16
	mv	t0,s6
 #APP
# 322 "test.c" 1
	.word 0x2462862b  # mlce32 acc0, (t0), t1 [d_size=1] - base +0x100, stride 16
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
	lw	s6,0(sp)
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
	.word	646959290
	.word	-816385970
	.word	902952007
	.word	-259541669
	.word	-1005163885
	.word	-1602266114
	.word	-590859200
	.word	1161135575
	.word	-207236777
	.word	1077862041
	.word	-1456323566
	.word	-1165512267
	.word	852986898
	.word	1735016522
	.word	1572928888
	.word	-1716265152
	.type	d1, @object
	.size	d1, 64
d1:
	.word	1807974007
	.word	42347781
	.word	-2042620813
	.word	-578417806
	.word	-778913965
	.word	1477181725
	.word	862719918
	.word	218748701
	.word	543978848
	.word	1776618451
	.word	1939226235
	.word	698612904
	.word	-585487706
	.word	-1738159601
	.word	-1350453626
	.word	2091658464
	.type	d2, @object
	.size	d2, 64
d2:
	.word	469465817
	.word	-1373421295
	.word	1946014384
	.word	-524436173
	.word	-1112367471
	.word	271316356
	.word	-314827729
	.word	-1428850188
	.word	881386275
	.word	853122107
	.word	943748887
	.word	-1303092053
	.word	-1084196714
	.word	1976213789
	.word	1261318235
	.word	403555054
	.type	d3, @object
	.size	d3, 64
d3:
	.word	-886503557
	.word	77239514
	.word	-1161055890
	.word	-1322722229
	.word	-2003478241
	.word	1002054655
	.word	1328375360
	.word	1014547533
	.word	-1486905990
	.word	1424205982
	.word	-682797908
	.word	1017752474
	.word	-756550173
	.word	-421672672
	.word	1863510525
	.word	-3815952
	.type	d4, @object
	.size	d4, 64
d4:
	.word	-1110384228
	.word	-974996371
	.word	1942393478
	.word	1509859104
	.word	-511802531
	.word	-158307516
	.word	133348948
	.word	-986426087
	.word	-1370575444
	.word	1944614894
	.word	1064462233
	.word	1234228829
	.word	-1882367915
	.word	2127060243
	.word	-1904557783
	.word	1900823572
	.type	d5, @object
	.size	d5, 64
d5:
	.word	2053978724
	.word	730340479
	.word	1465778144
	.word	2008591473
	.word	1666441133
	.word	455391713
	.word	-417701912
	.word	1146847584
	.word	1458474611
	.word	-2076939855
	.word	970441020
	.word	1069348783
	.word	740494458
	.word	-374289489
	.word	-654646143
	.word	1850642255
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-1770335263
	.word	1534362512
	.word	-1615785684
	.word	-526422268
	.word	-1025013750
	.word	1446904580
	.word	1512687354
	.word	1219565275
	.word	112130707
	.word	-1711098255
	.word	-1906798035
	.word	1037200471
	.word	-428549510
	.word	1248347601
	.word	1908696866
	.word	1433227060
	.type	d7, @object
	.size	d7, 64
d7:
	.word	-1574779803
	.word	-201210400
	.word	-605719170
	.word	312088305
	.word	-531075558
	.word	-1369843875
	.word	-333167327
	.word	666372031
	.word	27433034
	.word	-2025840408
	.word	-1873286358
	.word	-393102131
	.word	534026001
	.word	-325048635
	.word	16836419
	.word	594929031
	.type	d8, @object
	.size	d8, 64
d8:
	.word	264531841
	.word	-86343341
	.word	-1698062091
	.word	1531405699
	.word	732684980
	.word	1100571356
	.word	-744097834
	.word	-1974852151
	.word	943028433
	.word	-1523151825
	.word	-679470036
	.word	404063589
	.word	1578832847
	.word	-1045842891
	.word	2043654933
	.word	-552118716
	.type	d9, @object
	.size	d9, 64
d9:
	.word	974849472
	.word	-690877739
	.word	2061582006
	.word	1049992651
	.word	-694531259
	.word	-1017153825
	.word	1662979104
	.word	-1430422819
	.word	957564865
	.word	-1133295793
	.word	-1238145761
	.word	2000573227
	.word	1588030483
	.word	150975835
	.word	-1438613417
	.word	-728142415
	.type	d10, @object
	.size	d10, 64
d10:
	.word	1761687665
	.word	-865443361
	.word	-1327665886
	.word	132948295
	.word	708827376
	.word	-794541453
	.word	-1692082448
	.word	-1159255431
	.word	-1686146769
	.word	1182725017
	.word	-1456363747
	.word	1438936789
	.word	-60694391
	.word	1184386516
	.word	126528593
	.word	-1325305186
	.type	d11, @object
	.size	d11, 64
d11:
	.word	271011689
	.word	-515996397
	.word	-1339388929
	.word	-156392385
	.word	1902815388
	.word	-1279521787
	.word	1683626972
	.word	-2136479125
	.word	-490572283
	.word	-232716062
	.word	-49716990
	.word	296940595
	.word	-285340035
	.word	203183474
	.word	774405685
	.word	467973876
	.type	d12, @object
	.size	d12, 64
d12:
	.word	1950474241
	.word	1852253177
	.word	472800099
	.word	-1632394001
	.word	-1769688794
	.word	-1114856644
	.word	310310081
	.word	-1772965802
	.word	1756385373
	.word	-1771370290
	.word	460371395
	.word	1878938395
	.word	-228364578
	.word	-1960513572
	.word	-1096696712
	.word	-795339549
	.type	d13, @object
	.size	d13, 64
d13:
	.word	224489794
	.word	2040025896
	.word	2085876764
	.word	-590394513
	.word	-662814784
	.word	351807579
	.word	-941022789
	.word	1970639210
	.word	1472481047
	.word	-1582495827
	.word	462702623
	.word	-1889280000
	.word	1855219690
	.word	463198512
	.word	1172943412
	.word	-932095852
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-487154563
	.word	-1670276606
	.word	795959203
	.word	1841503148
	.word	1007211613
	.word	-926923451
	.word	27638902
	.word	-1176629
	.word	1889321174
	.word	-136888038
	.word	-1656366034
	.word	-1167231187
	.word	-672198294
	.word	-649885544
	.word	536633088
	.word	1265489262
	.type	d15, @object
	.size	d15, 64
d15:
	.word	1478340462
	.word	1707776707
	.word	-610840920
	.word	926164449
	.word	1720821381
	.word	1939762240
	.word	1354321548
	.word	-965349449
	.word	788434757
	.word	-912205194
	.word	1226784387
	.word	839055672
	.word	-1105040659
	.word	1192088129
	.word	-70099023
	.word	-1767371812
	.type	d16, @object
	.size	d16, 64
d16:
	.word	647636693
	.word	327272385
	.word	1327301893
	.word	1330805396
	.word	-99695945
	.word	-383960167
	.word	-2099057749
	.word	-1099513338
	.word	1769176736
	.word	944754039
	.word	-416020379
	.word	-239579174
	.word	197547991
	.word	711407886
	.word	127848309
	.word	1237356596
	.type	d17, @object
	.size	d17, 64
d17:
	.word	334216070
	.word	-630920607
	.word	-1842302053
	.word	1921180796
	.word	-1996326356
	.word	-2089705354
	.word	1346440878
	.word	-104855213
	.word	1349890007
	.word	1413564323
	.word	-1369331244
	.word	404496849
	.word	-822108073
	.word	-1970381148
	.word	1930368345
	.word	-1991484195
	.type	d18, @object
	.size	d18, 64
d18:
	.word	1142574957
	.word	-594223609
	.word	-765222659
	.word	-1943072761
	.word	406124604
	.word	489276095
	.word	1528522493
	.word	230904796
	.word	-527108181
	.word	-1469658240
	.word	1857485950
	.word	1025179681
	.word	-2141220429
	.word	885488025
	.word	609025493
	.word	-1021058500
	.type	d19, @object
	.size	d19, 64
d19:
	.word	180177154
	.word	1385605479
	.word	1143714567
	.word	31164442
	.word	1494529883
	.word	1505569951
	.word	-1136769703
	.word	524708964
	.word	47823440
	.word	-206699083
	.word	1636238688
	.word	2012700044
	.word	-1800695616
	.word	-310948254
	.word	44606758
	.word	-491973581
	.type	d20, @object
	.size	d20, 64
d20:
	.word	-1808426276
	.word	14511540
	.word	84626750
	.word	-1764360423
	.word	-205951126
	.word	1142367576
	.word	-974303187
	.word	-871404339
	.word	1643562963
	.word	-1579230028
	.word	-953171036
	.word	803601304
	.word	-2051968551
	.word	-1743332420
	.word	1850442314
	.word	1184336255
	.type	d21, @object
	.size	d21, 64
d21:
	.word	-1431994074
	.word	10669169
	.word	1320225528
	.word	-928705670
	.word	361953261
	.word	-821627019
	.word	-1744719898
	.word	1569751009
	.word	-1714108647
	.word	-359120890
	.word	-1879418655
	.word	-1754586588
	.word	314164341
	.word	-1963273774
	.word	-1642355749
	.word	-951567565
	.type	d22, @object
	.size	d22, 64
d22:
	.word	-1034948681
	.word	-1770971083
	.word	-1393611791
	.word	1346905988
	.word	1973224218
	.word	-1703643339
	.word	867697252
	.word	-907890271
	.word	-1689224259
	.word	850456398
	.word	1314321407
	.word	-591443898
	.word	-839719901
	.word	574716645
	.word	-1275955340
	.word	476106718
	.type	d23, @object
	.size	d23, 64
d23:
	.word	402079894
	.word	1255632701
	.word	-803729830
	.word	-419245011
	.word	-645381639
	.word	-546288588
	.word	-588090669
	.word	159971836
	.word	1803746342
	.word	2074455887
	.word	257324108
	.word	215520545
	.word	522939056
	.word	1600330834
	.word	1157160733
	.word	-2035305966
	.type	d24, @object
	.size	d24, 64
d24:
	.word	-303127884
	.word	1892083993
	.word	-270372676
	.word	1391554478
	.word	-1133043613
	.word	-2118671282
	.word	-242798797
	.word	-1163381506
	.word	-1541048398
	.word	1593670241
	.word	1950420556
	.word	-2005645891
	.word	-1336322747
	.word	113063448
	.word	-295499976
	.word	-994710776
	.type	d25, @object
	.size	d25, 64
d25:
	.word	-1394679043
	.word	781226580
	.word	338343924
	.word	1879100439
	.word	-797481126
	.word	-1817998913
	.word	1770844498
	.word	1258981527
	.word	1006884760
	.word	-1886347162
	.word	-1684671936
	.word	1305542284
	.word	-149155453
	.word	742677098
	.word	-384556511
	.word	456447767
	.type	d26, @object
	.size	d26, 64
d26:
	.word	-24418171
	.word	1597740557
	.word	-1319621562
	.word	1172502700
	.word	-1823627307
	.word	-2111035678
	.word	-1879723062
	.word	880505710
	.word	1913344081
	.word	-578775402
	.word	-1077782048
	.word	633036531
	.word	-863994362
	.word	-138305257
	.word	1191607771
	.word	1064656653
	.type	d27, @object
	.size	d27, 64
d27:
	.word	-1489526930
	.word	751598660
	.word	-463759689
	.word	-1584429920
	.word	-1703496790
	.word	-1699586094
	.word	363494691
	.word	1117392838
	.word	-1256738315
	.word	2080001414
	.word	1949335542
	.word	1477230747
	.word	1498727855
	.word	-1050771814
	.word	209914047
	.word	1605772914
	.type	d28, @object
	.size	d28, 64
d28:
	.word	1658610356
	.word	462678187
	.word	-714659305
	.word	1790701884
	.word	-193627083
	.word	226904725
	.word	-345058742
	.word	70955010
	.word	1025320718
	.word	1415642740
	.word	348375546
	.word	802948905
	.word	868267471
	.word	346400767
	.word	1673159639
	.word	-1503717171
	.type	d29, @object
	.size	d29, 64
d29:
	.word	1834921447
	.word	1762206062
	.word	529069269
	.word	-1170115754
	.word	-160274675
	.word	1634727347
	.word	-895287323
	.word	1228953225
	.word	419143544
	.word	-749138711
	.word	-1088574070
	.word	1588445094
	.word	-96329424
	.word	1533726038
	.word	-1046885416
	.word	1749146090
	.type	d30, @object
	.size	d30, 64
d30:
	.word	105712842
	.word	-1938693633
	.word	-1009791092
	.word	1950812932
	.word	-1061688718
	.word	-1438060167
	.word	-847489201
	.word	-1196505723
	.word	909272478
	.word	-2065167195
	.word	-1641441963
	.word	-363047079
	.word	1299695987
	.word	1681546609
	.word	-903463968
	.word	-1643117508
	.type	d31, @object
	.size	d31, 64
d31:
	.word	-2124638336
	.word	-75986243
	.word	-1648965454
	.word	883916501
	.word	-1458037925
	.word	-766351415
	.word	-1729778646
	.word	-897262372
	.word	-2057645352
	.word	1384700629
	.word	980477969
	.word	343426525
	.word	352212996
	.word	-948580333
	.word	-1913073292
	.word	-1734079271
	.type	d32, @object
	.size	d32, 64
d32:
	.word	1279134558
	.word	1224898804
	.word	-1129084779
	.word	-1846005201
	.word	1309322720
	.word	-1556605136
	.word	2019602221
	.word	-1335946882
	.word	-120006345
	.word	694355451
	.word	434427587
	.word	2145091070
	.word	-858189732
	.word	1246414982
	.word	1655894490
	.word	593987769
	.type	d33, @object
	.size	d33, 64
d33:
	.word	-1200974718
	.word	665707219
	.word	25892616
	.word	797537492
	.word	1189464695
	.word	-61249354
	.word	-145668037
	.word	342306105
	.word	-24537892
	.word	824779468
	.word	1235076985
	.word	592655642
	.word	1218924928
	.word	789053794
	.word	244241192
	.word	-1693456492
	.type	d34, @object
	.size	d34, 64
d34:
	.word	101598757
	.word	-748959952
	.word	-409178210
	.word	-1821549777
	.word	-938789117
	.word	-1352481914
	.word	-1390615742
	.word	761041672
	.word	-124703952
	.word	2018242376
	.word	-609326113
	.word	1952580810
	.word	-821404855
	.word	549843185
	.word	-308407454
	.word	-603424843
	.type	d35, @object
	.size	d35, 64
d35:
	.word	14022773
	.word	-32382816
	.word	-1822713359
	.word	-896825329
	.word	1112202507
	.word	-1320219331
	.word	1811088670
	.word	-1314411825
	.word	1471156223
	.word	1523146310
	.word	603454860
	.word	1931794319
	.word	66078734
	.word	1227875759
	.word	-337853036
	.word	-1885586726
	.type	ct_src, @object
	.size	ct_src, 2048
ct_src:
	.word	602658960
	.word	-1457983205
	.word	-108738886
	.word	-497166882
	.word	1155531508
	.word	-1662091797
	.word	1202918903
	.word	-1036783855
	.word	-1521642179
	.word	1173228313
	.word	-1196900683
	.word	1756641078
	.word	1476951859
	.word	-1022409617
	.word	1729594184
	.word	755661994
	.word	-409840018
	.word	-685071278
	.word	-1745906421
	.word	1399920176
	.word	554321347
	.word	1001318706
	.word	1747080470
	.word	110642480
	.word	954415956
	.word	-1570271983
	.word	-1609176895
	.word	36571660
	.word	1165114487
	.word	-2029912242
	.word	-44171478
	.word	446625522
	.word	-48450494
	.word	-352010457
	.word	540671871
	.word	957809458
	.word	554343530
	.word	-1620544648
	.word	-1926181695
	.word	1461748407
	.word	1541648283
	.word	-1944226794
	.word	-1506157262
	.word	-592066152
	.word	-1787222306
	.word	-2059147008
	.word	258295200
	.word	-1002275502
	.word	-437208044
	.word	-1996446206
	.word	-1575567596
	.word	-1968613360
	.word	-177897429
	.word	-1326239359
	.word	-1023019497
	.word	-1401893969
	.word	-1947533610
	.word	-368352670
	.word	-1520419447
	.word	1074152183
	.word	-1534396557
	.word	-1566731512
	.word	-2095202354
	.word	90382424
	.word	97569376
	.word	-315279630
	.word	-763026955
	.word	115598224
	.word	487968630
	.word	259498965
	.word	-52887470
	.word	159376307
	.word	740047032
	.word	1350442046
	.word	466957091
	.word	-1816929165
	.word	1445428620
	.word	-1282211759
	.word	1991497962
	.word	-153895179
	.word	1433781559
	.word	-1206590542
	.word	213535755
	.word	-595376824
	.word	-1257039452
	.word	-310618184
	.word	-1047882319
	.word	-1587958854
	.word	1312116627
	.word	1724071493
	.word	57105967
	.word	195538602
	.word	-1203449438
	.word	-1339137565
	.word	725622668
	.word	656817313
	.word	1674970542
	.word	1893108038
	.word	-1301837121
	.word	758019531
	.word	-1360407631
	.word	-1811912844
	.word	-1133603792
	.word	851546019
	.word	-2108851030
	.word	-971823307
	.word	580676214
	.word	743072399
	.word	-420506248
	.word	312417622
	.word	1040581749
	.word	567753689
	.word	2047622715
	.word	-692936520
	.word	463446590
	.word	-130716003
	.word	-1940270819
	.word	1056767670
	.word	-561902914
	.word	-1162828313
	.word	-1166987069
	.word	-1360829032
	.word	-853428512
	.word	884199540
	.word	554568512
	.word	-878311692
	.word	312555269
	.word	1658494835
	.word	1925571335
	.word	1941227405
	.word	1952420982
	.word	-389424656
	.word	-1289445729
	.word	1437544801
	.word	1739117410
	.word	-1082281937
	.word	1444296254
	.word	391291151
	.word	-1272508322
	.word	-1854624392
	.word	-1377297810
	.word	-1310478988
	.word	1660723604
	.word	-1620637229
	.word	-300495191
	.word	986188522
	.word	-2061419180
	.word	-1902452556
	.word	1401216430
	.word	-1657519995
	.word	960856306
	.word	203691031
	.word	-1802567697
	.word	-1056961738
	.word	-1989899837
	.word	412731750
	.word	910320873
	.word	-704448956
	.word	1302951384
	.word	-1993677696
	.word	-21168984
	.word	75535366
	.word	-1662143638
	.word	-896332733
	.word	-1132970154
	.word	-547013512
	.word	1848792928
	.word	-288704930
	.word	590481918
	.word	1766157543
	.word	-1163896743
	.word	-396668742
	.word	-1498507442
	.word	905279730
	.word	-2039938951
	.word	-1674094632
	.word	-393939429
	.word	-1370427906
	.word	483568130
	.word	1395173507
	.word	312156014
	.word	624667796
	.word	892042204
	.word	-1627671178
	.word	324368777
	.word	-1650451418
	.word	-2058661982
	.word	-600813551
	.word	-1929377182
	.word	-1768406188
	.word	-2042293543
	.word	-872011394
	.word	-1336389856
	.word	1273366753
	.word	1772828307
	.word	-257850819
	.word	2093700372
	.word	-764921074
	.word	-1393251680
	.word	-2054037514
	.word	-1690060855
	.word	-548956834
	.word	327920016
	.word	3140069
	.word	1967714355
	.word	464440660
	.word	-1663810997
	.word	6321024
	.word	1955972066
	.word	1374419277
	.word	-1550840562
	.word	-2020921182
	.word	598213196
	.word	1592045753
	.word	426211696
	.word	-1710179345
	.word	2003380897
	.word	687945994
	.word	2035835952
	.word	1763012469
	.word	353028848
	.word	376947989
	.word	-2056398772
	.word	-1859466833
	.word	-1763898914
	.word	-1743225828
	.word	-16762810
	.word	2053514094
	.word	-1615698557
	.word	-1911702206
	.word	-370744179
	.word	-2102974773
	.word	1168049766
	.word	-143964666
	.word	-919555236
	.word	-480642088
	.word	1925970827
	.word	164004260
	.word	-284429322
	.word	128177938
	.word	1091487451
	.word	1889841961
	.word	1860007139
	.word	-68807093
	.word	1185492980
	.word	-773591224
	.word	-1119450980
	.word	-1429862016
	.word	1110492163
	.word	864248788
	.word	1167460702
	.word	-321043244
	.word	1328763573
	.word	795104802
	.word	-699483167
	.word	210983668
	.word	176878511
	.word	34263416
	.word	-1657836522
	.word	221613796
	.word	-1165375371
	.word	1906997023
	.word	-1210639574
	.word	1398520405
	.word	-17969984
	.word	1025697735
	.word	1899426909
	.word	1808489910
	.word	-1110375727
	.word	775465053
	.word	-1864673130
	.word	-1058532953
	.word	-686553648
	.word	-292008464
	.word	752279402
	.word	-328970434
	.word	8745717
	.word	-771238043
	.word	-379264601
	.word	1042211273
	.word	1766212245
	.word	1851082820
	.word	824525830
	.word	1225041273
	.word	-1211007417
	.word	393773415
	.word	611032663
	.word	1917489691
	.word	-1790182103
	.word	713398608
	.word	-1450016286
	.word	-445398627
	.word	-1327633959
	.word	211691266
	.word	699915963
	.word	-2028632420
	.word	2076259269
	.word	223183287
	.word	2133735113
	.word	-1414368222
	.word	-1137785982
	.word	986937339
	.word	-1039100557
	.word	989029834
	.word	1662692196
	.word	-909442619
	.word	1398768814
	.word	601223502
	.word	-225291218
	.word	-977254866
	.word	-534548967
	.word	383538015
	.word	-806685177
	.word	1491369139
	.word	1665626258
	.word	440603444
	.word	1331609742
	.word	1071955229
	.word	-1761746596
	.word	-1737623820
	.word	-175519268
	.word	739528297
	.word	-1998935062
	.word	1284730221
	.word	-505233447
	.word	-1750724856
	.word	-539926119
	.word	1432259836
	.word	-2002430011
	.word	2093501962
	.word	1005203721
	.word	560176195
	.word	1021017546
	.word	1279045732
	.word	-692984496
	.word	-1025245019
	.word	-1409261408
	.word	-147118107
	.word	1490513444
	.word	1705857909
	.word	304851773
	.word	1104722185
	.word	-14413986
	.word	-334478963
	.word	-1747574062
	.word	1510339435
	.word	-710210786
	.word	612524487
	.word	-313577332
	.word	-308542635
	.word	-1889748732
	.word	390089551
	.word	-262324461
	.word	-919184836
	.word	-515330828
	.word	1599840064
	.word	1259597851
	.word	858889868
	.word	-815449709
	.word	-1086429281
	.word	2649192
	.word	1467721500
	.word	628938212
	.word	-1525255541
	.word	1722241237
	.word	1051679318
	.word	-1311536412
	.word	-346020779
	.word	247100930
	.word	-1890851355
	.word	92440383
	.word	1609850876
	.word	-1210565318
	.word	-1221434064
	.word	-2122026976
	.word	101206818
	.word	1454228364
	.word	-712684054
	.word	1855602093
	.word	-777336094
	.word	605825506
	.word	2106131685
	.word	-1146448316
	.word	-813654182
	.word	-734977757
	.word	1429429708
	.word	-371466873
	.word	50774263
	.word	224951244
	.word	1678615368
	.word	-1586984483
	.word	-1030226519
	.word	-749819166
	.word	891734785
	.word	-1762875717
	.word	2128115193
	.word	-235453458
	.word	1216472611
	.word	923420870
	.word	2004225527
	.word	-1680126905
	.word	-1911113304
	.word	-255609985
	.word	322766112
	.word	645775481
	.word	-1180720140
	.word	1280925601
	.word	257146534
	.word	-73670441
	.word	-1973029790
	.word	-1304483795
	.word	-1900391920
	.word	-60914424
	.word	-312824157
	.word	-256284749
	.word	-62914271
	.word	-1763187422
	.word	-1830229176
	.word	2043206542
	.word	-300209605
	.word	-584767763
	.word	-2120293249
	.word	-1029008925
	.word	-85735746
	.word	-1092024378
	.word	-1680806790
	.word	1965704299
	.word	431633195
	.word	1135236521
	.word	1247279081
	.word	-2005053489
	.word	-1967261222
	.word	699456022
	.word	-816951327
	.word	323723541
	.word	493219976
	.word	1277243970
	.word	1921929127
	.word	-587899527
	.word	1827239162
	.word	531802312
	.word	-1750028674
	.word	1195456968
	.word	-977556216
	.word	-1479098721
	.word	-438220312
	.word	1760380790
	.word	971497137
	.word	-1959788471
	.word	-1863764517
	.word	-1057208889
	.word	802642460
	.word	-39232324
	.word	-439289100
	.word	1718956282
	.word	2085114865
	.word	472328133
	.word	687576305
	.word	639957567
	.word	120367537
	.word	1356753507
	.word	-381325465
	.word	628190122
	.word	1114938165
	.word	-397841569
	.word	-723090254
	.word	-1093416468
	.word	342658599
	.word	717526252
	.word	-1527734640
	.word	1589038252
	.word	-2103946720
	.word	-1574285929
	.word	336559762
	.word	263513787
	.word	704237089
	.word	-2084981473
	.word	-1299501087
	.word	-642694946
	.word	-1543514717
	.word	773193727
	.word	-1337354458
	.word	-310005481
	.word	-1346149544
	.word	-629088860
	.word	-1041538568
	.word	866149902
	.word	-1638305176
	.word	-1987421793
	.word	-942260921
	.word	-652840521
	.word	163238666
	.word	-1506630035
	.word	251021278
	.word	-2116721951
	.word	577699027
	.word	-1186047101
	.word	1248012157
	.word	195219345
	.word	1760931637
	.word	-809309998
	.word	-1570112156
	.word	903284635
	.word	1896227637
	.word	2060852172
	.word	-1579003450
	.word	-1138259931
	.word	2042318326
	.word	-774588440
	.word	-318599158
	.word	20085630
	.word	-389007542
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 6148
ct_out:
	.zero	6148
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
