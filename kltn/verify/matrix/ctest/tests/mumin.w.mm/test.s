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
	mumin.w.mm acc0, acc1, acc2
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
	mumin.w.mm acc3, acc2, acc0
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
	mumin.w.mm acc3, acc1, acc2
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
	mumin.w.mm acc0, acc1, acc2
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
	mumin.w.mm acc1, acc1, acc2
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
	mumin.w.mm acc2, acc2, acc2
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
	mumin.w.mm acc1, acc0, acc3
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
	mumin.w.mm acc0, acc1, acc2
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
	mumin.w.mm acc1, acc3, acc0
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
	.word 0x77d3122b  # mumin.w.mm (s_size = d_size = 00)  [phai bi tu choi]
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
	.word	1088288853
	.word	417719419
	.word	-110735041
	.word	1403686430
	.word	635218015
	.word	289302110
	.word	1804197031
	.word	-824855568
	.word	-719813933
	.word	-1138502753
	.word	-795533024
	.word	-897180795
	.word	-411332463
	.word	1783421201
	.word	388499554
	.word	-175921470
	.type	d1, @object
	.size	d1, 64
d1:
	.word	1223244915
	.word	1768278383
	.word	-1375501410
	.word	1287416376
	.word	-615333006
	.word	-565615678
	.word	-1944982537
	.word	1158027695
	.word	1157564681
	.word	-912723213
	.word	1298835785
	.word	1260788047
	.word	-337355334
	.word	-1668263301
	.word	1534482492
	.word	-494881191
	.type	d2, @object
	.size	d2, 64
d2:
	.word	1264037263
	.word	-2081654359
	.word	-1935871467
	.word	-174747804
	.word	2136598273
	.word	-662360898
	.word	-448206179
	.word	-285775158
	.word	-1273282363
	.word	192184358
	.word	-2034918630
	.word	689420517
	.word	429729983
	.word	-862722586
	.word	-615245868
	.word	384719327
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
	.word	1517214641
	.word	36813894
	.word	-1417892250
	.word	1416252287
	.word	-674283512
	.word	1874958724
	.word	-121203872
	.word	-1901527471
	.word	-1681552471
	.word	-113138558
	.word	1539106000
	.word	-49431450
	.word	-70050514
	.word	-173288748
	.word	410464883
	.word	-1173869679
	.type	d6, @object
	.size	d6, 64
d6:
	.word	1122698115
	.word	1257015942
	.word	173405703
	.word	1925435478
	.word	965857227
	.word	-1005270725
	.word	-167439907
	.word	206178043
	.word	-1725746980
	.word	-537871904
	.word	-1950823494
	.word	-416617376
	.word	-1117620846
	.word	-1858407388
	.word	195354969
	.word	-607651102
	.type	d7, @object
	.size	d7, 64
d7:
	.word	-902712674
	.word	-1375875824
	.word	-340505008
	.word	-1245897707
	.word	1325727632
	.word	-1771637913
	.word	-35390907
	.word	-1333266429
	.word	-582092530
	.word	-125957597
	.word	1883991168
	.word	1300842315
	.word	156671537
	.word	1510035962
	.word	787912088
	.word	60010100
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
	.word	2097005331
	.word	-788542638
	.word	130401291
	.word	1624078466
	.word	1416771758
	.word	1073161822
	.word	-1376449693
	.word	1867462940
	.word	1968737939
	.word	-2143588544
	.word	1345092359
	.word	1258489129
	.word	-1175265336
	.word	-436382328
	.word	1210629891
	.word	-333189639
	.type	d11, @object
	.size	d11, 64
d11:
	.word	180519659
	.word	-1192936023
	.word	-148032855
	.word	1808252272
	.word	1621925576
	.word	-1687132666
	.word	-1490062936
	.word	-1259530022
	.word	1744408344
	.word	-2020135833
	.word	1569992797
	.word	-1228312328
	.word	-1381778145
	.word	-489937607
	.word	-514670403
	.word	-1736331127
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-872715139
	.word	-1745462617
	.word	686949562
	.word	1658162751
	.word	1265008945
	.word	-569924286
	.word	-1571215692
	.word	-1011222146
	.word	-982593039
	.word	-573938732
	.word	1962814448
	.word	978997254
	.word	-1797326029
	.word	1300441657
	.word	-1736949664
	.word	-716016512
	.type	d13, @object
	.size	d13, 64
