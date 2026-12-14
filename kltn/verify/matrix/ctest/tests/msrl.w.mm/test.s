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
	msrl.w.mm acc0, acc1, acc2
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
	msrl.w.mm acc3, acc2, acc0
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
	msrl.w.mm acc3, acc1, acc2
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
	msrl.w.mm acc0, acc1, acc2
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
	msrl.w.mm acc1, acc1, acc2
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
	msrl.w.mm acc2, acc2, acc2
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
	msrl.w.mm acc1, acc0, acc3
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
	msrl.w.mm acc0, acc1, acc2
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
	msrl.w.mm acc1, acc3, acc0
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
	.word 0x87d3122b  # msrl.w.mm (s_size = d_size = 00)  [phai bi tu choi]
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
	.word	1323526513
	.word	833766393
	.word	-1592217645
	.word	-930973424
	.word	-1916279109
	.word	-1221065932
	.word	1785071736
	.word	-518319873
	.word	1751316191
	.word	-2099171793
	.word	299703788
	.word	287044341
	.word	278239484
	.word	457764384
	.word	454689438
	.word	-201371701
	.type	d1, @object
	.size	d1, 64
d1:
	.word	311758309
	.word	1800098861
	.word	-478699098
	.word	1560591018
	.word	229213679
	.word	-2065182099
	.word	1370852657
	.word	1098534290
	.word	1756717710
	.word	1178696085
	.word	266259181
	.word	-349734523
	.word	1751955841
	.word	-759736823
	.word	-1741256229
	.word	-156827530
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-1511596936
	.word	593858425
	.word	-1162935076
	.word	645684471
	.word	1154919860
	.word	-962249468
	.word	1982476693
	.word	1967655773
	.word	1647284236
	.word	690504681
	.word	-923478486
	.word	-869306483
	.word	1506778976
	.word	-778450823
	.word	-1877900508
	.word	-854675474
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
	.word	-941767708
	.word	1104809977
	.word	696304815
	.word	-1595049995
	.word	1121027535
	.word	-302114510
	.word	1421713431
	.word	-1687830444
	.word	-2132791101
	.word	-764607029
	.word	-944788453
	.word	-1927452901
	.word	448203641
	.word	1584827336
	.word	1438325328
	.word	706510724
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-528145562
	.word	1624730193
	.word	779510254
	.word	2104926468
	.word	-891941004
	.word	-1865387948
	.word	-2018501565
	.word	1932796645
	.word	-1918536705
	.word	675863391
	.word	64245061
	.word	512212571
	.word	-1167750323
	.word	1235661661
	.word	1929098604
	.word	306237260
	.type	d7, @object
	.size	d7, 64
d7:
	.word	-663688603
	.word	218296241
	.word	-1012124551
	.word	-728195150
	.word	-669694
	.word	1597811392
	.word	-1175275769
	.word	361593759
	.word	661244891
	.word	1518011109
	.word	-1831141576
	.word	1743576927
	.word	624243530
	.word	-2033425968
	.word	2102690507
	.word	-1158570789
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
	.word	842188793
	.word	1523643037
	.word	1631543830
	.word	781726111
	.word	148448204
	.word	507879783
	.word	1668330797
	.word	-1965448048
	.word	1360798982
	.word	1520326101
	.word	-1397383780
	.word	436160646
	.word	56497299
	.word	1610104582
	.word	689704215
	.word	-800965615
	.type	d11, @object
	.size	d11, 64
d11:
	.word	1976443391
	.word	-1869509066
	.word	439761231
	.word	-416511261
	.word	979908387
	.word	-567151188
	.word	-905536284
	.word	-1458968395
	.word	1675522996
	.word	-503807068
	.word	759982129
	.word	-188529531
	.word	-664254127
	.word	1563226370
	.word	1655938115
	.word	425102070
	.type	d12, @object
	.size	d12, 64
