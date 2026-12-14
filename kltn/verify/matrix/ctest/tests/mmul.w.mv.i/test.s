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
# 59 "test.c" 1
	# ---- CASE 01 [normal]
# 0 "" 2
 #NO_APP
	lui	s0,%hi(.LANCHOR0)
	addi	a1,s0,%lo(.LANCHOR0)
	li	a0,5
	call	ct_set
	addi	s0,s0,%lo(.LANCHOR0)
	addi	a1,s0,64
	li	a0,6
	call	ct_set
	addi	a1,s0,128
	li	a0,4
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 64 "test.c" 1
	msettilemi 4
# 0 "" 2
# 66 "test.c" 1
	msettileni 4
# 0 "" 2
# 68 "test.c" 1
	msettileki 4
# 0 "" 2
# 70 "test.c" 1
	mmul.w.mv.i acc0, acc1, acc2, 0  # mmul.w.mv.i acc0, acc1, acc2[0]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4)
	addi	a0,a0,%lo(ct_out+4)
	call	ct_dump
	lui	s5,%hi(ct_out)
	addi	s5,s5,%lo(ct_out)
	li	a5,1
	sw	a5,0(s5)
 #APP
# 75 "test.c" 1
	# ---- CASE 02 [normal]
# 0 "" 2
 #NO_APP
	li	a0,6
	addi	a1,s0,192
	call	ct_set
	addi	a1,s0,256
	li	a0,4
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 79 "test.c" 1
	msettilemi 4
# 0 "" 2
# 81 "test.c" 1
	msettileni 4
# 0 "" 2
# 83 "test.c" 1
	msettileki 4
# 0 "" 2
# 85 "test.c" 1
	mmul.w.mv.i acc3, acc2, acc0, 2  # mmul.w.mv.i acc3, acc2, acc0[2]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+516)
	addi	a0,a0,%lo(ct_out+516)
	call	ct_dump
	li	a5,2
	sw	a5,0(s5)
 #APP
# 90 "test.c" 1
	# ---- CASE 03 [normal]
# 0 "" 2
 #NO_APP
	li	a0,5
	addi	a1,s0,320
	call	ct_set
	addi	a1,s0,384
	li	a0,6
	call	ct_set
	addi	a1,s0,448
	li	a0,7
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 95 "test.c" 1
	msettilemi 2
# 0 "" 2
# 97 "test.c" 1
	msettileni 3
# 0 "" 2
# 99 "test.c" 1
	msettileki 4
# 0 "" 2
# 101 "test.c" 1
	mmul.w.mv.i acc3, acc1, acc2, 3  # mmul.w.mv.i acc3, acc1, acc2[3]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1028)
	addi	a0,a0,%lo(ct_out+1028)
	call	ct_dump
	li	a5,3
	sw	a5,0(s5)
 #APP
# 106 "test.c" 1
	# ---- CASE 04 [edge]
# 0 "" 2
 #NO_APP
	li	a0,5
	addi	a1,s0,512
	call	ct_set
	addi	a1,s0,576
	li	a0,6
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 110 "test.c" 1
	msettilemi 4
# 0 "" 2
# 112 "test.c" 1
	msettileni 4
# 0 "" 2
# 114 "test.c" 1
	msettileki 4
# 0 "" 2
# 116 "test.c" 1
	mmul.w.mv.i acc0, acc1, acc2, 1  # mmul.w.mv.i acc0, acc1, acc2[1]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1540)
	addi	a0,a0,%lo(ct_out+1540)
	li	s3,4
	call	ct_dump
	sw	s3,0(s5)
 #APP
# 121 "test.c" 1
	# ---- CASE 05 [edge]
# 0 "" 2
 #NO_APP
	li	a0,5
	addi	a1,s0,640
	call	ct_set
	addi	a1,s0,704
	li	a0,6
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 125 "test.c" 1
	msettilemi 4
# 0 "" 2
# 127 "test.c" 1
	msettileni 4
# 0 "" 2
# 129 "test.c" 1
	msettileki 4
