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
	mmul.w.mm acc0, acc1, acc2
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
	mmul.w.mm acc3, acc2, acc0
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
	mmul.w.mm acc3, acc1, acc2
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
	mmul.w.mm acc0, acc1, acc2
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
	mmul.w.mm acc1, acc1, acc2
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
	mmul.w.mm acc2, acc2, acc2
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
	mmul.w.mm acc1, acc0, acc3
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
	mmul.w.mm acc0, acc1, acc2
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
	mmul.w.mm acc1, acc3, acc0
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
	.word 0x27d3122b  # mmul.w.mm (s_size = d_size = 00)  [phai bi tu choi]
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
	.word	-1591649438
	.word	333612191
	.word	-1480246897
	.word	200487988
	.word	868191763
	.word	-1201811707
	.word	1842749924
	.word	1615755218
	.word	227000189
	.word	552403915
	.word	-697112368
	.word	-1973526221
	.word	582290787
	.word	1697879393
	.word	626435024
	.word	-1593403713
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-886079930
	.word	-38534595
	.word	-1063909189
	.word	1488902861
	.word	-1990846942
	.word	2047882410
	.word	1820385871
	.word	-1843672258
	.word	-1900921167
	.word	-425927
	.word	1209307021
	.word	1151566898
	.word	-1554420083
	.word	-905369697
	.word	842636601
	.word	222117519
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-1325242242
	.word	272493183
	.word	938729589
	.word	1267662218
	.word	-1803796852
	.word	-1554017499
	.word	1159273259
	.word	160599273
	.word	485062985
	.word	-846983936
	.word	-1336133335
	.word	-1813606441
	.word	1978790261
	.word	-356537723
	.word	112028061
	.word	-1670067035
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
	.word	-1768157283
	.word	982570147
	.word	-250115797
	.word	-2002545439
	.word	1603028921
	.word	-1076673928
	.word	1614775089
	.word	-1046476578
	.word	-578342956
	.word	-1462991
	.word	320342350
	.word	-1612530207
	.word	349051699
	.word	1684192204
	.word	-1886215603
	.word	-850355422
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-615809286
	.word	1471487763
	.word	1805333127
	.word	-1605043751
	.word	-1991459188
	.word	1453328162
	.word	-540866877
	.word	-828832787
	.word	-1088178072
	.word	1801935965
	.word	1084149993
	.word	2110446404
	.word	1418109935
	.word	1765000383
	.word	-341188925
	.word	-135154143
	.type	d7, @object
	.size	d7, 64
d7:
	.word	1207855502
	.word	1508883162
	.word	1500375643
	.word	-2042879600
	.word	-313724634
	.word	1396729887
	.word	246600368
	.word	-554024696
	.word	-1482365927
	.word	288657736
	.word	1842379111
	.word	-1349714915
	.word	28751550
	.word	-1152990773
	.word	1938357665
	.word	-224984805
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
	.word	366335565
	.word	-1522731598
	.word	-1070747522
	.word	527374771
	.word	-2049034399
	.word	-1313779941
	.word	-2058307106
	.word	815385352
	.word	1405561238
	.word	-1293480539
	.word	-1404593708
	.word	-2053395981
	.word	2040465402
	.word	671473227
	.word	2045187498
	.word	608539357
	.type	d11, @object
	.size	d11, 64
d11:
	.word	543452358
	.word	-1760293595
	.word	1631330387
	.word	263341136
	.word	2091248353
	.word	-5045622
	.word	1287874164
	.word	-1195752956
	.word	1597171402
	.word	-425804432
	.word	-478011980
	.word	-1019858018
	.word	1014643277
	.word	-2047519116
	.word	191191037
	.word	-947153029
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-446565852
	.word	-1286670712
	.word	-1281520183
	.word	-157060658
	.word	1941134389
	.word	-1480330539
	.word	1624545374
	.word	585064795
	.word	-376012015
	.word	-1161310156
	.word	462741159
	.word	-937762879
	.word	-189124323
	.word	-1673349049
	.word	-1072872254
	.word	-807838210
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-1715174926
	.word	-2047994037
	.word	-1344913960
	.word	3901222
	.word	-1783427519
	.word	-651482932
	.word	1734853616
	.word	764702562
	.word	1128844343
	.word	-219432183
	.word	1877926043
	.word	348888820
	.word	382972595
	.word	-1568823509
	.word	-412926458
	.word	-309926068
	.type	d14, @object
	.size	d14, 64
