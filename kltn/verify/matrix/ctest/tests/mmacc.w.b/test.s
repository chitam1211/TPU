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
	addi	sp,sp,-48
	sw	ra,44(sp)
	sw	s0,40(sp)
	sw	s1,36(sp)
	sw	s2,32(sp)
	sw	s3,28(sp)
	sw	s4,24(sp)
	sw	s5,20(sp)
	sw	s6,16(sp)
	sw	s7,12(sp)
 #APP
# 59 "test.c" 1
	# ---- CASE 01 [normal]
# 0 "" 2
 #NO_APP
	lui	s0,%hi(.LANCHOR0)
	addi	a1,s0,%lo(.LANCHOR0)
	li	a0,0
	call	ct_set
	addi	s0,s0,%lo(.LANCHOR0)
	addi	a1,s0,64
	li	a0,1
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
	msettileki 16
# 0 "" 2
# 70 "test.c" 1
	mmacc.w.b acc0, tr1, tr0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4)
	lui	s7,%hi(ct_out)
	addi	a0,a0,%lo(ct_out+4)
	addi	s7,s7,%lo(ct_out)
	li	s1,1
	call	ct_dump
	sw	s1,0(s7)
 #APP
# 75 "test.c" 1
	# ---- CASE 02 [normal]
# 0 "" 2
 #NO_APP
	li	a0,2
	addi	a1,s0,192
	call	ct_set
	addi	a1,s0,256
	li	a0,3
	call	ct_set
	addi	a1,s0,320
	li	a0,5
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 80 "test.c" 1
	msettilemi 4
# 0 "" 2
# 82 "test.c" 1
	msettileni 4
# 0 "" 2
# 84 "test.c" 1
	msettileki 4
# 0 "" 2
# 86 "test.c" 1
	mmacc.w.b acc1, tr3, tr2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+516)
	addi	a0,a0,%lo(ct_out+516)
	li	s4,2
	call	ct_dump
	sw	s4,0(s7)
 #APP
# 91 "test.c" 1
	# ---- CASE 03 [normal]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,384
	call	ct_set
	addi	a1,s0,448
	mv	a0,s4
	call	ct_set
	addi	a1,s0,512
	li	a0,6
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 96 "test.c" 1
	msettilemi 2
# 0 "" 2
# 98 "test.c" 1
	msettileni 3
# 0 "" 2
# 100 "test.c" 1
	msettileki 7
# 0 "" 2
# 102 "test.c" 1
	mmacc.w.b acc2, tr2, tr0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1028)
	addi	a0,a0,%lo(ct_out+1028)
	li	s2,3
	call	ct_dump
	sw	s2,0(s7)
 #APP
# 107 "test.c" 1
	# ---- CASE 04 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,576
	call	ct_set
	addi	a1,s0,640
	mv	a0,s1
	call	ct_set
	addi	a1,s0,704
	li	a0,4
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 112 "test.c" 1
	msettilemi 4
# 0 "" 2
# 114 "test.c" 1
	msettileni 4
# 0 "" 2
# 116 "test.c" 1
	msettileki 16
# 0 "" 2
# 118 "test.c" 1
	mmacc.w.b acc0, tr1, tr0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1540)
	addi	a0,a0,%lo(ct_out+1540)
	li	s6,4
	call	ct_dump
	sw	s6,0(s7)
 #APP
# 123 "test.c" 1
	# ---- CASE 05 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,768
	call	ct_set
	addi	a1,s0,832
	mv	a0,s1
	call	ct_set
	addi	a1,s0,896
	li	a0,7
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 128 "test.c" 1
	msettilemi 4
# 0 "" 2
# 130 "test.c" 1
	msettileni 4
# 0 "" 2
# 132 "test.c" 1
	msettileki 16
# 0 "" 2
# 134 "test.c" 1
	mmacc.w.b acc3, tr1, tr0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	li	s3,5
	call	ct_dump
	sw	s3,0(s7)
 #APP
# 139 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,960
	call	ct_set
	addi	a1,s0,1024
	mv	a0,s1
	call	ct_set
	addi	a1,s0,1088
	mv	a0,s3
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 144 "test.c" 1
	msettilemi 4
# 0 "" 2
# 146 "test.c" 1
	msettileni 4
