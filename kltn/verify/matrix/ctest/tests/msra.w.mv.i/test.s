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
	msra.w.mv.i acc0, acc1, acc2, 0  # msra.w.mv.i acc0, acc1, acc2[0]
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
	msra.w.mv.i acc3, acc2, acc0, 2  # msra.w.mv.i acc3, acc2, acc0[2]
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
	msra.w.mv.i acc3, acc1, acc2, 3  # msra.w.mv.i acc3, acc1, acc2[3]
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
	msra.w.mv.i acc0, acc1, acc2, 1  # msra.w.mv.i acc0, acc1, acc2[1]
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
	msra.w.mv.i acc0, acc1, acc2, 3  # msra.w.mv.i acc0, acc1, acc2[3]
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
	msra.w.mv.i acc1, acc1, acc2, 0  # msra.w.mv.i acc1, acc1, acc2[0]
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
	msra.w.mv.i acc2, acc1, acc2, 1  # msra.w.mv.i acc2, acc1, acc2[1]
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
	msra.w.mv.i acc1, acc0, acc3, 2  # msra.w.mv.i acc1, acc0, acc3[2]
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
	msra.w.mv.i acc0, acc1, acc2, 0  # msra.w.mv.i acc0, acc1, acc2[0]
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
	msra.w.mv.i acc1, acc3, acc0, 0  # msra.w.mv.i acc1, acc3, acc0[0]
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
	.word 0xa453122b  # msra.w.mv.i (s_size = d_size = 00)  [phai bi tu choi]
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
	msra.w.mv.i acc0, acc1, acc2, 4  # msra.w.mv.i acc0, acc1, acc2[4]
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
	.word	1697997657
	.word	-1963796155
	.word	-272147779
	.word	-777263160
	.word	372686086
	.word	-1214115374
	.word	1904047040
	.word	916099910
	.word	-421997860
	.word	645133685
	.word	1342957067
	.word	-125037366
	.word	1970121514
	.word	853865868
	.word	503684742
	.word	-2032346905
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-929943192
	.word	-957103245
	.word	123014892
	.word	1643072451
	.word	1166755264
	.word	1004777226
	.word	-1031016612
	.word	-1636434008
	.word	-643116324
	.word	-1940352330
	.word	-1315899204
	.word	-1630443785
	.word	-1171511650
	.word	436746119
	.word	-502735977
	.word	502291926
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-1350550809
	.word	1207785750
	.word	1152032992
	.word	-1779652478
	.word	-1445775120
	.word	556106804
	.word	-351563092
	.word	2016355770
	.word	-1930482368
	.word	-251364204
	.word	592581926
	.word	-1915462201
	.word	-1150088348
	.word	2054286234
	.word	-197299191
	.word	-1889180139
	.type	d3, @object
	.size	d3, 64
d3:
	.word	-2147483648
	.word	305419896
	.word	-1
	.word	2147483647
	.word	-252645136
	.word	1
	.word	65535
	.word	-65536
	.word	-2147483647
	.word	-559038737
	.word	256
	.word	1073741824
	.word	-1073741824
	.word	252645135
	.word	3
	.word	-2023406815
	.type	d4, @object
	.size	d4, 64
d4:
	.word	0
	.word	1
	.word	2
	.word	3
	.word	4
	.word	5
	.word	8
	.word	16
	.word	31
	.word	1
	.word	7
	.word	12
	.word	3
	.word	30
	.word	0
	.word	15
	.type	d5, @object
	.size	d5, 64
d5:
	.word	1218351137
	.word	1423052644
	.word	-653425266
	.word	-1446556032
	.word	1057943259
	.word	-345833369
	.word	-358776723
	.word	-685926510
	.word	-142540506
	.word	-1066014186
	.word	-1542655791
	.word	-1697512271
	.word	-453856790
	.word	-716806025
	.word	783626005
	.word	-1721121492
	.type	d6, @object
	.size	d6, 64
d6:
	.word	1019522917
	.word	-599825338
	.word	-1832797753
	.word	1476409422
	.word	1677103727
	.word	338402960
	.word	-1907336029
	.word	-536706984
	.word	2084639681
	.word	-1417921936
	.word	238546648
	.word	55619426
	.word	624063444
	.word	1180903128
	.word	-1780613347
	.word	948256135
	.type	d7, @object
	.size	d7, 64
