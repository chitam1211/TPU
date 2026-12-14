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
	sw	s6,0(sp)
 #APP
# 42 "test.c" 1
	# ---- CASE 01 [normal]
# 0 "" 2
 #NO_APP
	lui	s0,%hi(.LANCHOR0)
	addi	a1,s0,%lo(.LANCHOR0)
	li	a0,0
	addi	s0,s0,%lo(.LANCHOR0)
	call	ct_set
	addi	a1,s0,64
	li	a0,1
	call	ct_set
	addi	a1,s0,128
	li	a0,2
	call	ct_set
	addi	a1,s0,192
	li	a0,3
	call	ct_set
	addi	a1,s0,256
	li	a0,4
	call	ct_set
	addi	a1,s0,320
	li	a0,5
	call	ct_set
	addi	a1,s0,384
	li	a0,6
	call	ct_set
	addi	a1,s0,448
	li	a0,7
	call	ct_set
	li	t1,305418240
	addi	t1,t1,1656
	li	t0,0
 #APP
# 52 "test.c" 1
	mdupw.m.x tr1, t1  # mdupw.m.x tr1, t1 - t1 = 0x12345678
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4)
	lui	s6,%hi(ct_out)
	addi	a0,a0,%lo(ct_out+4)
	addi	s6,s6,%lo(ct_out)
	li	s5,1
	call	ct_dump
	sw	s5,0(s6)
 #APP
# 57 "test.c" 1
	# ---- CASE 02 [normal]
# 0 "" 2
 #NO_APP
	li	t1,-559038464
	addi	t1,t1,-273
	li	t0,0
 #APP
# 59 "test.c" 1
	mdupw.m.x acc0, t1  # mdupw.m.x acc0, t1 - t1 = 0xDEADBEEF
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+516)
	addi	a0,a0,%lo(ct_out+516)
	li	s4,2
	call	ct_dump
	sw	s4,0(s6)
 #APP
# 64 "test.c" 1
	# ---- CASE 03 [edge]
# 0 "" 2
 #NO_APP
	li	t0,0
	li	t1,-1
 #APP
# 66 "test.c" 1
	mdupw.m.x acc3, t1  # mdupw.m.x acc3, t1 - t1 = 0xFFFFFFFF
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1028)
	addi	a0,a0,%lo(ct_out+1028)
	li	s3,3
	call	ct_dump
	sw	s3,0(s6)
 #APP
# 71 "test.c" 1
	# ---- CASE 04 [edge]
# 0 "" 2
 #NO_APP
	li	t0,0
	li	t1,0
 #APP
# 73 "test.c" 1
	mdupw.m.x tr3, t1  # mdupw.m.x tr3, t1 - t1 = 0x00000000
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1540)
	addi	a0,a0,%lo(ct_out+1540)
	li	s2,4
	call	ct_dump
	sw	s2,0(s6)
 #APP
# 78 "test.c" 1
	# ---- CASE 05 [edge]
# 0 "" 2
 #NO_APP
	li	t0,0
	li	t1,0
 #APP
# 80 "test.c" 1
	msettilemi 1
# 0 "" 2
# 82 "test.c" 1
	msettileni 1
# 0 "" 2
# 84 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t1,-2147483648
	add	t1,t1,s5
 #APP
# 86 "test.c" 1
	mdupw.m.x tr0, t1  # mdupw.m.x tr0, t1 - t1 = 0x80000001
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	li	s1,5
	call	ct_dump
	sw	s1,0(s6)
 #APP
# 91 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,512
	call	ct_set
	mv	a0,s5
	addi	a1,s0,576
	call	ct_set
	mv	a0,s4
	addi	a1,s0,640
	call	ct_set
	mv	a0,s3
	addi	a1,s0,704
	call	ct_set
	mv	a0,s2
	addi	a1,s0,768
	call	ct_set
	mv	a0,s1
	addi	a1,s0,832
	call	ct_set
	addi	a1,s0,896
	li	a0,6
	call	ct_set
	addi	a1,s0,960
	li	a0,7
	call	ct_set
	li	t0,0
	li	t1,171
 #APP
# 101 "test.c" 1
	.word 0x3c60012b  # mdupb.m.x tr2, t1  [phai bi tu choi]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2564)
	addi	a0,a0,%lo(ct_out+2564)
	call	ct_dump
	lw	ra,28(sp)
	lw	s0,24(sp)
	li	a5,6
	sw	a5,0(s6)
	lw	s1,20(sp)
	lw	s2,16(sp)
	lw	s3,12(sp)
	lw	s4,8(sp)
	lw	s5,4(sp)
	lw	s6,0(sp)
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
	.word	982041309
	.word	494197935
	.word	-1985019991
	.word	1951427653
	.word	758178098
	.word	368978804
	.word	-170675073
	.word	-1173881381
	.word	1654065845
	.word	1601989304
	.word	1568826158
	.word	-1671794567
	.word	410422157
	.word	2081415845
	.word	-153643257
	.word	852428302
	.type	d1, @object
	.size	d1, 64
d1:
	.word	711412208
	.word	-1909618874
	.word	463930895
	.word	238920028
	.word	-1276995979
	.word	-1915394316
	.word	-1053125371
	.word	2011917100
	.word	-1416388581
	.word	-1863994382
	.word	791707287
	.word	1780467547
	.word	1383398345
	.word	813026814
	.word	2019859267
	.word	102377777
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-1827028145
	.word	1596891198
	.word	-672689917
	.word	1969474305
	.word	1664745956
	.word	2071204988
	.word	-1833612220
	.word	817900170
	.word	-511609711
	.word	1842908905
	.word	1499766110
	.word	638655539
	.word	1840237105
	.word	-1652189835
	.word	-1215318636
	.word	-765755477
	.type	d3, @object
	.size	d3, 64
