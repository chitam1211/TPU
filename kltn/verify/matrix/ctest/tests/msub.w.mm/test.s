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
	msub.w.mm acc0, acc1, acc2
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
	msub.w.mm acc3, acc2, acc0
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
	msub.w.mm acc3, acc1, acc2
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
	msub.w.mm acc0, acc1, acc2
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
	msub.w.mm acc1, acc1, acc2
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
	msub.w.mm acc2, acc2, acc2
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
	msub.w.mm acc1, acc0, acc3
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
	msub.w.mm acc0, acc1, acc2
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
	msub.w.mm acc1, acc3, acc0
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
	.word 0x17d3122b  # msub.w.mm (s_size = d_size = 00)  [phai bi tu choi]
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
	.word	2108158410
	.word	1814020642
	.word	43048044
	.word	414164883
	.word	-256672104
	.word	1407304760
	.word	-990535822
	.word	780246252
	.word	-738718899
	.word	-849633062
	.word	-112279400
	.word	-1521204193
	.word	361244365
	.word	-337355495
	.word	-179095261
	.word	633833548
	.type	d1, @object
	.size	d1, 64
d1:
	.word	1314713333
	.word	-1348654517
	.word	-1197733300
	.word	-1916862473
	.word	710860382
	.word	-1812564993
	.word	2106788563
	.word	-83779955
	.word	321579331
	.word	417817295
	.word	491197245
	.word	-179966461
	.word	-2023113585
	.word	-243797185
	.word	975736613
	.word	-702575004
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-766574544
	.word	-1068009865
	.word	-2097060111
	.word	1085613010
	.word	-927246392
	.word	-262892976
	.word	306880562
	.word	-1110032534
	.word	529545104
	.word	-497218654
	.word	109474610
	.word	2012159496
	.word	-602250343
	.word	286852824
	.word	-999023303
	.word	-1625780787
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
	.word	1914484883
	.word	-1477475070
	.word	-1130579976
	.word	1368144158
	.word	337407490
	.word	321113686
	.word	1281995968
	.word	1197969289
	.word	-1309256447
	.word	-136465103
	.word	2019338000
	.word	338612717
	.word	-1220420097
	.word	-452933150
	.word	1673404790
	.word	-273794091
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-163372132
	.word	844884515
	.word	921993929
	.word	1024662387
	.word	-1102748307
	.word	-1382241966
	.word	735648643
	.word	-819270310
	.word	137758605
	.word	-1122910841
	.word	1518410683
	.word	-1884251496
	.word	1314780064
	.word	1094925769
	.word	1722815806
	.word	1412360526
	.type	d7, @object
	.size	d7, 64
d7:
	.word	959439370
	.word	690422749
	.word	231635809
	.word	1701556495
	.word	1066757942
	.word	-195361215
	.word	-497875619
	.word	1863223035
	.word	1950061551
	.word	-1817458338
	.word	1834930508
	.word	-929267533
	.word	2064834727
	.word	2003400464
	.word	-1362184950
	.word	-251723841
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
	.word	-789692774
	.word	734071367
	.word	-1077489782
	.word	1402907976
	.word	965670389
	.word	-88922028
	.word	1669117678
	.word	-1323868826
	.word	1004976987
	.word	1749345883
	.word	1203903942
	.word	-6262422
	.word	209766669
	.word	-1840561012
	.word	-1732152944
	.word	1071046026
	.type	d11, @object
	.size	d11, 64
d11:
	.word	-443718303
	.word	-2051784357
	.word	473948605
	.word	3167536
	.word	-469897494
	.word	-1024402732
	.word	1334732329
	.word	914448054
	.word	-1513210031
	.word	746964016
	.word	-2038801544
	.word	-1058318333
	.word	-2093214297
	.word	1554713690
	.word	-178815496
	.word	798212757
	.type	d12, @object
	.size	d12, 64
