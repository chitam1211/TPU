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
	madd.w.mm acc0, acc1, acc2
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
	madd.w.mm acc3, acc2, acc0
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
	madd.w.mm acc3, acc1, acc2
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
	madd.w.mm acc0, acc1, acc2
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
	madd.w.mm acc1, acc1, acc2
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
	madd.w.mm acc2, acc2, acc2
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
	madd.w.mm acc1, acc0, acc3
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
	madd.w.mm acc0, acc1, acc2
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
	madd.w.mm acc1, acc3, acc0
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
	.word 0x07d3122b  # madd.w.mm (s_size = d_size = 00)  [phai bi tu choi]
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
	.word	1478371527
	.word	-1413408244
	.word	1822423675
	.word	322940141
	.word	1981458084
	.word	-1027592672
	.word	-1162179983
	.word	-842879281
	.word	1982374398
	.word	1471627464
	.word	1097338872
	.word	-1565295047
	.word	-1541981173
	.word	-1725853169
	.word	-839896420
	.word	-345568841
	.type	d1, @object
	.size	d1, 64
d1:
	.word	556994764
	.word	1539563431
	.word	-337580417
	.word	1814518917
	.word	-1578149183
	.word	-1119088985
	.word	-1573603909
	.word	-1837355702
	.word	2063722696
	.word	1077541809
	.word	-57027848
	.word	-2113180044
	.word	-402629095
	.word	860514138
	.word	1706686375
	.word	761292477
	.type	d2, @object
	.size	d2, 64
d2:
	.word	119067154
	.word	-1536806096
	.word	1333689098
	.word	140810976
	.word	-1957796135
	.word	-385676210
	.word	872710
	.word	-1144680225
	.word	1805527731
	.word	940593162
	.word	-642910376
	.word	1083195380
	.word	2061522563
	.word	-473354622
	.word	747771558
	.word	1318657742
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
	.word	-827849169
	.word	-756302117
	.word	-327670488
	.word	577724263
	.word	1253368647
	.word	-1574567076
	.word	2089639023
	.word	1828093482
	.word	1071539050
	.word	-1666339822
	.word	-930602909
	.word	2088438487
	.word	382062172
	.word	-115694994
	.word	-428657141
	.word	-1320486339
	.type	d6, @object
	.size	d6, 64
d6:
	.word	121370881
	.word	1050737687
	.word	-787914916
	.word	1428153410
	.word	-1100516865
	.word	-455700547
	.word	-1016044872
	.word	-1046140428
	.word	-901167882
	.word	89286701
	.word	-1647316954
	.word	-230479946
	.word	294251104
	.word	-1682007488
	.word	1667342330
	.word	1634194977
	.type	d7, @object
	.size	d7, 64
d7:
	.word	-556364307
	.word	-1270769132
	.word	-421217619
	.word	-336670024
	.word	-1840323497
	.word	-1111929153
	.word	1323600063
	.word	1379349592
	.word	2109836069
	.word	2004468832
	.word	250565536
	.word	-2120010652
	.word	-965766680
	.word	-1760703277
	.word	140905463
	.word	-1877607370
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
	.word	200855389
	.word	1167691207
	.word	46139188
	.word	1780105251
	.word	-631351148
	.word	-1078690890
	.word	329659431
	.word	582649681
	.word	403682934
	.word	-564065399
	.word	-1720847242
	.word	691928707
	.word	-85942882
	.word	1899007808
	.word	961013323
	.word	589171424
	.type	d11, @object
	.size	d11, 64
