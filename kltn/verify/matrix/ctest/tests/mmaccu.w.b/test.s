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
	mmaccu.w.b acc0, tr1, tr0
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
	mmaccu.w.b acc1, tr3, tr2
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
	mmaccu.w.b acc2, tr2, tr0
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
	mmaccu.w.b acc0, tr1, tr0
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
	mmaccu.w.b acc3, tr1, tr0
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
	mmaccu.w.b acc1, tr1, tr0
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
	mmaccu.w.b acc0, tr3, tr2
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
	mmaccu.w.b acc2, tr1, tr1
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
	mmaccu.w.b acc1, tr1, tr0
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
	mmaccu.w.b acc3, tr0, tr3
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
	.word 0x1a100a2b  # mmaccu.w.b acc0, tr1, tr0 (int4)  [phai bi tu choi]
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
	.word	-811237070
	.word	-1214279610
	.word	492093401
	.word	-1947325090
	.word	1736962064
	.word	-1921559313
	.word	1728517396
	.word	1534081822
	.word	1725070100
	.word	-344305433
	.word	-1821904960
	.word	-2123655980
	.word	-1160520729
	.word	1855605828
	.word	-856518730
	.word	470923881
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-1988154013
	.word	2031790890
	.word	1179815417
	.word	-714066110
	.word	778107445
	.word	-1335257415
	.word	1598196077
	.word	-187717386
	.word	-917806822
	.word	457682062
	.word	-1894159371
	.word	-877228094
	.word	-1954442437
	.word	-331639598
	.word	-2082696735
	.word	-539865919
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-1195373705
	.word	1339110630
	.word	-376435998
	.word	-1977878417
	.word	1322020615
	.word	1575214413
	.word	-610621931
	.word	699031764
	.word	1569622472
	.word	1497171696
	.word	1011399966
	.word	-1067586484
	.word	1086608778
	.word	-925995428
	.word	-1404208201
	.word	-1758976828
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
	.word	50463076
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
	.word	84148994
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
	.word	-1852147710
	.word	-1689752044
	.word	1550376666
	.word	1650022347
	.word	-429184423
	.word	-1762490906
	.word	1536753093
	.word	-154446659
	.word	-194126272
	.word	20716906
	.word	-183432
	.word	-268611212
	.word	11732063
	.word	948141636
	.word	1097479181
	.word	1837532556
	.type	d7, @object
	.size	d7, 64
d7:
	.word	968659512
	.word	1306647646
	.word	-464635735
	.word	1994904516
	.word	317128806
	.word	-932209611
	.word	1471612874
	.word	-1585970174
	.word	1259737622
	.word	1933404059
	.word	-473210289
	.word	-1494144630
	.word	956329417
	.word	-1580665402
	.word	-2037791983
	.word	-1967179676
	.type	d8, @object
	.size	d8, 64
d8:
	.word	-516996958
	.word	1624441910
	.word	462911412
	.word	1176434988
	.word	1010594146
	.word	398797601
	.word	-2023932743
	.word	942664356
	.word	734476719
	.word	890342191
	.word	-1902973253
	.word	2071372528
	.word	-2025673100
	.word	-1392032626
	.word	-1443662765
	.word	-64834430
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
	.word	1199004369
	.word	-2003141691
	.word	1092353682
	.word	-1251603384
	.word	814588047
	.word	-283372742
	.word	-835216155
	.word	-879461428
	.word	-1421900312
	.word	-1033443676
	.word	-2053663790
	.word	1942184942
	.word	1266594199
	.word	-1553546230
	.word	-1227493748
	.word	261214402
	.type	d18, @object
	.size	d18, 64
d18:
	.word	1042346215
	.word	-948772661
	.word	387539026
	.word	-718627478
	.word	456701561
	.word	-674816642
	.word	-1740136713
	.word	666133776
	.word	-1454489797
	.word	2011896995
	.word	1781000774
	.word	1668810827
	.word	1135991414
	.word	-1544197984
	.word	679806388
	.word	2046393043
	.type	d19, @object
	.size	d19, 64
