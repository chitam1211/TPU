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
	mmin.w.mv.i acc0, acc1, acc2, 0  # mmin.w.mv.i acc0, acc1, acc2[0]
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
	mmin.w.mv.i acc3, acc2, acc0, 2  # mmin.w.mv.i acc3, acc2, acc0[2]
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
	mmin.w.mv.i acc3, acc1, acc2, 3  # mmin.w.mv.i acc3, acc1, acc2[3]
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
	mmin.w.mv.i acc0, acc1, acc2, 1  # mmin.w.mv.i acc0, acc1, acc2[1]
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
	mmin.w.mv.i acc0, acc1, acc2, 3  # mmin.w.mv.i acc0, acc1, acc2[3]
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
	mmin.w.mv.i acc1, acc1, acc2, 0  # mmin.w.mv.i acc1, acc1, acc2[0]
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
	mmin.w.mv.i acc2, acc1, acc2, 1  # mmin.w.mv.i acc2, acc1, acc2[1]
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
	mmin.w.mv.i acc1, acc0, acc3, 2  # mmin.w.mv.i acc1, acc0, acc3[2]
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
	mmin.w.mv.i acc0, acc1, acc2, 0  # mmin.w.mv.i acc0, acc1, acc2[0]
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
	mmin.w.mv.i acc1, acc3, acc0, 0  # mmin.w.mv.i acc1, acc3, acc0[0]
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
	.word 0x6453122b  # mmin.w.mv.i (s_size = d_size = 00)  [phai bi tu choi]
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
	mmin.w.mv.i acc0, acc1, acc2, 4  # mmin.w.mv.i acc0, acc1, acc2[4]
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
	.word	-1149008950
	.word	-1667652660
	.word	1408363081
	.word	2101051061
	.word	2014594851
	.word	-237355503
	.word	1097067804
	.word	128582968
	.word	-2058379535
	.word	-886523829
	.word	-1800761927
	.word	-1937963772
	.word	-1522093575
	.word	-2118808166
	.word	1792703920
	.word	-2039927069
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-1859790997
	.word	545931577
	.word	2055812666
	.word	2143294452
	.word	-332926838
	.word	483031709
	.word	-1347494661
	.word	1141318632
	.word	744432283
	.word	1758758536
	.word	-340481007
	.word	711413701
	.word	-329593733
	.word	446443219
	.word	-1340516964
	.word	1635622320
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-388170233
	.word	1068977869
	.word	1645686333
	.word	-736851259
	.word	-15527621
	.word	-138033990
	.word	1646581423
	.word	-1904473824
	.word	-666986777
	.word	-1708280826
	.word	-429404153
	.word	1795237228
	.word	1292981676
	.word	528562583
	.word	2124043676
	.word	-1891052038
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
	.word	1113053942
	.word	-1201224914
	.word	792018771
	.word	-1612762750
	.word	1020354271
	.word	1494342125
	.word	737008447
	.word	1824319081
	.word	-758254529
	.word	1687222133
	.word	-452564728
	.word	1214064239
	.word	-74595336
	.word	182441127
	.word	2135101727
	.word	821922743
	.type	d6, @object
	.size	d6, 64
d6:
	.word	672845746
	.word	78355039
	.word	-68580324
	.word	2045923263
	.word	271771760
	.word	2038957911
	.word	-1283367914
	.word	-1468671018
	.word	480092500
	.word	-1782963083
	.word	1292785968
	.word	-607559745
	.word	1632380092
	.word	1631928985
	.word	-30320955
	.word	-210045532
	.type	d7, @object
	.size	d7, 64
d7:
	.word	-196053097
	.word	1305951197
	.word	1841642820
	.word	-1969757769
	.word	-2013848593
	.word	-1034580187
	.word	1068708255
	.word	-1363112227
	.word	1312358217
	.word	-208974870
	.word	1766522406
	.word	-1693046175
	.word	783694156
	.word	1565624902
	.word	-1344128303
	.word	1721447548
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
	.word	-767060238
	.word	1202581149
	.word	-1985577492
	.word	1740113813
	.word	-104068029
	.word	-1182289771
	.word	723030195
	.word	-648867284
	.word	1928120017
	.word	1885754229
	.word	-708477325
	.word	1710881576
	.word	2027766964
	.word	-1484465330
	.word	-234550051
	.word	1981524202
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-644174866
	.word	-1617704376
	.word	478623528
	.word	-1772944305
	.word	-2004938353
	.word	1784929577
	.word	1979692276
	.word	165345078
	.word	570964664
	.word	-841323318
	.word	-1712533961
	.word	-1392383133
	.word	1002331778
	.word	-355919828
	.word	1712854482
	.word	-818532399
	.type	d14, @object
	.size	d14, 64