d14:
	.word	818229401
	.word	283870531
	.word	-1312130144
	.word	-210291404
	.word	910894030
	.word	1464094945
	.word	-1652120979
	.word	1933726564
	.word	-571793785
	.word	-2036773602
	.word	-706088699
	.word	-1525811802
	.word	-278731357
	.word	1590206299
	.word	-2055392964
	.word	-119074928
	.type	d15, @object
	.size	d15, 64
d15:
	.word	2145307889
	.word	-558237181
	.word	1338124320
	.word	242389790
	.word	-639491087
	.word	-1229820863
	.word	-1226482703
	.word	849643113
	.word	-1531051842
	.word	-1020196202
	.word	1450485433
	.word	1930390545
	.word	-1528987687
	.word	-1155928934
	.word	2057148559
	.word	-337308090
	.type	d16, @object
	.size	d16, 64
d16:
	.word	-940721278
	.word	1335054838
	.word	330927077
	.word	-1639353489
	.word	-1429832713
	.word	2123060708
	.word	384519456
	.word	100594228
	.word	-1594363670
	.word	-1636438034
	.word	-1719725204
	.word	58877450
	.word	740691186
	.word	1409390898
	.word	-825780082
	.word	946354016
	.type	d17, @object
	.size	d17, 64
d17:
	.word	-1227456811
	.word	1469982075
	.word	1855318040
	.word	-1116881259
	.word	563117570
	.word	1802027544
	.word	-1166865508
	.word	1648030033
	.word	598927982
	.word	392082197
	.word	-550321940
	.word	-1376383273
	.word	1633773831
	.word	-980295803
	.word	736260604
	.word	-1192455860
	.type	d18, @object
	.size	d18, 64
d18:
	.word	323597342
	.word	-1686444183
	.word	1914239479
	.word	-1825834656
	.word	-81575268
	.word	-959303430
	.word	996026753
	.word	-2124712474
	.word	-1504231572
	.word	-535917036
	.word	63763900
	.word	-1512580390
	.word	1357073406
	.word	-1188247136
	.word	1165303878
	.word	1555915884
	.type	d19, @object
	.size	d19, 64
d19:
	.word	507528987
	.word	876076743
	.word	989637084
	.word	-827280153
	.word	152588913
	.word	-389623729
	.word	-1484756723
	.word	1225207653
	.word	-1599161790
	.word	-1520304267
	.word	594793561
	.word	1303020139
	.word	1428365234
	.word	1623656648
	.word	-1885909788
	.word	1476872275
	.type	d20, @object
	.size	d20, 64
d20:
	.word	1378555034
	.word	-67527886
	.word	1251721972
	.word	1978006737
	.word	-123005220
	.word	-252547093
	.word	-2081428159
	.word	1822527104
	.word	-410342239
	.word	-2144377484
	.word	-850140633
	.word	-1122853317
	.word	-779028719
	.word	194568556
	.word	804484327
	.word	434591555
	.type	d21, @object
	.size	d21, 64
d21:
	.word	1014699144
	.word	655993389
	.word	266741324
	.word	554777708
	.word	1168538711
	.word	221353208
	.word	1992973415
	.word	-824979855
	.word	-1769516990
	.word	-345803248
	.word	471528663
	.word	276045092
	.word	-676040537
	.word	-1218663751
	.word	555587931
	.word	-899096405
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5124
ct_out:
	.zero	5124
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