# 0 "" 2
# 131 "test.c" 1
	mmul.w.mv.i acc0, acc1, acc2, 3  # mmul.w.mv.i acc0, acc1, acc2[3]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	li	s1,5
	call	ct_dump
	sw	s1,0(s5)
 #APP
# 136 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,768
	mv	a0,s1
	call	ct_set
	addi	a1,s0,832
	li	a0,6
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
	msettileki 4
# 0 "" 2
# 146 "test.c" 1
	mmul.w.mv.i acc1, acc1, acc2, 0  # mmul.w.mv.i acc1, acc1, acc2[0]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2564)
	addi	a0,a0,%lo(ct_out+2564)
	li	s2,6
	call	ct_dump
	sw	s2,0(s5)
 #APP
# 151 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,896
	mv	a0,s1
	call	ct_set
	addi	a1,s0,960
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 155 "test.c" 1
	msettilemi 4
# 0 "" 2
# 157 "test.c" 1
	msettileni 4
# 0 "" 2
# 159 "test.c" 1
	msettileki 4
# 0 "" 2
# 161 "test.c" 1
	mmul.w.mv.i acc2, acc1, acc2, 1  # mmul.w.mv.i acc2, acc1, acc2[1]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3076)
	addi	a0,a0,%lo(ct_out+3076)
	li	s4,7
	call	ct_dump
	sw	s4,0(s5)
 #APP
# 166 "test.c" 1
	# ---- CASE 08 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,1024
	mv	a0,s3
	call	ct_set
	addi	a1,s0,1088
	mv	a0,s4
	call	ct_set
	addi	a1,s0,1152
	mv	a0,s1
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 171 "test.c" 1
	msettilemi 1
# 0 "" 2
# 173 "test.c" 1
	msettileni 1
# 0 "" 2
# 175 "test.c" 1
	msettileki 4
# 0 "" 2
# 177 "test.c" 1
	mmul.w.mv.i acc1, acc0, acc3, 2  # mmul.w.mv.i acc1, acc0, acc3[2]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3588)
	addi	a0,a0,%lo(ct_out+3588)
	call	ct_dump
	li	a5,8
	sw	a5,0(s5)
 #APP
# 182 "test.c" 1
	# ---- CASE 09 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,1216
	mv	a0,s1
	call	ct_set
	addi	a1,s0,1280
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 186 "test.c" 1
	msettilemi 0
# 0 "" 2
# 188 "test.c" 1
	msettileni 4
# 0 "" 2
# 190 "test.c" 1
	msettileki 4
# 0 "" 2
# 192 "test.c" 1
	mmul.w.mv.i acc0, acc1, acc2, 0  # mmul.w.mv.i acc0, acc1, acc2[0]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4100)
	addi	a0,a0,%lo(ct_out+4100)
	call	ct_dump
	li	a5,9
	sw	a5,0(s5)
 #APP
# 197 "test.c" 1
	# ---- CASE 10 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s4
	addi	a1,s0,1344
	call	ct_set
	mv	a0,s3
	addi	a1,s0,1408
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 201 "test.c" 1
	msettilemi 7
# 0 "" 2
# 203 "test.c" 1
	msettileni 9
# 0 "" 2
# 205 "test.c" 1
	msettileki 4
# 0 "" 2
# 207 "test.c" 1
	mmul.w.mv.i acc1, acc3, acc0, 0  # mmul.w.mv.i acc1, acc3, acc0[0]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4612)
	addi	a0,a0,%lo(ct_out+4612)
	call	ct_dump
	li	a5,10
	sw	a5,0(s5)
 #APP
# 212 "test.c" 1
	# ---- CASE 11 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,1472
	mv	a0,s1
	call	ct_set
	addi	a1,s0,1536
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 216 "test.c" 1
	msettilemi 4
# 0 "" 2
# 218 "test.c" 1
	msettileni 4
# 0 "" 2
# 220 "test.c" 1
	msettileki 4