d19:
	.word	1407382290
	.word	993553263
	.word	-791884205
	.word	183585730
	.word	546520586
	.word	1010833322
	.word	-175921947
	.word	659871106
	.word	38855344
	.word	1118753153
	.word	675830127
	.word	377435189
	.word	1853649973
	.word	-1208557057
	.word	-382165086
	.word	1537712663
	.type	d20, @object
	.size	d20, 64
d20:
	.word	-771689484
	.word	-448862954
	.word	750911350
	.word	-1897228749
	.word	-804521232
	.word	-2024297563
	.word	-1139076580
	.word	-1818451805
	.word	857646062
	.word	113137786
	.word	843965358
	.word	2146785668
	.word	630150406
	.word	557610684
	.word	-553024287
	.word	693682102
	.type	d21, @object
	.size	d21, 64
d21:
	.word	-1176275702
	.word	1505780201
	.word	515413416
	.word	-126947684
	.word	801073189
	.word	-201911333
	.word	544934781
	.word	1888712404
	.word	581647242
	.word	1499295217
	.word	469530847
	.word	611421140
	.word	642792645
	.word	-1640559591
	.word	2093311361
	.word	2109989903
	.type	d22, @object
	.size	d22, 64
d22:
	.word	-2092828335
	.word	1895866252
	.word	-1910238427
	.word	1397411889
	.word	805130157
	.word	440458121
	.word	175032157
	.word	-39703469
	.word	-1534788433
	.word	-1960965157
	.word	1020771558
	.word	-331980175
	.word	-933313491
	.word	-138744469
	.word	1127770075
	.word	1393398064
	.type	d23, @object
	.size	d23, 64
d23:
	.word	394929718
	.word	2078975546
	.word	1675264440
	.word	1448782005
	.word	564515229
	.word	-255576670
	.word	988987662
	.word	-570446160
	.word	1112681895
	.word	-1157721825
	.word	250181756
	.word	-2013663585
	.word	-54056070
	.word	-1945880608
	.word	764184888
	.word	765292441
	.type	d24, @object
	.size	d24, 64
d24:
	.word	-118007959
	.word	-1592089498
	.word	1771379308
	.word	-1426498600
	.word	-1503714050
	.word	-475926086
	.word	-14211123
	.word	1393074550
	.word	1844577627
	.word	1425205098
	.word	-1726014637
	.word	1700407522
	.word	1692491384
	.word	-717186679
	.word	1952383696
	.word	-1343029088
	.type	d25, @object
	.size	d25, 64
d25:
	.word	-274303171
	.word	-1573078143
	.word	1910278312
	.word	-7910100
	.word	1704777647
	.word	2088837095
	.word	-730191369
	.word	52514347
	.word	271722385
	.word	1304504166
	.word	514047163
	.word	1099441884
	.word	-307139967
	.word	-1054605509
	.word	-1205241644
	.word	-1111995323
	.type	d26, @object
	.size	d26, 64
d26:
	.word	-2124134929
	.word	-1586628494
	.word	-1440878146
	.word	-2110481942
	.word	-805996075
	.word	-1175427076
	.word	254102251
	.word	-1759826101
	.word	1358393834
	.word	-1574688167
	.word	-1238785243
	.word	-1985665158
	.word	813360097
	.word	1054781532
	.word	49700427
	.word	-719036210
	.type	d27, @object
	.size	d27, 64
d27:
	.word	319927466
	.word	809014913
	.word	828424662
	.word	237325939
	.word	-531919255
	.word	-2131588038
	.word	-1196459437
	.word	861342449
	.word	1399797209
	.word	-614121420
	.word	-1300217203
	.word	613429323
	.word	-2048809336
	.word	283059666
	.word	-1043718971
	.word	253830904
	.type	d28, @object
	.size	d28, 64
d28:
	.word	1098652924
	.word	1515460828
	.word	-1038081976
	.word	640803671
	.word	280082844
	.word	-217780904
	.word	1815244732
	.word	1364576605
	.word	1754909042
	.word	-1383852994
	.word	2136603859
	.word	491442286
	.word	1323367243
	.word	289552148
	.word	-1213266639
	.word	1894931020
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5636
ct_out:
	.zero	5636
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
