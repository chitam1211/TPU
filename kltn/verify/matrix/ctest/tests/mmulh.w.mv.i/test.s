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
	mmulh.w.mv.i acc0, acc1, acc2, 0  # mmulh.w.mv.i acc0, acc1, acc2[0]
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
	mmulh.w.mv.i acc3, acc2, acc0, 2  # mmulh.w.mv.i acc3, acc2, acc0[2]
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
	mmulh.w.mv.i acc3, acc1, acc2, 3  # mmulh.w.mv.i acc3, acc1, acc2[3]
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
	mmulh.w.mv.i acc0, acc1, acc2, 1  # mmulh.w.mv.i acc0, acc1, acc2[1]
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
	mmulh.w.mv.i acc0, acc1, acc2, 3  # mmulh.w.mv.i acc0, acc1, acc2[3]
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
	mmulh.w.mv.i acc1, acc1, acc2, 0  # mmulh.w.mv.i acc1, acc1, acc2[0]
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
	mmulh.w.mv.i acc2, acc1, acc2, 1  # mmulh.w.mv.i acc2, acc1, acc2[1]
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
	mmulh.w.mv.i acc1, acc0, acc3, 2  # mmulh.w.mv.i acc1, acc0, acc3[2]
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
	mmulh.w.mv.i acc0, acc1, acc2, 0  # mmulh.w.mv.i acc0, acc1, acc2[0]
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
	mmulh.w.mv.i acc1, acc3, acc0, 0  # mmulh.w.mv.i acc1, acc3, acc0[0]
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
	.word 0x3453122b  # mmulh.w.mv.i (s_size = d_size = 00)  [phai bi tu choi]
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
	mmulh.w.mv.i acc0, acc1, acc2, 4  # mmulh.w.mv.i acc0, acc1, acc2[4]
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
	.word	120434882
	.word	826645974
	.word	-1391681508
	.word	300847530
	.word	-239564111
	.word	-1063671741
	.word	-1398412849
	.word	1405370620
	.word	1818823272
	.word	1710970235
	.word	-706198906
	.word	1404440810
	.word	1240468194
	.word	-150888030
	.word	1986293536
	.word	-991266706
	.type	d1, @object
	.size	d1, 64
d1:
	.word	1676974436
	.word	-333377619
	.word	1298268644
	.word	-634958492
	.word	1752654896
	.word	2058867766
	.word	-1077764410
	.word	1049985405
	.word	766614761
	.word	67348928
	.word	-1635413145
	.word	544431891
	.word	1648048510
	.word	690263663
	.word	158437014
	.word	496443706
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-2147478052
	.word	1831145573
	.word	1458468557
	.word	-641718357
	.word	588089398
	.word	-125273702
	.word	-693126472
	.word	1773434322
	.word	-955534375
	.word	1242066416
	.word	280399092
	.word	-1249353771
	.word	-80470410
	.word	-1209749203
	.word	-785727046
	.word	1173985323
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
	.word	1920996682
	.word	44103777
	.word	1755499845
	.word	5140266
	.word	-144612115
	.word	-63264701
	.word	-1536283249
	.word	1653134861
	.word	232943059
	.word	-2136668833
	.word	1980652011
	.word	1224256212
	.word	1969315630
	.word	1793873775
	.word	-874306313
	.word	-1345721959
	.type	d6, @object
	.size	d6, 64
d6:
	.word	1762417889
	.word	384214194
	.word	-800709943
	.word	565264795
	.word	1681139710
	.word	-1453348417
	.word	-1188011650
	.word	411273638
	.word	237891041
	.word	2118861476
	.word	-2133155948
	.word	-604700615
	.word	-183331978
	.word	1981001107
	.word	556218924
	.word	-1671689532
	.type	d7, @object
	.size	d7, 64
d7:
	.word	-1276493449
	.word	1724786306
	.word	1540184987
	.word	-1052657193
	.word	1718348200
	.word	-1343299169
	.word	-867476766
	.word	-2025396171
	.word	-2085263828
	.word	1507539867
	.word	348848153
	.word	530210444
	.word	1689575134
	.word	1585649898
	.word	-1732005112
	.word	-504070526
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
	.word	1785494227
	.word	713192329
	.word	-443314416
	.word	1770797625
	.word	-629476548
	.word	1744395053
	.word	1006623433
	.word	-878542079
	.word	-369441313
	.word	639011061
	.word	-1799676719
	.word	-454759129
	.word	-336232311
	.word	-844952884
	.word	-934319504
	.word	355802563
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-834301688
	.word	-1689575805
	.word	36950821
	.word	755776216
	.word	1029532804
	.word	-1288214898
	.word	1084708440
	.word	1136628451
	.word	-2090145986
	.word	2047008745
	.word	-806882903
	.word	-1986118622
	.word	1319209791
	.word	-977830409
	.word	2040711998
	.word	-1071016580
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-462483884
	.word	-388279426
	.word	-560661491
	.word	-169340897
	.word	-1877884833
	.word	1780438870
	.word	-67601462
	.word	2016738254
	.word	-1422676273
	.word	39613601
	.word	1360427047
	.word	1818966053
	.word	109555850
	.word	482723295
	.word	86885652
	.word	-633542884
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-890647477
	.word	-959474750
	.word	-1587630576
	.word	-2048491360
	.word	1807627536
	.word	-498191618
	.word	2116268797
	.word	1271881056
	.word	1889589575
	.word	1578797251
	.word	-441026266
	.word	-444122667
	.word	-155845628
	.word	2040502820
	.word	1547731694
	.word	1028280285
	.type	d16, @object
	.size	d16, 64