# 0 "" 2
# 148 "test.c" 1
	msettileki 1
# 0 "" 2
# 150 "test.c" 1
	mmacc.w.b acc1, tr1, tr0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2564)
	addi	a0,a0,%lo(ct_out+2564)
	li	s5,6
	call	ct_dump
	sw	s5,0(s7)
 #APP
# 155 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s4
	addi	a1,s0,1152
	call	ct_set
	addi	a1,s0,1216
	mv	a0,s2
	call	ct_set
	mv	a0,s6
	addi	a1,s0,1280
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 160 "test.c" 1
	msettilemi 4
# 0 "" 2
# 162 "test.c" 1
	msettileni 4
# 0 "" 2
# 164 "test.c" 1
	msettileki 5
# 0 "" 2
# 166 "test.c" 1
	mmacc.w.b acc0, tr3, tr2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3076)
	addi	a0,a0,%lo(ct_out+3076)
	li	s4,7
	call	ct_dump
	sw	s4,0(s7)
 #APP
# 171 "test.c" 1
	# ---- CASE 08 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,1344
	mv	a0,s1
	call	ct_set
	mv	a0,s5
	addi	a1,s0,1408
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 175 "test.c" 1
	msettilemi 4
# 0 "" 2
# 177 "test.c" 1
	msettileni 4
# 0 "" 2
# 179 "test.c" 1
	msettileki 16
# 0 "" 2
# 181 "test.c" 1
	mmacc.w.b acc2, tr1, tr1
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3588)
	addi	a0,a0,%lo(ct_out+3588)
	call	ct_dump
	li	a5,8
	sw	a5,0(s7)
 #APP
# 186 "test.c" 1
	# ---- CASE 09 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,1472
	call	ct_set
	mv	a0,s1
	addi	a1,s0,1536
	call	ct_set
	mv	a0,s3
	addi	a1,s0,1600
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 191 "test.c" 1
	msettilemi 4
# 0 "" 2
# 193 "test.c" 1
	msettileni 4
# 0 "" 2
# 195 "test.c" 1
	msettileki 0
# 0 "" 2
# 197 "test.c" 1
	mmacc.w.b acc1, tr1, tr0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4100)
	addi	a0,a0,%lo(ct_out+4100)
	call	ct_dump
	li	a5,9
	sw	a5,0(s7)
 #APP
# 202 "test.c" 1
	# ---- CASE 10 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s2
	addi	a1,s0,1664
	call	ct_set
	addi	a1,s0,1728
	li	a0,0
	call	ct_set
	addi	a1,s0,1792
	mv	a0,s4
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 207 "test.c" 1
	msettilemi 9
# 0 "" 2
# 209 "test.c" 1
	msettileni 6
# 0 "" 2
# 211 "test.c" 1
	msettileki 20
# 0 "" 2
# 213 "test.c" 1
	mmacc.w.b acc3, tr0, tr3
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4612)
	addi	a0,a0,%lo(ct_out+4612)
	call	ct_dump
	li	a5,10
	sw	a5,0(s7)
 #APP
# 218 "test.c" 1
	# ---- CASE 11 [edge]
# 0 "" 2
 #NO_APP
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
	msettileki 16
# 0 "" 2
# 226 "test.c" 1
	.word 0x1b900a2b  # mmacc.w.b acc0, tr1, tr0 (int4)  [phai bi tu choi]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+5124)
	addi	a0,a0,%lo(ct_out+5124)
	call	ct_dump
	lw	ra,44(sp)
	lw	s0,40(sp)
	li	a5,11
	sw	a5,0(s7)
	lw	s1,36(sp)
	lw	s2,32(sp)
	lw	s3,28(sp)
	lw	s4,24(sp)
	lw	s5,20(sp)
	lw	s6,16(sp)
	lw	s7,12(sp)
	li	a0,0
	addi	sp,sp,48
	jr	ra
	.size	main, .-main
	.globl	ct_out
	.section	.rodata
	.align	4
	.set	.LANCHOR0,. + 0
	.type	d0, @object
	.size	d0, 64
