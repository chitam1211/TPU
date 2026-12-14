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
# 52 "test.c" 1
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
# 57 "test.c" 1
	msettilemi 4
# 0 "" 2
# 59 "test.c" 1
	msettileni 4
# 0 "" 2
# 61 "test.c" 1
	msettileki 4
# 0 "" 2
# 63 "test.c" 1
	mmax.w.mm acc0, acc1, acc2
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
# 68 "test.c" 1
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
# 72 "test.c" 1
	msettilemi 4
# 0 "" 2
# 74 "test.c" 1
	msettileni 4
# 0 "" 2
# 76 "test.c" 1
	msettileki 4
# 0 "" 2
# 78 "test.c" 1
	mmax.w.mm acc3, acc2, acc0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+516)
	addi	a0,a0,%lo(ct_out+516)
	call	ct_dump
	li	a5,2
	sw	a5,0(s5)
 #APP
# 83 "test.c" 1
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
# 88 "test.c" 1
	msettilemi 3
# 0 "" 2
# 90 "test.c" 1
	msettileni 2
# 0 "" 2
# 92 "test.c" 1
	msettileki 4
# 0 "" 2
# 94 "test.c" 1
	mmax.w.mm acc3, acc1, acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1028)
	addi	a0,a0,%lo(ct_out+1028)
	call	ct_dump
	li	a5,3
	sw	a5,0(s5)
 #APP
# 99 "test.c" 1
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
# 103 "test.c" 1
	msettilemi 4
# 0 "" 2
# 105 "test.c" 1
	msettileni 4
# 0 "" 2
# 107 "test.c" 1
	msettileki 4
# 0 "" 2
# 109 "test.c" 1
	mmax.w.mm acc0, acc1, acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1540)
	addi	a0,a0,%lo(ct_out+1540)
	li	s3,4
	call	ct_dump
	sw	s3,0(s5)
 #APP
# 114 "test.c" 1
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
# 118 "test.c" 1
	msettilemi 4
# 0 "" 2
# 120 "test.c" 1
	msettileni 4
# 0 "" 2
# 122 "test.c" 1
	msettileki 4
# 0 "" 2
# 124 "test.c" 1
	mmax.w.mm acc1, acc1, acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	li	s1,5
	call	ct_dump
	sw	s1,0(s5)
 #APP
# 129 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	li	a0,6
	addi	a1,s0,768
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 132 "test.c" 1
	msettilemi 4
# 0 "" 2
# 134 "test.c" 1
	msettileni 4
# 0 "" 2
# 136 "test.c" 1
	msettileki 4
# 0 "" 2
# 138 "test.c" 1
	mmax.w.mm acc2, acc2, acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2564)
	addi	a0,a0,%lo(ct_out+2564)
	li	s2,6
	call	ct_dump
	sw	s2,0(s5)
 #APP
# 143 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,832
	mv	a0,s3
	call	ct_set
	addi	a1,s0,896
	li	a0,7
	call	ct_set
	addi	a1,s0,960
	mv	a0,s1
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 148 "test.c" 1
	msettilemi 1
# 0 "" 2
# 150 "test.c" 1
	msettileni 1
# 0 "" 2
# 152 "test.c" 1
	msettileki 4
# 0 "" 2
# 154 "test.c" 1
	mmax.w.mm acc1, acc0, acc3
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3076)
	addi	a0,a0,%lo(ct_out+3076)
	li	s4,7
	call	ct_dump
	sw	s4,0(s5)
 #APP
# 159 "test.c" 1
	# ---- CASE 08 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,1024
	mv	a0,s1
	call	ct_set
	addi	a1,s0,1088
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 163 "test.c" 1
	msettilemi 0
# 0 "" 2
# 165 "test.c" 1
	msettileni 4
# 0 "" 2
# 167 "test.c" 1
	msettileki 4
# 0 "" 2
# 169 "test.c" 1
	mmax.w.mm acc0, acc1, acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3588)
	addi	a0,a0,%lo(ct_out+3588)
	call	ct_dump
	li	a5,8
	sw	a5,0(s5)
 #APP
# 174 "test.c" 1
	# ---- CASE 09 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s4
	addi	a1,s0,1152
	call	ct_set
	mv	a0,s3
	addi	a1,s0,1216
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 178 "test.c" 1
	msettilemi 7