d12:
	.word	2124375120
	.word	-551111889
	.word	-1727663218
	.word	-1136937895
	.word	-897505236
	.word	-1311440793
	.word	-1344017065
	.word	450833285
	.word	-403472017
	.word	-2030203628
	.word	678722735
	.word	1612783004
	.word	-1832419108
	.word	-726521622
	.word	164138189
	.word	804351494
	.type	d13, @object
	.size	d13, 64
d13:
	.word	2085726377
	.word	196669226
	.word	599655651
	.word	-1427793365
	.word	-63954647
	.word	-1956318080
	.word	2049515820
	.word	-1718913740
	.word	972708950
	.word	-1525989311
	.word	-1534684806
	.word	1591957449
	.word	1616888045
	.word	961914345
	.word	1404272596
	.word	-1137148207
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-635509674
	.word	196251968
	.word	775560689
	.word	1657728934
	.word	319284061
	.word	-351375509
	.word	-950584928
	.word	1440999178
	.word	1181167845
	.word	1043047068
	.word	-1201616902
	.word	1853967807
	.word	-1649178761
	.word	1486252525
	.word	-1397785084
	.word	-586224210
	.type	d15, @object
	.size	d15, 64
d15:
	.word	1453178327
	.word	-490725538
	.word	-861190818
	.word	-1294267625
	.word	-1999209826
	.word	-1678360333
	.word	1593978878
	.word	-1394337580
	.word	999139728
	.word	-673429075
	.word	-1930625256
	.word	-1940271029
	.word	-900362701
	.word	-1242184265
	.word	-538617396
	.word	1674486401
	.type	d16, @object
	.size	d16, 64
d16:
	.word	-541543749
	.word	446249884
	.word	664299963
	.word	-2054403334
	.word	-2044213135
	.word	-362236912
	.word	1710407866
	.word	1712706355
	.word	-1061012286
	.word	-1843855097
	.word	-1653921402
	.word	962849513
	.word	2097092639
	.word	915127643
	.word	2031217161
	.word	1812502954
	.type	d17, @object
	.size	d17, 64
d17:
	.word	-793146938
	.word	-877758773
	.word	-1989981220
	.word	1421873658
	.word	-843351857
	.word	1455644662
	.word	266164803
	.word	1703157598
	.word	-175529666
	.word	-1814368470
	.word	7734388
	.word	112215113
	.word	-1759437027
	.word	194971977
	.word	1012816427
	.word	-1684681609
	.type	d18, @object
	.size	d18, 64
d18:
	.word	224473188
	.word	-1908825864
	.word	-396531921
	.word	-527312510
	.word	-1163997698
	.word	1697982288
	.word	812299682
	.word	-1541128711
	.word	-833999965
	.word	252099932
	.word	1293698646
	.word	-337883609
	.word	610988419
	.word	-1261636801
	.word	-1066633680
	.word	-151510125
	.type	d19, @object
	.size	d19, 64
d19:
	.word	-734305060
	.word	1154118721
	.word	-1759914502
	.word	1661299541
	.word	-1654774790
	.word	1657855787
	.word	-930541080
	.word	1330935628
	.word	-1372013662
	.word	501041586
	.word	1381257424
	.word	-1334035105
	.word	-1481077299
	.word	-1722152784
	.word	-1190052897
	.word	2083447511
	.type	d20, @object
	.size	d20, 64
d20:
	.word	-157053183
	.word	1344446549
	.word	714890511
	.word	2094299725
	.word	222154450
	.word	-1754657488
	.word	-115122323
	.word	-1537206339
	.word	1414851601
	.word	1419297114
	.word	-1271782794
	.word	-1780950353
	.word	-2035260280
	.word	-459552275
	.word	-1147072782
	.word	1742737497
	.type	d21, @object
	.size	d21, 64
d21:
	.word	1950986682
	.word	898035649
	.word	1671807732
	.word	-557803337
	.word	811097916
	.word	-1930566756
	.word	519997887
	.word	-1073873999
	.word	-481071851
	.word	-1074767844
	.word	-615389181
	.word	582695009
	.word	1206509848
	.word	-593237463
	.word	807386271
	.word	1544940778
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5124
ct_out:
	.zero	5124
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