d16:
	.word	1997970190
	.word	972227382
	.word	567064527
	.word	-711029283
	.word	-1705491072
	.word	-1136460502
	.word	-873081964
	.word	-130129522
	.word	-29618006
	.word	1135622921
	.word	1642549345
	.word	-347810148
	.word	-1442578949
	.word	1827661556
	.word	-1183496052
	.word	-188731942
	.type	d17, @object
	.size	d17, 64
d17:
	.word	1905330799
	.word	-900273207
	.word	1903374800
	.word	-1704864490
	.word	-1793183183
	.word	710339695
	.word	2055649153
	.word	-1247559525
	.word	-2018519619
	.word	1424349416
	.word	-2019793381
	.word	69268780
	.word	332817207
	.word	446994861
	.word	-883304688
	.word	1100028929
	.type	d18, @object
	.size	d18, 64
d18:
	.word	-1617657715
	.word	-149971096
	.word	720595220
	.word	-225842491
	.word	-1424357686
	.word	-619512293
	.word	836566762
	.word	182983927
	.word	911366992
	.word	-181269558
	.word	-1167506385
	.word	-1721453982
	.word	-1611539376
	.word	514896597
	.word	2140496646
	.word	2092477801
	.type	d19, @object
	.size	d19, 64
d19:
	.word	1315231980
	.word	2099926603
	.word	-1298314145
	.word	-1767212563
	.word	1724295257
	.word	1080371611
	.word	1811122379
	.word	-1373364752
	.word	1468229576
	.word	-495780048
	.word	-656908746
	.word	2034417825
	.word	1611266391
	.word	767305742
	.word	1535049404
	.word	-2111529143
	.type	d20, @object
	.size	d20, 64
d20:
	.word	241629401
	.word	-2059428786
	.word	947644714
	.word	751945882
	.word	2047341523
	.word	625259237
	.word	-636113879
	.word	939910339
	.word	-1925938058
	.word	243502453
	.word	-389229155
	.word	990560354
	.word	-1465644989
	.word	-865453964
	.word	446646946
	.word	596007186
	.type	d21, @object
	.size	d21, 64
d21:
	.word	162364409
	.word	1621889320
	.word	1699534088
	.word	1777266490
	.word	1000257952
	.word	1691285703
	.word	-1691707893
	.word	-1318695806
	.word	129440925
	.word	1170607282
	.word	-1765937024
	.word	1189521832
	.word	594371501
	.word	-1359412655
	.word	-815176109
	.word	-1906342195
	.type	d22, @object
	.size	d22, 64
d22:
	.word	276838924
	.word	-90450726
	.word	-1162920285
	.word	-346331186
	.word	-383592149
	.word	1433900190
	.word	-1026168133
	.word	153544063
	.word	-1540298918
	.word	-1662871536
	.word	-1322385939
	.word	-1124088085
	.word	1262037334
	.word	-1745679609
	.word	707331802
	.word	-45164788
	.type	d23, @object
	.size	d23, 64
d23:
	.word	148959679
	.word	2082705744
	.word	652332150
	.word	584673360
	.word	-1313914404
	.word	-1499290353
	.word	-476980905
	.word	-1824309533
	.word	398240318
	.word	-1296870615
	.word	-467306241
	.word	-1225899634
	.word	-452427153
	.word	-2019443023
	.word	1672819585
	.word	-871195939
	.type	d24, @object
	.size	d24, 64
d24:
	.word	-1959498891
	.word	-1382581784
	.word	-1030704545
	.word	1362943873
	.word	742951721
	.word	1819113490
	.word	-367791730
	.word	1672889584
	.word	1041890396
	.word	-216368424
	.word	-1659127449
	.word	1517488162
	.word	-684246426
	.word	-767275327
	.word	105654559
	.word	430638634
	.type	d25, @object
	.size	d25, 64
d25:
	.word	1402343750
	.word	518651874
	.word	-515821312
	.word	-709703727
	.word	698245265
	.word	-1604187307
	.word	5421148
	.word	-1592604102
	.word	-137373880
	.word	-1559927703
	.word	1218409398
	.word	-951125206
	.word	884071503
	.word	-1597923089
	.word	-234441378
	.word	1797755351
	.type	d26, @object
	.size	d26, 64
d26:
	.word	452687932
	.word	-1070262448
	.word	-2089753796
	.word	-1515050663
	.word	754834409
	.word	-749601503
	.word	-1761191428
	.word	598797987
	.word	1424463428
	.word	1792583206
	.word	-1627943029
	.word	749336648
	.word	2134546545
	.word	-573059238
	.word	-2135741527
	.word	-55874485
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 6148
ct_out:
	.zero	6148
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