# 0 "" 2
# 180 "test.c" 1
	msettileni 9
# 0 "" 2
# 182 "test.c" 1
	msettileki 4
# 0 "" 2
# 184 "test.c" 1
	mmax.w.mm acc1, acc3, acc0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4100)
	addi	a0,a0,%lo(ct_out+4100)
	call	ct_dump
	li	a5,9
	sw	a5,0(s5)
 #APP
# 189 "test.c" 1
	# ---- CASE 10 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s1
	addi	a1,s0,1280
	call	ct_set
	addi	a1,s0,1344
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 193 "test.c" 1
	msettilemi 4
# 0 "" 2
# 195 "test.c" 1
	msettileni 4
# 0 "" 2
# 197 "test.c" 1
	msettileki 4
# 0 "" 2
# 199 "test.c" 1
	.word 0x47d3122b  # mmax.w.mm (s_size = d_size = 00)  [phai bi tu choi]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4612)
	addi	a0,a0,%lo(ct_out+4612)
	call	ct_dump
	lw	ra,28(sp)
	lw	s0,24(sp)
	li	a5,10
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
	.word	-373837284
	.word	449402562
	.word	1836625485
	.word	1686424789
	.word	1366540519
	.word	-1816667137
	.word	-1730213482
	.word	-847585652
	.word	-391417112
	.word	1145507328
	.word	-641620166
	.word	1819702909
	.word	-1617754272
	.word	-501084118
	.word	-1611408358
	.word	-320583243
	.type	d1, @object
	.size	d1, 64
d1:
	.word	1354353760
	.word	-1951962952
	.word	1167529386
	.word	1581365777
	.word	-34448011
	.word	889257901
	.word	-706333214
	.word	997794966
	.word	1268579068
	.word	-338322249
	.word	1328263263
	.word	1942685695
	.word	-1157153667
	.word	825667988
	.word	-3003901
	.word	956760221
	.type	d2, @object
	.size	d2, 64
d2:
	.word	1857346413
	.word	-706423726
	.word	-1338963885
	.word	-1681328926
	.word	657471537
	.word	-10147750
	.word	-920547834
	.word	-1107635379
	.word	-436538899
	.word	154902115
	.word	2051964554
	.word	965867458
	.word	-1021915989
	.word	-74303998
	.word	-1666330298
	.word	-21255165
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
	.word	-2068891469
	.word	-935258741
	.word	561413182
	.word	851666354
	.word	-1930862118
	.word	1723372556
	.word	2107749061
	.word	1038581825
	.word	928069392
	.word	693905545
	.word	1850421871
	.word	1667893376
	.word	400945071
	.word	1595843970
	.word	1381082848
	.word	303228685
	.type	d6, @object
	.size	d6, 64
d6:
	.word	1018039797
	.word	-1523278357
	.word	-255234875
	.word	242447040
	.word	-976668887
	.word	611046315
	.word	844619022
	.word	-2006111694
	.word	-997965262
	.word	182763768
	.word	267756089
	.word	1841924678
	.word	2025550239
	.word	279262059
	.word	-2084492268
	.word	1095807905
	.type	d7, @object
	.size	d7, 64
d7:
	.word	1596411048
	.word	1039812170
	.word	1806391066
	.word	424597254
	.word	-1268263619
	.word	-481415509
	.word	-985355726
	.word	-441597457
	.word	703440979
	.word	-1785239081
	.word	-856779729
	.word	165018532
	.word	-1394049704
	.word	-1566185554
	.word	1461603825
	.word	-120080183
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
	.word	-663778930
	.word	876141470
	.word	1864240869
	.word	1287085030
	.word	-203001096
	.word	1127422355
	.word	-2076091510
	.word	739054574
	.word	-330168610
	.word	93995752
	.word	-2001300494
	.word	-610046185
	.word	-2146216705
	.word	-402234028
	.word	-974132966
	.word	-709329794
	.type	d11, @object
	.size	d11, 64
d11:
	.word	888269745
	.word	-359890708
	.word	-595346653
	.word	633285253
	.word	264202861
	.word	1090470299
	.word	-1854157700
	.word	-75288333
	.word	-380113091
	.word	950857877
	.word	208411204
	.word	-799050014
	.word	851530078
	.word	-1204471903
	.word	-1113832441
	.word	-189340696
	.type	d12, @object
	.size	d12, 64