# 0 "" 2
# 222 "test.c" 1
	.word 0x2453122b  # mmul.w.mv.i (s_size = d_size = 00)  [phai bi tu choi]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+5124)
	addi	a0,a0,%lo(ct_out+5124)
	call	ct_dump
	li	a5,11
	sw	a5,0(s5)
 #APP
# 227 "test.c" 1
	# ---- CASE 12 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s1
	addi	a1,s0,1600
	call	ct_set
	addi	a1,s0,1664
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 231 "test.c" 1
	msettilemi 4
# 0 "" 2
# 233 "test.c" 1
	msettileni 4
# 0 "" 2
# 235 "test.c" 1
	msettileki 4
# 0 "" 2
# 237 "test.c" 1
	mmul.w.mv.i acc0, acc1, acc2, 4  # mmul.w.mv.i acc0, acc1, acc2[4]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+5636)
	addi	a0,a0,%lo(ct_out+5636)
	call	ct_dump
	lw	ra,28(sp)
	lw	s0,24(sp)
	li	a5,12
	sw	a5,0(s5)
	lw	s1,20(sp)
	lw	s2,16(sp)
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
	.type	d0, @object
	.size	d0, 64
d0:
	.word	-534746884
	.word	-11271493
	.word	-1395945833
	.word	-2107146904
	.word	621446849
	.word	-470796718
	.word	780055426
	.word	1920100727
	.word	701528153
	.word	1596338289
	.word	1824204891
	.word	-1971918679
	.word	-1155719744
	.word	613329729
	.word	-1082642406
	.word	1697750186
	.type	d1, @object
	.size	d1, 64
d1:
	.word	1643689816
	.word	664533223
	.word	-457021432
	.word	1010625296
	.word	1049557991
	.word	747097100
	.word	-934292526
	.word	-1912425408
	.word	-1877158522
	.word	-309973667
	.word	1871416032
	.word	-282593783
	.word	745001299
	.word	-1867847707
	.word	-13150077
	.word	-569310896
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-1814028446
	.word	-1730027838
	.word	1877896073
	.word	-682225096
	.word	-1771248752
	.word	375397548
	.word	-516844926
	.word	-672412063
	.word	-2015240656
	.word	1725364254
	.word	1016836079
	.word	74382056
	.word	-2060617140
	.word	1432919489
	.word	1150253735
	.word	712473096
	.type	d3, @object
	.size	d3, 64
d3:
	.word	10
	.word	20
	.word	30
	.word	40
	.word	-5
	.word	-15
	.word	25
	.word	35
	.word	1000
	.word	-2000
	.word	3000
	.word	-4000
	.word	7
	.word	0
	.word	-1
	.word	123456
	.type	d4, @object
	.size	d4, 64
d4:
	.word	1
	.word	2
	.word	3
	.word	4
	.word	5
	.word	-6
	.word	7
	.word	-8
	.word	100
	.word	200
	.word	-300
	.word	400
	.word	-7
	.word	9
	.word	1
	.word	-654321
	.type	d5, @object
	.size	d5, 64
d5:
	.word	-412401383
	.word	-603347842
	.word	1862254190
	.word	-390794124
	.word	1382457681
	.word	-705814395
	.word	-1837074513
	.word	894797475
	.word	-1440356228
	.word	566284569
	.word	-1781346730
	.word	-12826404
	.word	-1359755368
	.word	-1373147743
	.word	708139677
	.word	1575716070
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-884288821
	.word	-493467805
	.word	1857445598
	.word	-2009603007
	.word	2143253490
	.word	1888412398
	.word	13808663
	.word	1309053243
	.word	2133768523
	.word	1726778495
	.word	-1993789872
	.word	-1481784880
	.word	-1881509404
	.word	1998791668
	.word	-57480507
	.word	-1996215149
	.type	d7, @object
	.size	d7, 64