d12:
	.word	1446062733
	.word	486920736
	.word	252113460
	.word	-726891733
	.word	-1076621841
	.word	815809145
	.word	-1283099819
	.word	-27083202
	.word	-1576907372
	.word	900589176
	.word	-1229929851
	.word	1031098943
	.word	-58581307
	.word	281337537
	.word	-1823839302
	.word	559637465
	.type	d13, @object
	.size	d13, 64
d13:
	.word	153319441
	.word	962925940
	.word	566288251
	.word	331826876
	.word	-598800087
	.word	815147109
	.word	-1298867671
	.word	1109250772
	.word	176849400
	.word	-1996817231
	.word	-1896068172
	.word	474697400
	.word	-960807383
	.word	1016195406
	.word	744874657
	.word	-1408113225
	.type	d14, @object
	.size	d14, 64
d14:
	.word	1287883034
	.word	-685036519
	.word	655394151
	.word	-1769057897
	.word	-2012809322
	.word	1394580860
	.word	2139539194
	.word	-96268293
	.word	-1145706999
	.word	-792699680
	.word	427655196
	.word	94635106
	.word	-942660286
	.word	-1353225888
	.word	-1642045029
	.word	-460107402
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-233615765
	.word	1084273614
	.word	-985708553
	.word	-824291614
	.word	-448383418
	.word	-1608005388
	.word	-1812429763
	.word	1545225315
	.word	-246349016
	.word	559254544
	.word	182957809
	.word	682218097
	.word	1021136795
	.word	609208225
	.word	1876313524
	.word	1578355740
	.type	d16, @object
	.size	d16, 64
d16:
	.word	-803541919
	.word	1358555647
	.word	-1257321914
	.word	-520305823
	.word	-450268440
	.word	-697740195
	.word	695566782
	.word	-1658748408
	.word	1066733533
	.word	1177535776
	.word	1430574833
	.word	-1836448603
	.word	109577626
	.word	1292436924
	.word	-878413316
	.word	653217171
	.type	d17, @object
	.size	d17, 64
d17:
	.word	903185484
	.word	-2073981662
	.word	1858768804
	.word	753809391
	.word	-1847306048
	.word	311061543
	.word	-568505939
	.word	-1121271309
	.word	1627292778
	.word	-1919045687
	.word	1874307476
	.word	-353548986
	.word	1262900289
	.word	825394251
	.word	144247777
	.word	764794603
	.type	d18, @object
	.size	d18, 64
d18:
	.word	-955718675
	.word	-1050776144
	.word	-1542767474
	.word	1929844369
	.word	1064804351
	.word	1355274239
	.word	714554649
	.word	-322490435
	.word	1128671637
	.word	1951539997
	.word	-798269170
	.word	-963303728
	.word	1040001792
	.word	-520101699
	.word	-733292992
	.word	-294357680
	.type	d19, @object
	.size	d19, 64
d19:
	.word	-155787448
	.word	-538848108
	.word	-182450323
	.word	907109882
	.word	1575462158
	.word	-740948352
	.word	-49917096
	.word	1021926735
	.word	1091521975
	.word	-736618429
	.word	-789306322
	.word	-1692000939
	.word	-145933499
	.word	1978862229
	.word	-1933203789
	.word	-1314031479
	.type	d20, @object
	.size	d20, 64
d20:
	.word	683174997
	.word	1057661452
	.word	1457066935
	.word	-578344688
	.word	-959026349
	.word	-903970848
	.word	-1526403785
	.word	1658313877
	.word	-1434492066
	.word	927262415
	.word	-1090882994
	.word	-438751814
	.word	1503763403
	.word	854672332
	.word	1219876370
	.word	-457540174
	.type	d21, @object
	.size	d21, 64
d21:
	.word	772803110
	.word	-1714083181
	.word	-1701833207
	.word	498793471
	.word	926227529
	.word	-782551083
	.word	1705241564
	.word	-1793075947
	.word	1143209610
	.word	2046743608
	.word	1530160829
	.word	1441327201
	.word	1042799980
	.word	1955322292
	.word	-2076565308
	.word	822247560
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5124
ct_out:
	.zero	5124
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