d0:
	.word	419413859
	.word	-1539286758
	.word	77953287
	.word	-1524441030
	.word	1843930654
	.word	-1440563931
	.word	1469154165
	.word	-1274965960
	.word	-1773053263
	.word	-1283710365
	.word	-92704921
	.word	-809632871
	.word	-1901773396
	.word	1506175693
	.word	447502865
	.word	-2093668484
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-140314867
	.word	979832677
	.word	469815150
	.word	-1706706499
	.word	-77006618
	.word	-2027128207
	.word	565808824
	.word	-1975539303
	.word	1699441130
	.word	-1721981133
	.word	-1101816194
	.word	7955600
	.word	847086726
	.word	304796922
	.word	-85914538
	.word	-998036119
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-1371476557
	.word	-1967037272
	.word	1303244688
	.word	-203509134
	.word	16233484
	.word	-838605440
	.word	-904266827
	.word	-1405848768
	.word	1096302802
	.word	581092285
	.word	-1601129680
	.word	-865540775
	.word	750877188
	.word	-1483960914
	.word	1491516345
	.word	885222177
	.type	d3, @object
	.size	d3, 64
d3:
	.word	67305985
	.word	2139062143
	.word	2139062143
	.word	2139062143
	.word	134678021
	.word	2139062143
	.word	2139062143
	.word	2139062143
	.word	673059850
	.word	2139062143
	.word	2139062143
	.word	2139062143
	.word	66978204
	.word	2139062143
	.word	2139062143
	.word	2139062143
	.type	d4, @object
	.size	d4, 64
d4:
	.word	1
	.word	-2122219135
	.word	-2122219135
	.word	-2122219135
	.word	256
	.word	-2122219135
	.word	-2122219135
	.word	-2122219135
	.word	16843009
	.word	-2122219135
	.word	-2122219135
	.word	-2122219135
	.word	-83559166
	.word	-2122219135
	.word	-2122219135
	.word	-2122219135
	.type	d5, @object
	.size	d5, 64
d5:
	.zero	64
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-229729666
	.word	-38282307
	.word	74730608
	.word	2032267884
	.word	-633199439
	.word	593008058
	.word	-894835677
	.word	-912030859
	.word	-2054072688
	.word	937540757
	.word	647601376
	.word	-1156046058
	.word	117687881
	.word	1717604013
	.word	-1494375236
	.word	-1986163008
	.type	d7, @object
	.size	d7, 64
d7:
	.word	-1807420325
	.word	-2096459714
	.word	1020163334
	.word	-1013540761
	.word	-260482846
	.word	-538621573
	.word	180362502
	.word	-1149407190
	.word	1833450071
	.word	1502104511
	.word	800959853
	.word	1040108538
	.word	1203472977
	.word	-156776914
	.word	-1632810546
	.word	644870167
	.type	d8, @object
	.size	d8, 64
d8:
	.word	1148925984
	.word	-329337376
	.word	534241280
	.word	-2009211281
	.word	748932112
	.word	555279109
	.word	-1918592294
	.word	1731441956
	.word	1561528303
	.word	634134370
	.word	-1932511483
	.word	-1581712710
	.word	1287379120
	.word	879111346
	.word	-1090824035
	.word	501490492
	.type	d9, @object
	.size	d9, 64
d9:
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.type	d10, @object
	.size	d10, 64
d10:
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.word	-2139062144
	.type	d11, @object
	.size	d11, 64
d11:
	.zero	64
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.word	-1
	.type	d14, @object
	.size	d14, 64
d14:
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.word	2147483632
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.word	-2139127681
	.type	d16, @object
	.size	d16, 64
d16:
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.word	2139127680
	.type	d17, @object
	.size	d17, 64
d17:
	.word	-718004596
	.word	1930371748
	.word	46461534
	.word	252713244
	.word	530257746
	.word	1030179937
	.word	-407554575
	.word	2100179229
	.word	-1209457204
	.word	-1291997018
	.word	-2123321015
	.word	-251348016
	.word	-1941
	.word	-1065704594
	.word	-213959950
	.word	-1475068800
	.type	d18, @object
	.size	d18, 64
d18:
	.word	363028923
	.word	-1729205430
	.word	694524662
	.word	-1748515245
	.word	-1732663432
	.word	1633020602
	.word	-23311265
	.word	-341132456
	.word	1292476994
	.word	-267309100
	.word	-1198513445
	.word	2056461284
	.word	294460811
	.word	-475053790
	.word	179376922
	.word	-164937705
	.type	d19, @object
	.size	d19, 64