d14:
	.word	880078231
	.word	1188537376
	.word	-1441050786
	.word	-449503287
	.word	-1605319012
	.word	1757830789
	.word	-1520666144
	.word	2146592567
	.word	-2072012075
	.word	686284650
	.word	-344313870
	.word	-336785759
	.word	-1208484196
	.word	2042591979
	.word	1967057650
	.word	-1266399287
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-623995840
	.word	664572462
	.word	262724100
	.word	1393199326
	.word	138874288
	.word	1906191975
	.word	-1599023898
	.word	-1987263746
	.word	-486374589
	.word	2081317948
	.word	1146020576
	.word	1132485463
	.word	739695613
	.word	-1379779895
	.word	-1289292962
	.word	2060559101
	.type	d16, @object
	.size	d16, 64
d16:
	.word	-30121781
	.word	-820247122
	.word	-703646015
	.word	1925507387
	.word	-39196880
	.word	-767018388
	.word	1738214007
	.word	847639009
	.word	-1389360271
	.word	-1749248869
	.word	-1184005086
	.word	-1146225066
	.word	51594556
	.word	-703020956
	.word	-548384962
	.word	818279389
	.type	d17, @object
	.size	d17, 64
d17:
	.word	-1845390946
	.word	2096661230
	.word	-1845797574
	.word	-1554449402
	.word	1621325275
	.word	215289119
	.word	1391492842
	.word	932200238
	.word	-924615806
	.word	-1652990533
	.word	-1300653631
	.word	-507343679
	.word	981826679
	.word	454035574
	.word	-1066682430
	.word	1328882664
	.type	d18, @object
	.size	d18, 64
d18:
	.word	1187680979
	.word	-1642284822
	.word	721542947
	.word	-1714164598
	.word	1052725062
	.word	-761747163
	.word	1302967019
	.word	-135953304
	.word	-238740719
	.word	1911232124
	.word	-1874125850
	.word	-362479850
	.word	-187798434
	.word	1833786066
	.word	-967491767
	.word	967835228
	.type	d19, @object
	.size	d19, 64
d19:
	.word	834855088
	.word	1133295690
	.word	1096352756
	.word	371160782
	.word	-475071537
	.word	473293704
	.word	-1919021041
	.word	-999918953
	.word	1985398622
	.word	226104751
	.word	1738507651
	.word	-1543043288
	.word	1328736335
	.word	2046643397
	.word	1642946849
	.word	-1754216449
	.type	d20, @object
	.size	d20, 64
d20:
	.word	-972621894
	.word	-1704154744
	.word	709584578
	.word	1012890146
	.word	569314380
	.word	-1053073028
	.word	45021822
	.word	493828952
	.word	7323410
	.word	1372893512
	.word	-2074538518
	.word	-556818255
	.word	-1331315871
	.word	766609485
	.word	1320366525
	.word	1958366330
	.type	d21, @object
	.size	d21, 64
d21:
	.word	-73108596
	.word	-629753040
	.word	1570292554
	.word	2093635578
	.word	-19411008
	.word	-382635033
	.word	1347211958
	.word	-1974865929
	.word	-687879752
	.word	-148119124
	.word	-755737373
	.word	-324905933
	.word	-952466552
	.word	114476565
	.word	-547760221
	.word	251685720
	.type	d22, @object
	.size	d22, 64
d22:
	.word	-1239670006
	.word	-733098808
	.word	2074391673
	.word	-1639444464
	.word	384549199
	.word	190145419
	.word	661880817
	.word	1448072076
	.word	-1754509589
	.word	850560553
	.word	795329637
	.word	722925255
	.word	-982094727
	.word	1298012970
	.word	-1343158714
	.word	571519912
	.type	d23, @object
	.size	d23, 64
d23:
	.word	371653072
	.word	-113816078
	.word	1170633080
	.word	973701130
	.word	-366324389
	.word	-1659478181
	.word	-1450503984
	.word	1220267957
	.word	1331070535
	.word	-1189945161
	.word	-427116228
	.word	668174891
	.word	-710059216
	.word	-1609468876
	.word	-931152650
	.word	-1580906330
	.type	d24, @object
	.size	d24, 64
d24:
	.word	-302206610
	.word	-230503180
	.word	-709963750
	.word	1134785954
	.word	-1767214951
	.word	2141003121
	.word	1505264702
	.word	598717943
	.word	1475923740
	.word	-1789972918
	.word	-382722123
	.word	-846518938
	.word	-1897811042
	.word	-389250647
	.word	718603383
	.word	368506583
	.type	d25, @object
	.size	d25, 64
d25:
	.word	856962151
	.word	1382059089
	.word	-1541026211
	.word	164339307
	.word	647334641
	.word	1251651663
	.word	-1427648212
	.word	748441575
	.word	90601645
	.word	993535904
	.word	1741859233
	.word	-1891669235
	.word	-1981589468
	.word	911624721
	.word	2101949435
	.word	276565123
	.type	d26, @object
	.size	d26, 64
d26:
	.word	-757435391
	.word	-1001755536
	.word	-635564398
	.word	-557514714
	.word	1449458080
	.word	-323902798
	.word	1985737936
	.word	1470965572
	.word	-323175990
	.word	-952408541
	.word	-1100359158
	.word	-213976222
	.word	-1877867428
	.word	1564568568
	.word	-1898050768
	.word	-1453015878
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 6148
ct_out:
	.zero	6148
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