d3:
	.word	-745252814
	.word	-153972724
	.word	2146798111
	.word	1903743209
	.word	435157883
	.word	-353040903
	.word	652526715
	.word	-360417795
	.word	1686479598
	.word	-1368153620
	.word	-1050283704
	.word	1551081311
	.word	1981265507
	.word	-1499619952
	.word	-750970160
	.word	500219640
	.type	d4, @object
	.size	d4, 64
d4:
	.word	-311455017
	.word	1250082502
	.word	-644928790
	.word	-3346716
	.word	-185279893
	.word	-91998967
	.word	1048901848
	.word	605627772
	.word	-41587073
	.word	1170800257
	.word	319577246
	.word	-1961122666
	.word	-891125022
	.word	-1776783521
	.word	-1281124673
	.word	916442763
	.type	d5, @object
	.size	d5, 64
d5:
	.word	1264223966
	.word	-785578012
	.word	1106111740
	.word	-481493120
	.word	846150332
	.word	1318827953
	.word	1265432008
	.word	-672078316
	.word	1454553255
	.word	162555148
	.word	-2129130538
	.word	-671015800
	.word	-846829426
	.word	-1527396918
	.word	2007351046
	.word	-496198276
	.type	d6, @object
	.size	d6, 64
d6:
	.word	213390065
	.word	692731088
	.word	897211672
	.word	2021326392
	.word	801652594
	.word	320244202
	.word	-410409204
	.word	-1058895264
	.word	1260040642
	.word	1529078551
	.word	1694341461
	.word	-778712790
	.word	-1450817613
	.word	-636884712
	.word	1806338191
	.word	-591647871
	.type	d7, @object
	.size	d7, 64
d7:
	.word	-400115862
	.word	-1849539607
	.word	676737357
	.word	-371642098
	.word	1921572414
	.word	668122338
	.word	1074877995
	.word	-662536276
	.word	1331271411
	.word	-921196217
	.word	-1871043453
	.word	-1819303064
	.word	833549990
	.word	380568718
	.word	-12943821
	.word	631081602
	.type	d8, @object
	.size	d8, 64
d8:
	.word	-2127934604
	.word	-720251837
	.word	1017612191
	.word	-1830788033
	.word	878604645
	.word	2024115376
	.word	572871467
	.word	-732041959
	.word	-1856866578
	.word	-1556359086
	.word	1665995848
	.word	1236870665
	.word	-1953570016
	.word	-2132465440
	.word	461335369
	.word	-1972784608
	.type	d9, @object
	.size	d9, 64
d9:
	.word	-1174228551
	.word	657241075
	.word	-804740580
	.word	1349260319
	.word	-1082053885
	.word	1481103038
	.word	1799732047
	.word	403826196
	.word	1579037033
	.word	1724809807
	.word	1535232144
	.word	-988206139
	.word	1664230097
	.word	-976553260
	.word	-1343592456
	.word	-330303317
	.type	d10, @object
	.size	d10, 64
d10:
	.word	1431727532
	.word	1095495981
	.word	-159195174
	.word	544433876
	.word	-1397371560
	.word	1261806702
	.word	-1530912701
	.word	-933167843
	.word	-320583696
	.word	-1222865233
	.word	1394038626
	.word	-359635218
	.word	584110840
	.word	995957149
	.word	-1444378199
	.word	-583958021
	.type	d11, @object
	.size	d11, 64
d11:
	.word	-1413302366
	.word	-1098840281
	.word	322317176
	.word	242955135
	.word	1840912285
	.word	-1412439545
	.word	964847127
	.word	-613598972
	.word	215580942
	.word	1970063222
	.word	-1200588025
	.word	872369783
	.word	-497897886
	.word	538159433
	.word	-1038250260
	.word	456770229
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-1913314827
	.word	1355634056
	.word	673181117
	.word	-154242429
	.word	-46467984
	.word	432470849
	.word	1300983065
	.word	518456684
	.word	58455086
	.word	-1448233954
	.word	1582163080
	.word	-1459766621
	.word	-822941112
	.word	1691528173
	.word	-1776848599
	.word	-2126605376
	.type	d13, @object
	.size	d13, 64
d13:
	.word	456885718
	.word	6567336
	.word	-1940067186
	.word	-1564196858
	.word	646785513
	.word	-1082349301
	.word	584999062
	.word	393543646
	.word	-836968442
	.word	-2037194812
	.word	-565897122
	.word	1033104306
	.word	-253020491
	.word	1298566264
	.word	-475026881
	.word	691629304
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-700966705
	.word	-810916795
	.word	1514989432
	.word	1991451489
	.word	1342707722
	.word	-2113748877
	.word	-191362591
	.word	-838541926
	.word	381605627
	.word	685273323
	.word	1239932632
	.word	1616872921
	.word	-1679694851
	.word	-1008620127
	.word	-1986924714
	.word	623807908
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-796217272
	.word	681702446
	.word	-1925247860
	.word	-1039557169
	.word	-621283364
	.word	-1986615537
	.word	-1791368974
	.word	2066942129
	.word	-706738661
	.word	853635198
	.word	287724114
	.word	922083584
	.word	-214242368
	.word	-137307887
	.word	-15742628
	.word	-624999324
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 3076
ct_out:
	.zero	3076
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