d19:
	.word	435209731
	.word	-1016069617
	.word	-1053287629
	.word	427523572
	.word	-1950577398
	.word	357290161
	.word	869867985
	.word	1899352900
	.word	-904116464
	.word	1930922985
	.word	-112389920
	.word	-1518495688
	.word	666591133
	.word	-1411912
	.word	2130370977
	.word	955509892
	.type	d20, @object
	.size	d20, 64
d20:
	.word	1489445590
	.word	-982678674
	.word	-1596330735
	.word	1559066757
	.word	79887151
	.word	-1013159405
	.word	1406657522
	.word	1517725257
	.word	-1148903854
	.word	-824309788
	.word	-586491916
	.word	1128714823
	.word	-510718889
	.word	-1897259939
	.word	-2085358396
	.word	445439282
	.type	d21, @object
	.size	d21, 64
d21:
	.word	-764284323
	.word	1932168478
	.word	-776217256
	.word	-1882980368
	.word	377706372
	.word	445071396
	.word	673609415
	.word	-1766891161
	.word	392864223
	.word	2025267407
	.word	-934776056
	.word	588618981
	.word	2095196563
	.word	236733842
	.word	-1568538974
	.word	-1473600796
	.type	d22, @object
	.size	d22, 64
d22:
	.word	-792495872
	.word	-604791410
	.word	162822351
	.word	-904988
	.word	2062092157
	.word	-557543331
	.word	-1934331996
	.word	-1015806498
	.word	-374265810
	.word	-1449492461
	.word	49064841
	.word	-221760780
	.word	-2146295271
	.word	-770097443
	.word	1636448165
	.word	-2037771218
	.type	d23, @object
	.size	d23, 64
d23:
	.word	-1634464437
	.word	-1668278586
	.word	166492013
	.word	1077801477
	.word	2039379555
	.word	-1786865711
	.word	-267570892
	.word	1936289078
	.word	-1832407842
	.word	111587806
	.word	1465869533
	.word	-1422038276
	.word	2069143222
	.word	1407857874
	.word	-1972987471
	.word	-485585926
	.type	d24, @object
	.size	d24, 64
d24:
	.word	-2095983859
	.word	-977111102
	.word	-44644007
	.word	-930178146
	.word	-448568386
	.word	-270856084
	.word	72409237
	.word	-302192152
	.word	-1144799717
	.word	-296211326
	.word	1483605086
	.word	-1012714198
	.word	1000150604
	.word	-1323971873
	.word	853577243
	.word	570647794
	.type	d25, @object
	.size	d25, 64
d25:
	.word	-772043227
	.word	-2039581557
	.word	931805668
	.word	128577762
	.word	939343344
	.word	28546065
	.word	737334084
	.word	1360460424
	.word	-37172188
	.word	-1911289215
	.word	-2095974771
	.word	-17955877
	.word	2116432240
	.word	-452846149
	.word	1771236270
	.word	138138958
	.type	d26, @object
	.size	d26, 64
d26:
	.word	404233541
	.word	-88152348
	.word	2026603705
	.word	570734997
	.word	733111367
	.word	768697998
	.word	196118214
	.word	1296963715
	.word	-1678542800
	.word	950721418
	.word	-177207889
	.word	1244305139
	.word	777189858
	.word	1698128481
	.word	-751659670
	.word	-1999626837
	.type	d27, @object
	.size	d27, 64
d27:
	.word	2130934707
	.word	1996570450
	.word	-249443411
	.word	878734763
	.word	-616576251
	.word	-136294408
	.word	-1163117726
	.word	1384234911
	.word	-1359508525
	.word	-1427852587
	.word	1511767237
	.word	2052682349
	.word	-1275144604
	.word	-1391474596
	.word	791526845
	.word	2016450469
	.type	d28, @object
	.size	d28, 64
d28:
	.word	719512304
	.word	1101228537
	.word	-1068238255
	.word	-1842810117
	.word	-1365911580
	.word	116252543
	.word	339816164
	.word	1980534301
	.word	10025729
	.word	-841007926
	.word	-287694513
	.word	755999086
	.word	-1081881280
	.word	2141254228
	.word	-731000970
	.word	-1406935930
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5636
ct_out:
	.zero	5636
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