d13:
	.word	1699795520
	.word	1936814194
	.word	-1123229541
	.word	2134426019
	.word	2005614199
	.word	1568802375
	.word	-1156571083
	.word	-303299598
	.word	-1175227013
	.word	-1551524762
	.word	1407069627
	.word	-1157139504
	.word	1011586712
	.word	-472772603
	.word	703973492
	.word	68850097
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-818732949
	.word	-204408294
	.word	986630594
	.word	862462963
	.word	1747014152
	.word	1974756724
	.word	1005372678
	.word	-1512685307
	.word	1353083786
	.word	-2057653322
	.word	1681828818
	.word	1887853092
	.word	-1596007246
	.word	796806329
	.word	1586673508
	.word	407329832
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-619372117
	.word	1661618353
	.word	-822042756
	.word	-868486367
	.word	-1013394900
	.word	-169206536
	.word	1909250901
	.word	-1577896510
	.word	1289289018
	.word	1079568550
	.word	-2071881495
	.word	462729611
	.word	-341205632
	.word	-2025706478
	.word	-1437001944
	.word	1228869200
	.type	d16, @object
	.size	d16, 64
d16:
	.word	756705471
	.word	-2110272296
	.word	905303925
	.word	2007130921
	.word	1545674216
	.word	-1260893209
	.word	-1358150339
	.word	1800685375
	.word	643201104
	.word	1443258214
	.word	-1678189335
	.word	-1947152808
	.word	-1846239152
	.word	2144327115
	.word	938339478
	.word	-517815479
	.type	d17, @object
	.size	d17, 64
d17:
	.word	1657156377
	.word	-1621096264
	.word	-374539391
	.word	1695956545
	.word	-975953730
	.word	727073299
	.word	-602348620
	.word	-1973455423
	.word	-1908991200
	.word	-1743797738
	.word	877199706
	.word	-1126556175
	.word	43060527
	.word	2073550240
	.word	-185043698
	.word	-902324596
	.type	d18, @object
	.size	d18, 64
d18:
	.word	642777567
	.word	-253285274
	.word	2014068062
	.word	-905430426
	.word	-1112934335
	.word	-883679815
	.word	818232539
	.word	-929910592
	.word	-402999153
	.word	1728296501
	.word	-2111727906
	.word	613024648
	.word	511154490
	.word	1277630761
	.word	-160810231
	.word	1006459640
	.type	d19, @object
	.size	d19, 64
d19:
	.word	821557983
	.word	900613453
	.word	513755932
	.word	460264973
	.word	-1173328966
	.word	1107402043
	.word	-1350048147
	.word	-1373858034
	.word	1180890190
	.word	89368610
	.word	-406112682
	.word	387307238
	.word	-1196116354
	.word	1602605076
	.word	-1910054097
	.word	2069273693
	.type	d20, @object
	.size	d20, 64
d20:
	.word	-425840156
	.word	-1020264988
	.word	1244289524
	.word	-852892531
	.word	-1915626075
	.word	1227756175
	.word	-385337567
	.word	955754114
	.word	210712715
	.word	-918886910
	.word	1669578396
	.word	-1295777629
	.word	778736114
	.word	-1094797818
	.word	-1975527929
	.word	1688958941
	.type	d21, @object
	.size	d21, 64
d21:
	.word	-1425858157
	.word	1483528132
	.word	-445601117
	.word	1492455370
	.word	-420047923
	.word	1090489430
	.word	-826297313
	.word	984824439
	.word	1487827698
	.word	297901941
	.word	1887309455
	.word	-2118233789
	.word	348266813
	.word	-951221610
	.word	-1900996271
	.word	-1481291186
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5124
ct_out:
	.zero	5124
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