d7:
	.word	61496665
	.word	2053564504
	.word	-1906361788
	.word	-583058340
	.word	848989683
	.word	-358519652
	.word	-1946208227
	.word	1321134601
	.word	-1854596530
	.word	-1403586212
	.word	1201043960
	.word	-2026373411
	.word	-2101642657
	.word	238842071
	.word	1428721611
	.word	2012256503
	.type	d8, @object
	.size	d8, 64
d8:
	.word	2147483647
	.word	-2147483648
	.word	-1
	.word	0
	.word	2147483647
	.word	-2147483648
	.word	-1
	.word	0
	.word	1
	.word	-2
	.word	2147483647
	.word	-2147483648
	.word	2147483646
	.word	-2147483647
	.word	65535
	.word	-65536
	.type	d9, @object
	.size	d9, 64
d9:
	.word	1
	.word	-1
	.word	1
	.word	-1
	.word	2147483647
	.word	-2147483648
	.word	-2147483648
	.word	2147483647
	.word	-2147483648
	.word	2147483647
	.word	-1
	.word	-2147483648
	.word	2
	.word	-2
	.word	65536
	.word	65536
	.type	d10, @object
	.size	d10, 64
d10:
	.word	2147483647
	.word	-2147483648
	.word	-1
	.word	0
	.word	2147483647
	.word	-2147483648
	.word	-1
	.word	0
	.word	1
	.word	-2
	.word	2147483647
	.word	-2147483648
	.word	2147483646
	.word	-2147483647
	.word	65535
	.word	-65536
	.type	d11, @object
	.size	d11, 64
d11:
	.word	1
	.word	-1
	.word	1
	.word	-1
	.word	2147483647
	.word	-2147483648
	.word	-2147483648
	.word	2147483647
	.word	-2147483648
	.word	2147483647
	.word	-1
	.word	-2147483648
	.word	2
	.word	-2
	.word	65536
	.word	65536
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-205428025
	.word	1438830458
	.word	-1349801161
	.word	1829177236
	.word	1403363301
	.word	-883339204
	.word	1082612075
	.word	1526106658
	.word	-192536090
	.word	868764588
	.word	-1391182375
	.word	-919483717
	.word	-630377131
	.word	-134184770
	.word	872391091
	.word	1641723364
	.type	d13, @object
	.size	d13, 64
d13:
	.word	44922231
	.word	1889461022
	.word	-2167854
	.word	965840749
	.word	-1511431265
	.word	-353924867
	.word	-1227842746
	.word	1506950795
	.word	1719087060
	.word	-1898615649
	.word	-1747384307
	.word	-1015722846
	.word	712568618
	.word	-223798627
	.word	-453762839
	.word	910680521
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-1931308876
	.word	105416543
	.word	-279373102
	.word	-1258476706
	.word	1589741097
	.word	1214556817
	.word	249614813
	.word	1324293799
	.word	1471956738
	.word	1740513387
	.word	1987416918
	.word	-1181201401
	.word	-1191897477
	.word	-642495195
	.word	1861118017
	.word	1637517660
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-1885757601
	.word	-290810612
	.word	1202321119
	.word	1834141962
	.word	1037741667
	.word	96851031
	.word	1669481241
	.word	1537008033
	.word	1491446971
	.word	-144513523
	.word	-1469187801
	.word	2068459663
	.word	1616461016
	.word	442362504
	.word	-262701785
	.word	-1187321108
	.type	d16, @object
	.size	d16, 64
d16:
	.word	1244930710
	.word	1568518009
	.word	-614590402
	.word	-1587387110
	.word	1377948255
	.word	1396180233
	.word	665675156
	.word	155665759
	.word	983645606
	.word	488245058
	.word	82984415
	.word	-1120497520
	.word	-1318370314
	.word	-532132129
	.word	623718770
	.word	1614741830
	.type	d17, @object
	.size	d17, 64
d17:
	.word	2086558869
	.word	-1365373128
	.word	652193342
	.word	-805720257
	.word	-1091613871
	.word	1477610519
	.word	911732538
	.word	-1199609531
	.word	568967860
	.word	1203554511
	.word	193972078
	.word	159577951
	.word	1872652616
	.word	1364696284
	.word	-82333261
	.word	-682647921
	.type	d18, @object
	.size	d18, 64
