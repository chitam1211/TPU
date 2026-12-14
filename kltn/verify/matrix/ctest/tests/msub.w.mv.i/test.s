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
	msub.w.mv.i acc0, acc1, acc2, 0  # msub.w.mv.i acc0, acc1, acc2[0]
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
	msub.w.mv.i acc3, acc2, acc0, 2  # msub.w.mv.i acc3, acc2, acc0[2]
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
	msub.w.mv.i acc3, acc1, acc2, 3  # msub.w.mv.i acc3, acc1, acc2[3]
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
	msub.w.mv.i acc0, acc1, acc2, 1  # msub.w.mv.i acc0, acc1, acc2[1]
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
	msub.w.mv.i acc0, acc1, acc2, 3  # msub.w.mv.i acc0, acc1, acc2[3]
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
	msub.w.mv.i acc1, acc1, acc2, 0  # msub.w.mv.i acc1, acc1, acc2[0]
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
	msub.w.mv.i acc2, acc1, acc2, 1  # msub.w.mv.i acc2, acc1, acc2[1]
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
	msub.w.mv.i acc1, acc0, acc3, 2  # msub.w.mv.i acc1, acc0, acc3[2]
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
	msub.w.mv.i acc0, acc1, acc2, 0  # msub.w.mv.i acc0, acc1, acc2[0]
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
	msub.w.mv.i acc1, acc3, acc0, 0  # msub.w.mv.i acc1, acc3, acc0[0]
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
	.word 0x1453122b  # msub.w.mv.i (s_size = d_size = 00)  [phai bi tu choi]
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
	msub.w.mv.i acc0, acc1, acc2, 4  # msub.w.mv.i acc0, acc1, acc2[4]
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
	.word	2084996550
	.word	21373523
	.word	-1396256744
	.word	244746422
	.word	1676886715
	.word	1050563866
	.word	-393997736
	.word	1656926547
	.word	-823144521
	.word	336902941
	.word	-769721633
	.word	428235148
	.word	-1761956385
	.word	-1687893048
	.word	-1308531167
	.word	-2115536009
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-2033452531
	.word	-364935395
	.word	-525082317
	.word	1361468216
	.word	-1268258969
	.word	-1733937117
	.word	1784409539
	.word	-205541431
	.word	90462573
	.word	944301843
	.word	-1444453107
	.word	-434042841
	.word	-979301816
	.word	481362763
	.word	705437175
	.word	-921186404
	.type	d2, @object
	.size	d2, 64
d2:
	.word	443739183
	.word	856286664
	.word	1946961954
	.word	1642990137
	.word	-1424812603
	.word	481753361
	.word	1980392106
	.word	450775198
	.word	-898469457
	.word	-915386020
	.word	1878755236
	.word	-653968744
	.word	2043699720
	.word	1556527018
	.word	-1607790501
	.word	1830382132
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
	.word	324342827
	.word	-76173996
	.word	1985629999
	.word	-1597750056
	.word	2124456732
	.word	-1022884927
	.word	2004771134
	.word	-583223851
	.word	-1086544282
	.word	-1757596932
	.word	1499158261
	.word	-1908825861
	.word	-1580775329
	.word	152338618
	.word	1968760749
	.word	-1399480492
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-1168897321
	.word	1187250380
	.word	-1459493901
	.word	-1932943038
	.word	933313537
	.word	-1348989970
	.word	-230519855
	.word	891886789
	.word	-2062250895
	.word	1337295800
	.word	1030097749
	.word	1699724878
	.word	2124921105
	.word	-739825019
	.word	-1384160768
	.word	254246188
	.type	d7, @object
	.size	d7, 64
d7:
	.word	878720419
	.word	-923408419
	.word	2016552886
	.word	-1301419921
	.word	-864925877
	.word	-2011953930
	.word	127901739
	.word	1076074233
	.word	1795684938
	.word	713995435
	.word	-855069486
	.word	-1499184718
	.word	766046588
	.word	527158586
	.word	-228923472
	.word	1919751747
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
	.word	-292151020
	.word	1608060643
	.word	-367803172
	.word	-1557383645
	.word	922600466
	.word	581431899
	.word	449311705
	.word	308203392
	.word	1035566653
	.word	501353037
	.word	-394065040
	.word	-473628519
	.word	1201738829
	.word	230006331
	.word	-663890716
	.word	153517936
	.type	d13, @object
	.size	d13, 64
d13:
	.word	1472241949
	.word	1711153305
	.word	-18659504
	.word	1416363447
	.word	1775670709
	.word	-1800677844
	.word	-32572157
	.word	878258803
	.word	-789261452
	.word	1494608538
	.word	-1643158661
	.word	-1000667733
	.word	1691422428
	.word	-1027751628
	.word	-1739937473
	.word	459419700
	.type	d14, @object
	.size	d14, 64