d7:
	.word	1250482497
	.word	222444038
	.word	-336732167
	.word	2138075401
	.word	143147852
	.word	-94917604
	.word	-407543985
	.word	1761547888
	.word	-1383316679
	.word	1127738054
	.word	329740018
	.word	130404804
	.word	-1335055556
	.word	977734750
	.word	-384087940
	.word	1871987534
	.type	d8, @object
	.size	d8, 64
d8:
	.word	-2147483648
	.word	-2147483648
	.word	-2147483648
	.word	-2147483648
	.word	-1
	.word	2147483647
	.word	-2147483647
	.word	305419896
	.word	1
	.word	-1
	.word	-2147483648
	.word	-1515870811
	.word	2147483647
	.word	-1
	.word	1
	.word	-889275714
	.type	d9, @object
	.size	d9, 64
d9:
	.word	0
	.word	31
	.word	32
	.word	33
	.word	63
	.word	-1
	.word	-2147483648
	.word	2147483617
	.word	1
	.word	16
	.word	31
	.word	0
	.word	32
	.word	63
	.word	-32
	.word	5
	.type	d10, @object
	.size	d10, 64
d10:
	.word	-2147483648
	.word	-2147483648
	.word	-2147483648
	.word	-2147483648
	.word	-1
	.word	2147483647
	.word	-2147483647
	.word	305419896
	.word	1
	.word	-1
	.word	-2147483648
	.word	-1515870811
	.word	2147483647
	.word	-1
	.word	1
	.word	-889275714
	.type	d11, @object
	.size	d11, 64
d11:
	.word	0
	.word	31
	.word	32
	.word	33
	.word	63
	.word	-1
	.word	-2147483648
	.word	2147483617
	.word	1
	.word	16
	.word	31
	.word	0
	.word	32
	.word	63
	.word	-32
	.word	5
	.type	d12, @object
	.size	d12, 64
d12:
	.word	111774175
	.word	-1126644440
	.word	572649573
	.word	-624607467
	.word	352341174
	.word	-1858538804
	.word	559147940
	.word	1787010745
	.word	-2042368559
	.word	292353859
	.word	-989089360
	.word	-767867910
	.word	-1628049294
	.word	-656776819
	.word	1792704521
	.word	-1343113164
	.type	d13, @object
	.size	d13, 64
d13:
	.word	1604607109
	.word	-546412629
	.word	-1804849884
	.word	1494209281
	.word	-519981644
	.word	398891444
	.word	-601013112
	.word	-1849177266
	.word	1473410339
	.word	1773555355
	.word	-1835035165
	.word	1550614910
	.word	-1424927364
	.word	-1376074866
	.word	1685386528
	.word	-1568972895
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-1330300873
	.word	-2101291573
	.word	32170614
	.word	1088753961
	.word	-1888999673
	.word	-874968198
	.word	-1926409513
	.word	-1825004479
	.word	796327055
	.word	-483523015
	.word	2100699576
	.word	-1058431949
	.word	1272129295
	.word	17814917
	.word	1705675216
	.word	-1852625599
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-161589567
	.word	-1030290689
	.word	1323529014
	.word	-1567913347
	.word	-1989723928
	.word	-2002625021
	.word	-608426653
	.word	-241266002
	.word	-119733202
	.word	-1780274062
	.word	-2076410971
	.word	76900241
	.word	-1038818872
	.word	1164357223
	.word	754849541
	.word	1232061274
	.type	d16, @object
	.size	d16, 64
d16:
	.word	696044923
	.word	-1488362972
	.word	-1338229245
	.word	394766948
	.word	-2091818055
	.word	-263709122
	.word	-1078828618
	.word	-1161696932
	.word	370590041
	.word	-1633522663
	.word	180064000
	.word	-1483444273
	.word	-1138420151
	.word	-813876771
	.word	2013137161
	.word	-314346043
	.type	d17, @object
	.size	d17, 64