d12:
	.word	633316522
	.word	254333346
	.word	-1437015496
	.word	568871976
	.word	-636784046
	.word	-328120904
	.word	-1711066448
	.word	-93783589
	.word	-1413474997
	.word	-1588495481
	.word	-889590055
	.word	1085249234
	.word	1794784329
	.word	490540087
	.word	405731050
	.word	-2055967824
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-1116992601
	.word	2079547570
	.word	381959050
	.word	301238283
	.word	263929284
	.word	-1240215159
	.word	-1182525847
	.word	-895912620
	.word	-1567658393
	.word	995485290
	.word	287289870
	.word	-353720329
	.word	-636254390
	.word	1506834655
	.word	-2095789408
	.word	1696872330
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-656477649
	.word	-260324904
	.word	1858072309
	.word	-1058473803
	.word	-1465835756
	.word	1026012709
	.word	1949215882
	.word	-1133259174
	.word	2010946365
	.word	2081186502
	.word	-782897714
	.word	206728465
	.word	-1122065986
	.word	1658240202
	.word	1359743930
	.word	478441763
	.type	d15, @object
	.size	d15, 64
d15:
	.word	1325690383
	.word	-613018525
	.word	-535469472
	.word	554464441
	.word	-937681097
	.word	714378288
	.word	1069941639
	.word	2113842936
	.word	-909296557
	.word	1382311364
	.word	1939785967
	.word	-182030387
	.word	277962586
	.word	1597327308
	.word	-81555842
	.word	2116131068
	.type	d16, @object
	.size	d16, 64
d16:
	.word	757980236
	.word	-1709701984
	.word	1724824042
	.word	-16475965
	.word	-413062364
	.word	1192855881
	.word	1360957504
	.word	785987198
	.word	-47560177
	.word	1808013581
	.word	-1898846997
	.word	298715846
	.word	-1054085172
	.word	844604047
	.word	1801010752
	.word	9219683
	.type	d17, @object
	.size	d17, 64
d17:
	.word	2056590428
	.word	1999525523
	.word	2074970075
	.word	1983280339
	.word	858903984
	.word	1281321336
	.word	-1122173620
	.word	1817307500
	.word	1686270904
	.word	-262466778
	.word	735594824
	.word	1247974424
	.word	-987883944
	.word	2030047787
	.word	1165011747
	.word	645819523
	.type	d18, @object
	.size	d18, 64
d18:
	.word	1570250701
	.word	1437784384
	.word	-60681429
	.word	2059412312
	.word	1286221222
	.word	1055826655
	.word	-505374394
	.word	-1226377905
	.word	87218918
	.word	217316081
	.word	132738359
	.word	1223468059
	.word	1772489609
	.word	300463310
	.word	-1346818226
	.word	1357856060
	.type	d19, @object
	.size	d19, 64
d19:
	.word	459627895
	.word	-1876474178
	.word	431988497
	.word	493270471
	.word	208799296
	.word	-1970514804
	.word	-993026728
	.word	1877323684
	.word	-1852625078
	.word	1781790473
	.word	-826664014
	.word	586840219
	.word	-889856086
	.word	-1502502631
	.word	2099575801
	.word	1795500527
	.type	d20, @object
	.size	d20, 64
d20:
	.word	1712634175
	.word	-110276183
	.word	-1102535252
	.word	-850165262
	.word	-2056749842
	.word	835011580
	.word	1837698435
	.word	941151579
	.word	1527990342
	.word	-879796226
	.word	-224299172
	.word	-1598606090
	.word	-404520777
	.word	287116539
	.word	1564811833
	.word	462511466
	.type	d21, @object
	.size	d21, 64
d21:
	.word	1092039992
	.word	1526579526
	.word	-1391307154
	.word	-1646423185
	.word	1314517764
	.word	-1098310369
	.word	574430623
	.word	-1767253732
	.word	-416695521
	.word	-166998410
	.word	-1747321076
	.word	462870059
	.word	2122546937
	.word	-1365221247
	.word	329085239
	.word	-1143749058
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5124
ct_out:
	.zero	5124
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