d18:
	.word	-1792038451
	.word	-1699668639
	.word	918518485
	.word	-96395264
	.word	1794112579
	.word	1616068206
	.word	-369483966
	.word	-272234709
	.word	1126900184
	.word	1040651049
	.word	884404719
	.word	-1219345461
	.word	104149958
	.word	-449865876
	.word	203166732
	.word	1849493733
	.type	d19, @object
	.size	d19, 64
d19:
	.word	1303840806
	.word	-1864113450
	.word	1131711521
	.word	-1209959642
	.word	581218950
	.word	-2137771656
	.word	-1069022688
	.word	750497457
	.word	1084971723
	.word	-497729084
	.word	701837631
	.word	453240580
	.word	-748663503
	.word	1296549976
	.word	177758105
	.word	-1655666154
	.type	d20, @object
	.size	d20, 64
d20:
	.word	-1651648716
	.word	-2087592122
	.word	-336687366
	.word	-1677589749
	.word	1034420279
	.word	825930086
	.word	2034543977
	.word	-1980187924
	.word	-2023756674
	.word	-1467133394
	.word	744666121
	.word	1230687625
	.word	1979130601
	.word	-828807019
	.word	-696396477
	.word	-1603267542
	.type	d21, @object
	.size	d21, 64
d21:
	.word	824849362
	.word	-1148203859
	.word	-1590804717
	.word	-1587844485
	.word	1869680304
	.word	1962447099
	.word	5503339
	.word	-102115449
	.word	141414826
	.word	-676457058
	.word	1591470170
	.word	1582538535
	.word	-690817060
	.word	1011459375
	.word	-7313300
	.word	-1505005219
	.type	d22, @object
	.size	d22, 64
d22:
	.word	-1025593192
	.word	-2049759734
	.word	-183495596
	.word	-1920396868
	.word	2142745302
	.word	1951186879
	.word	603597332
	.word	-1444170126
	.word	851944700
	.word	1157967833
	.word	-664264806
	.word	2098438904
	.word	437457490
	.word	-470400968
	.word	-1631942859
	.word	122174149
	.type	d23, @object
	.size	d23, 64
d23:
	.word	645906429
	.word	1392023026
	.word	1373259861
	.word	893333638
	.word	-1197475179
	.word	-1404454919
	.word	1459018475
	.word	1062942119
	.word	781855352
	.word	-1246605802
	.word	41104442
	.word	656766153
	.word	1214602948
	.word	1445910063
	.word	-587925876
	.word	-1779591241
	.type	d24, @object
	.size	d24, 64
d24:
	.word	-361421296
	.word	-2132013473
	.word	1780495883
	.word	1465349718
	.word	1071549162
	.word	1681037096
	.word	1400799857
	.word	1629879939
	.word	-1749577232
	.word	-1007548182
	.word	-634691986
	.word	-1320436640
	.word	601416506
	.word	678168418
	.word	-980962497
	.word	-1896113633
	.type	d25, @object
	.size	d25, 64
d25:
	.word	1280607151
	.word	1183117938
	.word	38406430
	.word	-1704312526
	.word	-20138873
	.word	1620488118
	.word	1560020472
	.word	2040636269
	.word	182974468
	.word	-1091307815
	.word	-131371850
	.word	-500993935
	.word	-1445733745
	.word	-1684316045
	.word	-1872100722
	.word	-1840687227
	.type	d26, @object
	.size	d26, 64
d26:
	.word	1212185961
	.word	-1708028832
	.word	1677745814
	.word	-1636740137
	.word	1541915416
	.word	-1689495510
	.word	1812678121
	.word	727766986
	.word	1026423834
	.word	405851137
	.word	-66703668
	.word	-1327182422
	.word	-1336566742
	.word	1300369237
	.word	389070084
	.word	-1580204086
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 6148
ct_out:
	.zero	6148
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