d17:
	.word	1605195204
	.word	-940489884
	.word	256516765
	.word	1414812027
	.word	279057288
	.word	-98796878
	.word	2003955111
	.word	-1630183079
	.word	-597307726
	.word	769178978
	.word	-1653989017
	.word	-411794936
	.word	-247496111
	.word	-1764373097
	.word	-1835717935
	.word	1272647709
	.type	d18, @object
	.size	d18, 64
d18:
	.word	-1747059740
	.word	-1793057004
	.word	2100467825
	.word	525314117
	.word	-824513319
	.word	264220473
	.word	-1743460904
	.word	620805686
	.word	1259392262
	.word	-1515833219
	.word	1803424511
	.word	-436280251
	.word	-1978903718
	.word	-553166655
	.word	1651650640
	.word	-1605292498
	.type	d19, @object
	.size	d19, 64
d19:
	.word	1070129852
	.word	-943503898
	.word	610958351
	.word	-770118831
	.word	-1958168006
	.word	-663777720
	.word	-2092594618
	.word	-1260254290
	.word	1563045735
	.word	1341246190
	.word	-1625749016
	.word	-2094382226
	.word	232184249
	.word	875655296
	.word	323613997
	.word	-1995264731
	.type	d20, @object
	.size	d20, 64
d20:
	.word	441030925
	.word	-1160224395
	.word	1468012756
	.word	-287431944
	.word	1966166462
	.word	-276349949
	.word	-783210220
	.word	-393893907
	.word	-787093053
	.word	1050988416
	.word	1246225072
	.word	-1711967486
	.word	265271963
	.word	980186492
	.word	1111079247
	.word	796203882
	.type	d21, @object
	.size	d21, 64
d21:
	.word	1450613843
	.word	-253444088
	.word	1399744575
	.word	2028957841
	.word	-1647075443
	.word	-368280461
	.word	-1441118229
	.word	-2140335068
	.word	-75609314
	.word	-1033429010
	.word	1500923438
	.word	978763883
	.word	-765558666
	.word	-83178547
	.word	-1408582291
	.word	147929683
	.type	d22, @object
	.size	d22, 64
d22:
	.word	1191014960
	.word	353404572
	.word	-396337388
	.word	-1895807648
	.word	-248110162
	.word	1160085433
	.word	-1517162439
	.word	604960356
	.word	-532942652
	.word	674874517
	.word	605879353
	.word	-757038041
	.word	910655085
	.word	1598028488
	.word	262260486
	.word	-304783624
	.type	d23, @object
	.size	d23, 64
d23:
	.word	1549521528
	.word	978104276
	.word	-2103032686
	.word	682113495
	.word	516775691
	.word	-1817093952
	.word	1217118560
	.word	247892738
	.word	-1499952468
	.word	1356594417
	.word	-1301992628
	.word	-1002619140
	.word	-1859019326
	.word	241863122
	.word	1734174588
	.word	382485826
	.type	d24, @object
	.size	d24, 64
d24:
	.word	-1599125418
	.word	-1904037151
	.word	1490289955
	.word	-1964264282
	.word	-400110749
	.word	544838867
	.word	1673051418
	.word	73136236
	.word	-1383689940
	.word	-172055970
	.word	-1946726864
	.word	1918609731
	.word	1676244225
	.word	-1041918535
	.word	714526836
	.word	-1672874705
	.type	d25, @object
	.size	d25, 64
d25:
	.word	-954987216
	.word	1343997874
	.word	1220935850
	.word	-1567289391
	.word	-1174735139
	.word	-1202383217
	.word	-982444288
	.word	591252875
	.word	1196183616
	.word	1144709544
	.word	-874051270
	.word	1494414645
	.word	-1308946055
	.word	-1165760310
	.word	1098988976
	.word	240663556
	.type	d26, @object
	.size	d26, 64
d26:
	.word	-1689433767
	.word	1826206377
	.word	1785107097
	.word	-1660015993
	.word	1631414364
	.word	-543282139
	.word	-483666782
	.word	-1757445835
	.word	-1183158205
	.word	-434473900
	.word	-1609063548
	.word	-59403728
	.word	-888310750
	.word	851890503
	.word	-1594008317
	.word	1320869065
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 6148
ct_out:
	.zero	6148
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