d11:
	.word	2039827598
	.word	-1222476379
	.word	-1278829162
	.word	-507986226
	.word	-349800019
	.word	-1086283642
	.word	-1667235934
	.word	275056617
	.word	261031580
	.word	-2080607110
	.word	968337854
	.word	-259644908
	.word	-1315067423
	.word	425578323
	.word	1998238429
	.word	2041935768
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-356409130
	.word	1830334108
	.word	-1301592152
	.word	-718311909
	.word	-290626280
	.word	1353266342
	.word	1023740248
	.word	-1510367867
	.word	877676383
	.word	-1321582822
	.word	-1861414751
	.word	1515707494
	.word	954426181
	.word	-512959922
	.word	-434723112
	.word	-1996254159
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-1101699310
	.word	-442683754
	.word	612899549
	.word	-627678848
	.word	1891242185
	.word	-573032453
	.word	-2081250203
	.word	25332403
	.word	1074667538
	.word	-1237211395
	.word	-654795185
	.word	892967506
	.word	-2079386349
	.word	1550856907
	.word	223001934
	.word	1503877707
	.type	d14, @object
	.size	d14, 64
d14:
	.word	2074171662
	.word	885389082
	.word	-1143245160
	.word	-1115057992
	.word	-1526255798
	.word	682580940
	.word	640197817
	.word	563135870
	.word	781175318
	.word	943210335
	.word	-1174535476
	.word	-557820640
	.word	245472292
	.word	-375535370
	.word	1106164532
	.word	-1260786088
	.type	d15, @object
	.size	d15, 64
d15:
	.word	1155080220
	.word	-1661205799
	.word	1981321927
	.word	615201726
	.word	-2120553730
	.word	-116751252
	.word	-472823087
	.word	868092181
	.word	-1644710658
	.word	1811171383
	.word	-1311687552
	.word	1940695232
	.word	-404835089
	.word	114514757
	.word	-679011995
	.word	1296295993
	.type	d16, @object
	.size	d16, 64
d16:
	.word	-1726105383
	.word	31560341
	.word	401021984
	.word	1256011796
	.word	772670242
	.word	-1217835195
	.word	-589884966
	.word	2076918531
	.word	818509921
	.word	-1449253177
	.word	-85800481
	.word	-1274547825
	.word	-998044951
	.word	-638923741
	.word	-704866011
	.word	549585902
	.type	d17, @object
	.size	d17, 64
d17:
	.word	1809569209
	.word	2065319394
	.word	1452687560
	.word	629374360
	.word	-2138119166
	.word	-742060357
	.word	-1638171146
	.word	-466712001
	.word	150517020
	.word	-1810530403
	.word	-1292628908
	.word	-410583654
	.word	-1151885994
	.word	-796737199
	.word	1383525397
	.word	1378294846
	.type	d18, @object
	.size	d18, 64
d18:
	.word	434673600
	.word	-373396902
	.word	188938945
	.word	-690547789
	.word	-1522369738
	.word	2060449593
	.word	992818692
	.word	1932088043
	.word	33824181
	.word	-146161680
	.word	1585495066
	.word	-1244205431
	.word	1834124163
	.word	-392829903
	.word	-1840901623
	.word	1553924014
	.type	d19, @object
	.size	d19, 64
d19:
	.word	-1516364258
	.word	1032173488
	.word	-1483863198
	.word	1863577259
	.word	-662044594
	.word	1163206656
	.word	-1470105355
	.word	1597806013
	.word	1898876545
	.word	1561166669
	.word	1610519558
	.word	2023796178
	.word	-1889964727
	.word	-73926380
	.word	1244740082
	.word	654622869
	.type	d20, @object
	.size	d20, 64
d20:
	.word	651020848
	.word	-1628322636
	.word	1009903907
	.word	-1562260086
	.word	478408818
	.word	2124536175
	.word	1506484019
	.word	952651272
	.word	1085506780
	.word	-293749657
	.word	-2011795168
	.word	-1033547642
	.word	720326655
	.word	-75391290
	.word	-915169813
	.word	-809730595
	.type	d21, @object
	.size	d21, 64
d21:
	.word	2002040279
	.word	-624159094
	.word	-872606209
	.word	871911939
	.word	1238796258
	.word	906144491
	.word	994779723
	.word	446685775
	.word	-544523873
	.word	-2115429241
	.word	1347287491
	.word	-395704054
	.word	-553878457
	.word	1519398301
	.word	297912944
	.word	992277075
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5124
ct_out:
	.zero	5124
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