d14:
	.word	919557415
	.word	454929163
	.word	-1737465044
	.word	-1994719690
	.word	1808541766
	.word	-1893305162
	.word	-1408730721
	.word	-759369141
	.word	1450840719
	.word	849017817
	.word	1045448413
	.word	1901212924
	.word	-1972192819
	.word	1123133097
	.word	-365210509
	.word	-1902907570
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-933099277
	.word	-1210434626
	.word	-1584233749
	.word	500008083
	.word	-1585076959
	.word	990150619
	.word	-2008862119
	.word	807856704
	.word	-1292798644
	.word	-589777731
	.word	1761124875
	.word	1558015212
	.word	-672994459
	.word	-272968526
	.word	-1815802173
	.word	620990522
	.type	d16, @object
	.size	d16, 64
d16:
	.word	-1196445007
	.word	1649093020
	.word	-85456220
	.word	501282312
	.word	-480033426
	.word	-286490571
	.word	426597814
	.word	1921804670
	.word	-1835871671
	.word	-1171655702
	.word	-584560889
	.word	1931551359
	.word	1626769924
	.word	1381743824
	.word	-944601679
	.word	-1594278068
	.type	d17, @object
	.size	d17, 64
d17:
	.word	1014299994
	.word	-866378283
	.word	-915048730
	.word	-755966980
	.word	1223458073
	.word	1990459780
	.word	1787159754
	.word	-571127039
	.word	-1593672699
	.word	1097590374
	.word	-2058168068
	.word	-3823816
	.word	1427328593
	.word	-871483039
	.word	-384385040
	.word	-52700318
	.type	d18, @object
	.size	d18, 64
d18:
	.word	-1500156819
	.word	-1783705241
	.word	-1919704085
	.word	-746137887
	.word	-556109327
	.word	134098184
	.word	833485006
	.word	-629473880
	.word	124902884
	.word	684275209
	.word	-1978340571
	.word	-1460820610
	.word	-257478737
	.word	-1662193801
	.word	-2041816454
	.word	1158918689
	.type	d19, @object
	.size	d19, 64
d19:
	.word	-274535828
	.word	1734145507
	.word	961700820
	.word	1988556502
	.word	1521557005
	.word	93051537
	.word	-277240803
	.word	1030848787
	.word	303426931
	.word	1442173089
	.word	1292076833
	.word	-466763388
	.word	1014725736
	.word	2139817864
	.word	-1650381903
	.word	-2002460336
	.type	d20, @object
	.size	d20, 64
d20:
	.word	1140086754
	.word	85883947
	.word	1844399686
	.word	-1923317363
	.word	2060987278
	.word	1506663239
	.word	948991723
	.word	2007932593
	.word	-1126771112
	.word	-1681800849
	.word	1641645760
	.word	-1458978866
	.word	1129918871
	.word	-13769969
	.word	1303851531
	.word	1578403024
	.type	d21, @object
	.size	d21, 64
d21:
	.word	2012032553
	.word	340544304
	.word	-1034119951
	.word	1827434387
	.word	747472396
	.word	1657400282
	.word	-1789235903
	.word	1304374392
	.word	93324175
	.word	-1088535221
	.word	1211609666
	.word	821137267
	.word	1468781880
	.word	-1176460754
	.word	299340879
	.word	199863683
	.type	d22, @object
	.size	d22, 64
d22:
	.word	-1634710556
	.word	-1405395338
	.word	-1740670300
	.word	841374290
	.word	346915586
	.word	1046438471
	.word	804067087
	.word	676053008
	.word	70959199
	.word	241622834
	.word	787585588
	.word	-791563199
	.word	-1442532516
	.word	1151247140
	.word	-1272115548
	.word	597640514
	.type	d23, @object
	.size	d23, 64
d23:
	.word	1076993497
	.word	-1360203003
	.word	1316775970
	.word	1999812570
	.word	-3861749
	.word	1162244734
	.word	303232331
	.word	1438133651
	.word	-1245476745
	.word	1967731390
	.word	862084172
	.word	1302996009
	.word	298392971
	.word	527509810
	.word	62504819
	.word	1633222483
	.type	d24, @object
	.size	d24, 64
d24:
	.word	1296573657
	.word	1551772715
	.word	-1378634296
	.word	-819667008
	.word	-1656049562
	.word	-1492164056
	.word	-1852369328
	.word	697151674
	.word	609586513
	.word	-1595278399
	.word	1226618507
	.word	-1155062754
	.word	1775592959
	.word	326573176
	.word	1648349194
	.word	461625963
	.type	d25, @object
	.size	d25, 64
d25:
	.word	48047068
	.word	2090661308
	.word	-371377690
	.word	-1684367007
	.word	-703725989
	.word	-2055144402
	.word	-1143957982
	.word	1533421505
	.word	-1155472931
	.word	-319628229
	.word	-395522747
	.word	-382044385
	.word	1863032469
	.word	1177524602
	.word	1694896216
	.word	1474363793
	.type	d26, @object
	.size	d26, 64
d26:
	.word	-1329315319
	.word	1483523618
	.word	1140114496
	.word	-692062137
	.word	1224917142
	.word	1136753112
	.word	-657345867
	.word	1773553919
	.word	-1341414700
	.word	1823235424
	.word	-1774278136
	.word	694560779
	.word	-999292114
	.word	-1023010248
	.word	1563601607
	.word	1339810180
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 6148
ct_out:
	.zero	6148
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
