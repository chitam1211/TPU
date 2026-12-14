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
# 135 "test.c" 1
	# ---- CASE 01 [normal]
# 0 "" 2
 #NO_APP
	lui	s0,%hi(.LANCHOR0)
	addi	a1,s0,%lo(.LANCHOR0)
	li	a0,0
	call	ct_set
	addi	s0,s0,%lo(.LANCHOR0)
	addi	a1,s0,64
	li	a0,3
	call	ct_set
	addi	a1,s0,128
	li	a0,1
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 140 "test.c" 1
	msettilemi 1
# 0 "" 2
# 142 "test.c" 1
	msettileni 4
# 0 "" 2
# 144 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	lui	s3,%hi(ct_src)
	addi	s3,s3,%lo(ct_src)
	addi	s5,s3,256
	mv	t0,s5
	li	t1,16
 #APP
# 146 "test.c" 1
	mlbe32 tr0, (t0), t1  # mlbe32 tr0, (t0), t1 - base +0x100, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4)
	lui	s1,%hi(ct_out)
	addi	a0,a0,%lo(ct_out+4)
	addi	s1,s1,%lo(ct_out)
	li	s2,1
	call	ct_dump
	sw	s2,0(s1)
 #APP
# 151 "test.c" 1
	# ---- CASE 02 [normal]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,192
	call	ct_set
	addi	a1,s0,256
	li	a0,3
	call	ct_set
	addi	a1,s0,320
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 156 "test.c" 1
	msettilemi 1
# 0 "" 2
# 158 "test.c" 1
	msettileni 4
# 0 "" 2
# 160 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	li	t1,32
	addi	t0,s3,512
 #APP
# 162 "test.c" 1
	mlbe32 tr0, (t0), t1  # mlbe32 tr0, (t0), t1 - base +0x200, stride 32
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+516)
	addi	a0,a0,%lo(ct_out+516)
	call	ct_dump
	li	a5,2
	sw	a5,0(s1)
 #APP
# 167 "test.c" 1
	# ---- CASE 03 [normal]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,384
	call	ct_set
	addi	a1,s0,448
	li	a0,3
	call	ct_set
	addi	a1,s0,512
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 172 "test.c" 1
	msettilemi 1
# 0 "" 2
# 174 "test.c" 1
	msettileni 3
# 0 "" 2
# 176 "test.c" 1
	msettileki 3
# 0 "" 2
 #NO_APP
	li	t1,24
	addi	t0,s3,832
 #APP
# 178 "test.c" 1
	mlbe32 tr0, (t0), t1  # mlbe32 tr0, (t0), t1 - base +0x340, stride 24
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1028)
	addi	a0,a0,%lo(ct_out+1028)
	li	s4,3
	call	ct_dump
	sw	s4,0(s1)
 #APP
# 183 "test.c" 1
	# ---- CASE 04 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,576
	call	ct_set
	addi	a1,s0,640
	mv	a0,s4
	call	ct_set
	addi	a1,s0,704
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 188 "test.c" 1
	msettilemi 1
# 0 "" 2
# 190 "test.c" 1
	msettileni 4
# 0 "" 2
# 192 "test.c" 1
	msettileki 1
# 0 "" 2
 #NO_APP
	li	t1,16
	addi	t0,s3,1024
 #APP
# 194 "test.c" 1
	mlbe32 tr0, (t0), t1  # mlbe32 tr0, (t0), t1 - base +0x400, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1540)
	addi	a0,a0,%lo(ct_out+1540)
	call	ct_dump
	li	a5,4
	sw	a5,0(s1)
 #APP
# 199 "test.c" 1
	# ---- CASE 05 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,768
	call	ct_set
	addi	a1,s0,832
	mv	a0,s4
	call	ct_set
	addi	a1,s0,896
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 204 "test.c" 1
	msettilemi 1
# 0 "" 2
# 206 "test.c" 1
	msettileni 1
# 0 "" 2
# 208 "test.c" 1
	msettileki 2
# 0 "" 2
 #NO_APP
	li	t1,16
	addi	t0,s3,1152
 #APP
# 210 "test.c" 1
	mlbe32 tr0, (t0), t1  # mlbe32 tr0, (t0), t1 - base +0x480, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	call	ct_dump
	li	a5,5
	sw	a5,0(s1)
 #APP
# 215 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,960
	call	ct_set
	addi	a1,s0,1024
	mv	a0,s4
	call	ct_set
	addi	a1,s0,1088
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 220 "test.c" 1
	msettilemi 1
# 0 "" 2
# 222 "test.c" 1
	msettileni 4
# 0 "" 2
# 224 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	addi	t0,s3,1280
 #APP
# 226 "test.c" 1
	mlbe32 tr0, (t0), t1  # mlbe32 tr0, (t0), t1 - base +0x500, stride 0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2564)
	addi	a0,a0,%lo(ct_out+2564)
	call	ct_dump
	li	a5,6
	sw	a5,0(s1)
 #APP
# 231 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,1152
	call	ct_set
	addi	a1,s0,1216
	mv	a0,s4
	call	ct_set
	addi	a1,s0,1280
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 236 "test.c" 1
	msettilemi 1
# 0 "" 2
# 238 "test.c" 1
	msettileni 4
# 0 "" 2
# 240 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	li	t1,16
	addi	t0,s3,1984
 #APP
# 242 "test.c" 1
	mlbe32 tr0, (t0), t1  # mlbe32 tr0, (t0), t1 - base +0x7C0, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3076)
	addi	a0,a0,%lo(ct_out+3076)
	call	ct_dump
	li	a5,7
	sw	a5,0(s1)
 #APP
# 247 "test.c" 1
	# ---- CASE 08 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,1344
	call	ct_set
	addi	a1,s0,1408
	mv	a0,s4
	call	ct_set
	addi	a1,s0,1472
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 252 "test.c" 1
	msettilemi 1
# 0 "" 2
# 254 "test.c" 1
	msettileni 0
# 0 "" 2
# 256 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	li	t1,16
	mv	t0,s5
 #APP
# 258 "test.c" 1
	mlbe32 tr0, (t0), t1  # mlbe32 tr0, (t0), t1 - base +0x100, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3588)
	addi	a0,a0,%lo(ct_out+3588)
	call	ct_dump
	li	a5,8
	sw	a5,0(s1)
 #APP
# 263 "test.c" 1
	# ---- CASE 09 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,1536
	call	ct_set
	addi	a1,s0,1600
	mv	a0,s4
	call	ct_set
	addi	a1,s0,1664
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 268 "test.c" 1
	msettilemi 1
# 0 "" 2
# 270 "test.c" 1
	msettileni 4
# 0 "" 2
# 272 "test.c" 1
	msettileki 0
# 0 "" 2
 #NO_APP
	li	t1,16
	mv	t0,s5
 #APP
# 274 "test.c" 1
	mlbe32 tr0, (t0), t1  # mlbe32 tr0, (t0), t1 - base +0x100, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4100)
	addi	a0,a0,%lo(ct_out+4100)
	call	ct_dump
	li	a5,9
	sw	a5,0(s1)
 #APP
# 279 "test.c" 1
	# ---- CASE 10 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,1728
	call	ct_set
	addi	a1,s0,1792
	mv	a0,s4
	call	ct_set
	addi	a1,s0,1856
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 284 "test.c" 1
	msettilemi 1
# 0 "" 2
# 286 "test.c" 1
	msettileni 9
# 0 "" 2
# 288 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	li	t1,16
	addi	t0,s3,1536
 #APP
# 290 "test.c" 1
	mlbe32 tr0, (t0), t1  # mlbe32 tr0, (t0), t1 - base +0x600, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4612)
	addi	a0,a0,%lo(ct_out+4612)
	call	ct_dump
	li	a5,10
	sw	a5,0(s1)
 #APP
# 295 "test.c" 1
	# ---- CASE 11 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,1920
	call	ct_set
	addi	a1,s0,1984
	mv	a0,s4
	lui	s0,%hi(.LANCHOR1)
	call	ct_set
	addi	s0,s0,%lo(.LANCHOR1)
	mv	a0,s2
	addi	a1,s0,-2048
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 300 "test.c" 1
	msettilemi 1
# 0 "" 2
# 302 "test.c" 1
	msettileni 4
# 0 "" 2
# 304 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	li	t1,20
	addi	t0,s3,1792
 #APP
# 306 "test.c" 1
	mlbe32 tr3, (t0), t1  # mlbe32 tr3, (t0), t1 - base +0x700, stride 20
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+5124)
	addi	a0,a0,%lo(ct_out+5124)
	call	ct_dump
	li	a5,11
	sw	a5,0(s1)
 #APP
# 311 "test.c" 1
	# ---- CASE 12 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,-1984
	call	ct_set
	mv	a0,s4
	addi	a1,s0,-1920
	call	ct_set
	addi	a1,s0,-1856
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 316 "test.c" 1
	msettilemi 1
# 0 "" 2
# 318 "test.c" 1
	msettileni 4
# 0 "" 2
# 320 "test.c" 1
	msettileki 4
# 0 "" 2
 #NO_APP
	li	t1,16
	mv	t0,s5
 #APP
# 322 "test.c" 1
	.word 0x1462842b  # mlbe32 tr0, (t0), t1 [d_size=1] - base +0x100, stride 16
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+5636)
	addi	a0,a0,%lo(ct_out+5636)
	call	ct_dump
	lw	ra,28(sp)
	lw	s0,24(sp)
	li	a5,12
	sw	a5,0(s1)
	lw	s2,16(sp)
	lw	s1,20(sp)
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
	.set	.LANCHOR1,. + 4096
	.type	d0, @object
	.size	d0, 64
d0:
	.word	-1431160127
	.word	-388197362
	.word	-894571380
	.word	-42154650
	.word	1932206919
	.word	-278897644
	.word	1478537677
	.word	-1154873974
	.word	1774972745
	.word	1053054201
	.word	1388922926
	.word	24554320
	.word	1933869383
	.word	1680653401
	.word	944414707
	.word	397953907
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-1011112303
	.word	2033415929
	.word	-1043508951
	.word	1856039041
	.word	1765169771
	.word	-56962385
	.word	2034712571
	.word	7152286
	.word	-2066505716
	.word	749569360
	.word	-160624823
	.word	1926784455
	.word	326921159
	.word	-765050733
	.word	1198859364
	.word	1684718832
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-1729498634
	.word	-2145922028
	.word	122055223
	.word	-1886562618
	.word	1901139034
	.word	-1651975899
	.word	-1812356057
	.word	-1401584013
	.word	728968347
	.word	733945207
	.word	-1157542983
	.word	446534659
	.word	-812311470
	.word	-1892272543
	.word	1570881933
	.word	-1762051930
	.type	d3, @object
	.size	d3, 64
d3:
	.word	-2122644772
	.word	-855389824
	.word	-1102734255
	.word	485252586
	.word	1670940541
	.word	1094525126
	.word	-1348653607
	.word	-1708114435
	.word	-1719805230
	.word	153028878
	.word	879423290
	.word	1483470515
	.word	-575726194
	.word	565177632
	.word	1213329173
	.word	441061335
	.type	d4, @object
	.size	d4, 64
d4:
	.word	508099936
	.word	-281489029
	.word	318391652
	.word	1550171803
	.word	-1721227796
	.word	-426847065
	.word	1317344520
	.word	137187309
	.word	-1203491234
	.word	-493322912
	.word	-2026658587
	.word	926439329
	.word	962006633
	.word	-1866291320
	.word	17299552
	.word	570874809
	.type	d5, @object
	.size	d5, 64
d5:
	.word	128990753
	.word	501171426
	.word	-610950921
	.word	-1098068681
	.word	1958450584
	.word	1271879910
	.word	1365552662
	.word	2120595364
	.word	126542468
	.word	-1759842945
	.word	-999253986
	.word	-773158665
	.word	1113936670
	.word	-1548705596
	.word	1542877553
	.word	1665373247
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-357937460
	.word	531151237
	.word	2131255881
	.word	820775152
	.word	1665569166
	.word	-181770842
	.word	210862372
	.word	-1605710857
	.word	-295294922
	.word	1424252967
	.word	673768108
	.word	-1931195992
	.word	-84551644
	.word	638780176
	.word	-1208590641
	.word	864155959
	.type	d7, @object
	.size	d7, 64
d7:
	.word	1608342414
	.word	-370826060
	.word	1522671742
	.word	849694695
	.word	859580765
	.word	891207630
	.word	-1843452790
	.word	1185520527
	.word	-1241700005
	.word	454812450
	.word	389466781
	.word	-432687748
	.word	-1694355468
	.word	1334826735
	.word	84238323
	.word	-2136449696
	.type	d8, @object
	.size	d8, 64
d8:
	.word	-1722741600
	.word	-1407005590
	.word	19828931
	.word	-1914486642
	.word	1638409167
	.word	-1290668416
	.word	-2143452671
	.word	-357727347
	.word	-1062943005
	.word	-1286372581
	.word	1006924119
	.word	930171185
	.word	-860293014
	.word	292465194
	.word	2025300970
	.word	344194404
	.type	d9, @object
	.size	d9, 64
d9:
	.word	458880825
	.word	720513338
	.word	411262376
	.word	-160291989
	.word	1044401001
	.word	-1465432424
	.word	592818116
	.word	-1928167951
	.word	-2116583896
	.word	-1413000726
	.word	1809912978
	.word	-1786098298
	.word	-785611283
	.word	-729028099
	.word	19907614
	.word	-1751950457
	.type	d10, @object
	.size	d10, 64
d10:
	.word	-1854783439
	.word	1525419755
	.word	-196599397
	.word	-1167266575
	.word	2016605302
	.word	-832015457
	.word	554820812
	.word	-1827148214
	.word	-1424859574
	.word	-426266625
	.word	1318378929
	.word	1460750883
	.word	1662804686
	.word	-1145243149
	.word	1146897711
	.word	-1853187880
	.type	d11, @object
	.size	d11, 64
d11:
	.word	479570088
	.word	465966656
	.word	285402635
	.word	-1053754430
	.word	1347661956
	.word	489958517
	.word	632429620
	.word	428218925
	.word	1900525050
	.word	-680213541
	.word	554289017
	.word	187277613
	.word	-37360307
	.word	1101960733
	.word	-37130679
	.word	-166463662
	.type	d12, @object
	.size	d12, 64
d12:
	.word	1738611816
	.word	-808391451
	.word	354774130
	.word	-1670357960
	.word	-1729334375
	.word	-185339151
	.word	-871847728
	.word	-23232605
	.word	-1401464524
	.word	1794736215
	.word	728305719
	.word	-662612108
	.word	1729678331
	.word	-930152792
	.word	-322608647
	.word	1829176923
	.type	d13, @object
	.size	d13, 64
d13:
	.word	1181911635
	.word	1325151440
	.word	439473702
	.word	-335046878
	.word	928410814
	.word	208426977
	.word	-47141758
	.word	1926933895
	.word	-791811241
	.word	-602665963
	.word	2017347160
	.word	-1731108874
	.word	887277067
	.word	2068243163
	.word	1503019261
	.word	777088019
	.type	d14, @object
	.size	d14, 64
d14:
	.word	1170072049
	.word	479613209
	.word	-943875702
	.word	-859970773
	.word	477546002
	.word	-1136377059
	.word	476989529
	.word	1539276696
	.word	1371639664
	.word	-916286949
	.word	-1670364129
	.word	-852413984
	.word	769759193
	.word	1659457092
	.word	1516155253
	.word	830449552
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-1232388582
	.word	149813232
	.word	-1641390071
	.word	-538125983
	.word	-1772507256
	.word	-109400401
	.word	2142116197
	.word	803877725
	.word	893782661
	.word	-206828731
	.word	831705712
	.word	-1284400699
	.word	-1844576948
	.word	-1816949305
	.word	-734208615
	.word	1697752095
	.type	d16, @object
	.size	d16, 64
d16:
	.word	-97888615
	.word	-1762770914
	.word	-1483391049
	.word	-227286246
	.word	1256641604
	.word	-224873426
	.word	1972916482
	.word	-1581772888
	.word	1950463807
	.word	-1487017582
	.word	1920807150
	.word	314948869
	.word	-2018528780
	.word	98108415
	.word	975807220
	.word	-1058914522
	.type	d17, @object
	.size	d17, 64
d17:
	.word	-763284600
	.word	-1452475461
	.word	-1933185047
	.word	-1656963771
	.word	1054982420
	.word	-1857266035
	.word	630301240
	.word	218065616
	.word	1419037124
	.word	273786590
	.word	-1788084457
	.word	-1878160063
	.word	215045799
	.word	-1519467949
	.word	-185699858
	.word	1348928604
	.type	d18, @object
	.size	d18, 64
d18:
	.word	441798373
	.word	1378535812
	.word	-144288719
	.word	-990184576
	.word	-1233407480
	.word	-2103062177
	.word	987034549
	.word	24899772
	.word	-867414179
	.word	-1604060286
	.word	55988136
	.word	108498457
	.word	-428065400
	.word	-269651566
	.word	633306912
	.word	-1545733611
	.type	d19, @object
	.size	d19, 64
d19:
	.word	-558841687
	.word	1187058068
	.word	1941219438
	.word	-326749292
	.word	1467006153
	.word	1388469238
	.word	-1868693374
	.word	-1240144174
	.word	-1976750174
	.word	1485982881
	.word	-1269545962
	.word	-76297760
	.word	-1283374879
	.word	-1959502536
	.word	209187111
	.word	1217991577
	.type	d20, @object
	.size	d20, 64
d20:
	.word	127926852
	.word	927541063
	.word	2018519735
	.word	-1069616178
	.word	590308888
	.word	-871846861
	.word	-1969629639
	.word	1359350833
	.word	-1399045690
	.word	488016782
	.word	-1343945202
	.word	1279906452
	.word	1254446385
	.word	-353585980
	.word	316809794
	.word	965326866
	.type	d21, @object
	.size	d21, 64
d21:
	.word	922919883
	.word	-407066245
	.word	248159027
	.word	-924366175
	.word	1570191762
	.word	300683082
	.word	83789321
	.word	2014129120
	.word	613421064
	.word	-354685807
	.word	-142115999
	.word	1924409294
	.word	2096026501
	.word	1757957485
	.word	-697573911
	.word	1264219609
	.type	d22, @object
	.size	d22, 64
d22:
	.word	-719533663
	.word	-1798826906
	.word	1175198574
	.word	1820898533
	.word	1306959712
	.word	522689916
	.word	-45988565
	.word	-1616081568
	.word	-2111654549
	.word	-741893669
	.word	-1533604561
	.word	-1640436984
	.word	-234926300
	.word	553933486
	.word	39151177
	.word	-700921809
	.type	d23, @object
	.size	d23, 64
d23:
	.word	887517885
	.word	1502218637
	.word	-1756166100
	.word	-2065334284
	.word	-476142618
	.word	-1429920932
	.word	2134431320
	.word	1726787727
	.word	-1744858175
	.word	244609846
	.word	1758859232
	.word	-1960760338
	.word	-122580733
	.word	-1280766250
	.word	-1938123642
	.word	200985105
	.type	d24, @object
	.size	d24, 64
d24:
	.word	358795467
	.word	1036387688
	.word	680849849
	.word	-163203666
	.word	-603924789
	.word	279152874
	.word	-1036910617
	.word	-191751853
	.word	513039806
	.word	1168659021
	.word	844588123
	.word	-320610677
	.word	1739379228
	.word	-1261732311
	.word	-233413559
	.word	379380839
	.type	d25, @object
	.size	d25, 64
d25:
	.word	1366897970
	.word	839451673
	.word	844136456
	.word	1694747653
	.word	1167035010
	.word	524427130
	.word	-2028754925
	.word	1777621657
	.word	-597586292
	.word	-2017026145
	.word	852030149
	.word	1992094274
	.word	-780014423
	.word	-1379025455
	.word	872677929
	.word	507716967
	.type	d26, @object
	.size	d26, 64
d26:
	.word	801030514
	.word	145125922
	.word	260157974
	.word	1156370733
	.word	-1498853078
	.word	-1657105325
	.word	31403133
	.word	1109025152
	.word	-2091462675
	.word	2048754262
	.word	-574223261
	.word	-2002891205
	.word	432427146
	.word	1990738624
	.word	-1337546007
	.word	877929854
	.type	d27, @object
	.size	d27, 64
d27:
	.word	1688519255
	.word	1729402858
	.word	-1251449369
	.word	-475278623
	.word	634476508
	.word	154707079
	.word	9613757
	.word	-1066689036
	.word	181501238
	.word	-1851293467
	.word	2101836335
	.word	1808397326
	.word	1415646695
	.word	1883454850
	.word	-1042109895
	.word	-1209988062
	.type	d28, @object
	.size	d28, 64
d28:
	.word	-1379812603
	.word	-58891053
	.word	1887257003
	.word	-825312179
	.word	-894993955
	.word	739459571
	.word	62330500
	.word	1271575341
	.word	348705347
	.word	-2143871884
	.word	-967227382
	.word	1917378006
	.word	1939540870
	.word	-1051700377
	.word	-753206544
	.word	-1292829584
	.type	d29, @object
	.size	d29, 64
d29:
	.word	-1014355420
	.word	1336818314
	.word	1683049497
	.word	-22305186
	.word	972294075
	.word	-1372850097
	.word	2010098108
	.word	-1976169585
	.word	1868749249
	.word	922536484
	.word	1739273853
	.word	174560995
	.word	1472867201
	.word	1914495541
	.word	-916225955
	.word	135668840
	.type	d30, @object
	.size	d30, 64
d30:
	.word	-1565065355
	.word	-187579177
	.word	-1004017368
	.word	-1595828697
	.word	622307906
	.word	-1057317935
	.word	-1170462830
	.word	-1236704309
	.word	1379412781
	.word	1097077687
	.word	-982269711
	.word	-734796071
	.word	-1177021849
	.word	1436584132
	.word	370698906
	.word	-1879868624
	.type	d31, @object
	.size	d31, 64
d31:
	.word	105557438
	.word	-136372294
	.word	374267418
	.word	2039731456
	.word	1928377796
	.word	1798810650
	.word	-399390956
	.word	1926555123
	.word	-733974196
	.word	2052485702
	.word	-2080637672
	.word	-1937896747
	.word	-2085793490
	.word	1760394451
	.word	-1494113852
	.word	-1551039950
	.type	d32, @object
	.size	d32, 64
d32:
	.word	659836805
	.word	1612538715
	.word	-514921633
	.word	938450957
	.word	-424644840
	.word	-1249413476
	.word	-2103393387
	.word	-1537954944
	.word	-580979962
	.word	-44240178
	.word	277299119
	.word	-1190222448
	.word	1143491590
	.word	634712809
	.word	521682356
	.word	1049043135
	.type	d33, @object
	.size	d33, 64
d33:
	.word	-806225497
	.word	-872566773
	.word	1632128211
	.word	-649943941
	.word	-1977642221
	.word	-1176659390
	.word	-720517851
	.word	1185463652
	.word	1671226975
	.word	703368628
	.word	-196859199
	.word	1815752334
	.word	-2121729099
	.word	935363392
	.word	1125652955
	.word	1175741522
	.type	d34, @object
	.size	d34, 64
d34:
	.word	-2022543983
	.word	-1457079900
	.word	400291572
	.word	1380583208
	.word	-1844245716
	.word	-1971702733
	.word	1006077447
	.word	-1307118044
	.word	-1416972983
	.word	1516115887
	.word	-593546088
	.word	341124514
	.word	1670333698
	.word	-1837641123
	.word	1555691620
	.word	467149376
	.type	d35, @object
	.size	d35, 64
d35:
	.word	1075685173
	.word	-585629134
	.word	-1357806864
	.word	-247933599
	.word	1944326449
	.word	-2113413432
	.word	-1918627978
	.word	555825591
	.word	1501505494
	.word	-1477774380
	.word	-534647800
	.word	739096351
	.word	1577157201
	.word	134898927
	.word	-1891288671
	.word	-1065285555
	.type	ct_src, @object
	.size	ct_src, 2048
ct_src:
	.word	627663194
	.word	-420079374
	.word	1643705697
	.word	-1213896306
	.word	130113858
	.word	-1594677399
	.word	-1087660673
	.word	-969026013
	.word	150304968
	.word	-1133110519
	.word	1765263332
	.word	-1373867617
	.word	-2062853443
	.word	1762492836
	.word	1854552142
	.word	-508287985
	.word	-832817562
	.word	-791285085
	.word	1399799487
	.word	-61264177
	.word	-366952240
	.word	1816210049
	.word	1226396594
	.word	-1127995130
	.word	1862526209
	.word	-66077370
	.word	340470113
	.word	1974141231
	.word	-479158708
	.word	247876454
	.word	884755191
	.word	1962151432
	.word	-1255519792
	.word	-2011169097
	.word	1115888327
	.word	-1628774354
	.word	1095710183
	.word	-975368347
	.word	-1023266706
	.word	-340383941
	.word	-32781945
	.word	-1722401782
	.word	-338898052
	.word	652629891
	.word	-786045316
	.word	456762105
	.word	2035295862
	.word	480602267
	.word	1309559437
	.word	-1699974803
	.word	1958485331
	.word	-743327921
	.word	-1555151139
	.word	-507294329
	.word	612442039
	.word	145756187
	.word	-1337998063
	.word	1539311772
	.word	1099877314
	.word	1711646759
	.word	-1327501368
	.word	-269878994
	.word	-1892187643
	.word	1181627474
	.word	1985641620
	.word	2135378578
	.word	-779563482
	.word	-1356533324
	.word	476223725
	.word	-1219809661
	.word	-571252070
	.word	778998074
	.word	2099762059
	.word	748300399
	.word	-1182075862
	.word	-1906356413
	.word	119210384
	.word	1611855044
	.word	-1106514491
	.word	-258474762
	.word	2012878681
	.word	1994813884
	.word	294071926
	.word	97775972
	.word	-33103326
	.word	-1476838025
	.word	457421867
	.word	1981212912
	.word	-457633582
	.word	1509006719
	.word	-1176199050
	.word	-1073217872
	.word	1796849945
	.word	-694725630
	.word	1792308706
	.word	-2058130275
	.word	1824837896
	.word	1864033220
	.word	-500823866
	.word	1805855123
	.word	168883413
	.word	-173864294
	.word	-120136788
	.word	-1283114097
	.word	1913256481
	.word	691123778
	.word	1970228178
	.word	-1270942681
	.word	-167381372
	.word	1343982673
	.word	-739934582
	.word	1329496856
	.word	-701333916
	.word	905804754
	.word	-1417303813
	.word	1786979364
	.word	596861367
	.word	1282605041
	.word	494782600
	.word	-1283924294
	.word	-1362813098
	.word	-1998819267
	.word	1232469058
	.word	-1587119137
	.word	1883496639
	.word	-2123061860
	.word	1744112811
	.word	-1312137683
	.word	-580263429
	.word	1936038669
	.word	-952839271
	.word	510267175
	.word	-2080779354
	.word	1971057545
	.word	1203886375
	.word	1028432910
	.word	-1793534523
	.word	1494555518
	.word	-1503304062
	.word	-622019317
	.word	-1646203205
	.word	-1913430265
	.word	-208268923
	.word	-765758247
	.word	-1744484074
	.word	-1609528905
	.word	416144664
	.word	-297502734
	.word	-124975323
	.word	-828457218
	.word	-869991226
	.word	98218613
	.word	1850601232
	.word	1081979741
	.word	234060119
	.word	-540037427
	.word	-501475470
	.word	-650094132
	.word	897856000
	.word	317046814
	.word	469044668
	.word	-460718279
	.word	-1906398051
	.word	-529966309
	.word	1811145708
	.word	1475089826
	.word	2062218645
	.word	-941574032
	.word	-1056125127
	.word	-1368679606
	.word	454745149
	.word	1073460614
	.word	-1585788736
	.word	2054232635
	.word	709111872
	.word	-791382050
	.word	-854096489
	.word	-1876966031
	.word	1459600691
	.word	1985189468
	.word	-1884329888
	.word	-891873183
	.word	366169517
	.word	-1211931161
	.word	65066434
	.word	1681658377
	.word	-1572130316
	.word	-1268239572
	.word	1929201832
	.word	625531888
	.word	-742790546
	.word	241859419
	.word	-871674817
	.word	740088701
	.word	2107247999
	.word	36280303
	.word	-531354012
	.word	1419256756
	.word	21528936
	.word	384907359
	.word	-1563505039
	.word	19649825
	.word	2090013872
	.word	484105432
	.word	1642621519
	.word	169866102
	.word	-2086101737
	.word	323733935
	.word	-1690044110
	.word	613875135
	.word	-1296683234
	.word	588984543
	.word	1657754748
	.word	787771735
	.word	-2050474604
	.word	-512955424
	.word	502852915
	.word	-809443733
	.word	164910307
	.word	-1789285389
	.word	-1144839262
	.word	1155239320
	.word	-1586447249
	.word	-674871769
	.word	-1305156386
	.word	170800038
	.word	-888130405
	.word	-693060352
	.word	506948700
	.word	1942701702
	.word	-1522447812
	.word	1743776138
	.word	-270341606
	.word	-1950526299
	.word	1176826959
	.word	1657380985
	.word	-225189319
	.word	1871975249
	.word	-1529548359
	.word	92088777
	.word	1159362096
	.word	-910178136
	.word	1661683356
	.word	-1203142194
	.word	-2117928443
	.word	-2003735488
	.word	1365891635
	.word	1590570409
	.word	1799819788
	.word	-464001335
	.word	200293556
	.word	-1607648558
	.word	-1491855908
	.word	-168134843
	.word	-1676729246
	.word	112784588
	.word	800327590
	.word	1372702239
	.word	-839893953
	.word	-685881940
	.word	1021841517
	.word	194777979
	.word	-1738775587
	.word	1744917827
	.word	-1319707172
	.word	-1009193477
	.word	-2124255538
	.word	-914381043
	.word	1248217070
	.word	-1202792983
	.word	-1078581824
	.word	-2023848900
	.word	-418381097
	.word	-1869721925
	.word	1416405648
	.word	-797825039
	.word	-961619811
	.word	918586900
	.word	967738991
	.word	-1681269021
	.word	1967025095
	.word	406932287
	.word	-852614009
	.word	549908001
	.word	1591275358
	.word	487192075
	.word	69578902
	.word	639881036
	.word	-543340044
	.word	1778967921
	.word	-557068569
	.word	2122735085
	.word	599217903
	.word	-1715248944
	.word	-1562976283
	.word	1295855086
	.word	1982572003
	.word	-146746469
	.word	1160517301
	.word	1002705429
	.word	621257823
	.word	636976241
	.word	603177437
	.word	1582720665
	.word	1913967872
	.word	-637877207
	.word	1705929610
	.word	-452661376
	.word	-1971693536
	.word	1508911949
	.word	580582776
	.word	-1492865635
	.word	-613434367
	.word	1113408495
	.word	39579267
	.word	1345557426
	.word	484567488
	.word	-287387135
	.word	-1679569435
	.word	-1263056267
	.word	391954665
	.word	1216367818
	.word	-2061112441
	.word	-1404525603
	.word	-1865283652
	.word	1179632142
	.word	1947431248
	.word	691047353
	.word	-302013452
	.word	-1407842827
	.word	1169120893
	.word	-347719076
	.word	-1435184723
	.word	-1240202917
	.word	-2092264872
	.word	-1735007709
	.word	-1425214206
	.word	-303818617
	.word	1144338614
	.word	-954362446
	.word	-2094670437
	.word	-1318429109
	.word	406802858
	.word	-60147245
	.word	-907067319
	.word	689104557
	.word	1256926302
	.word	649404520
	.word	1481826845
	.word	-1880978132
	.word	413619675
	.word	-636668618
	.word	1509582756
	.word	-980512493
	.word	108470171
	.word	1402751088
	.word	505240351
	.word	-1623444026
	.word	-637182836
	.word	1869716581
	.word	1038307648
	.word	1547459166
	.word	1484940825
	.word	163978384
	.word	610108618
	.word	-1029236480
	.word	-929451272
	.word	-157595507
	.word	1245794133
	.word	-803481101
	.word	1046142076
	.word	1739440668
	.word	-1935702082
	.word	267726009
	.word	1463244598
	.word	615701640
	.word	-1340105393
	.word	-1195644040
	.word	-2113579513
	.word	-1310062401
	.word	932840466
	.word	-2042656473
	.word	-625971324
	.word	-592235908
	.word	427541625
	.word	-1602996283
	.word	1350286329
	.word	-1159752680
	.word	1382925442
	.word	1329887840
	.word	-1863501770
	.word	-322206715
	.word	1279301316
	.word	1400826843
	.word	-1717386780
	.word	-1029582533
	.word	1781488476
	.word	-663282941
	.word	1273580081
	.word	1623613509
	.word	-316021539
	.word	575474338
	.word	-1307686384
	.word	-1549834379
	.word	-1864102362
	.word	-1931678384
	.word	-192566504
	.word	699480441
	.word	2128127537
	.word	-1353686118
	.word	938243400
	.word	50503050
	.word	1916660276
	.word	-1502165598
	.word	1427537429
	.word	-289824061
	.word	-698684923
	.word	-985988310
	.word	-953162948
	.word	-888488425
	.word	-1540773307
	.word	1334689794
	.word	1412941170
	.word	-817696028
	.word	148713874
	.word	354746278
	.word	1502296758
	.word	-1311705751
	.word	-43711335
	.word	466629955
	.word	-2140618897
	.word	661869726
	.word	963178359
	.word	-958337336
	.word	-532633537
	.word	779737060
	.word	270620086
	.word	708622708
	.word	-444958910
	.word	-1152646364
	.word	-1868407329
	.word	-1403342814
	.word	-1251351276
	.word	-1491388726
	.word	-3081767
	.word	-807741263
	.word	-1363726653
	.word	1876463214
	.word	-1541874197
	.word	12179494
	.word	-867304035
	.word	428022650
	.word	207662545
	.word	519660806
	.word	-564834026
	.word	-1169128294
	.word	-885783460
	.word	1290648920
	.word	1981857593
	.word	1063046146
	.word	1055397448
	.word	-1997121583
	.word	413577203
	.word	431469656
	.word	1687076887
	.word	1935822240
	.word	-1892885632
	.word	1880050763
	.word	1809829978
	.word	2114781829
	.word	-1382779634
	.word	-2011251937
	.word	-1067383212
	.word	-934369713
	.word	987598187
	.word	1314305543
	.word	201704772
	.word	-1429279432
	.word	-1983623765
	.word	1642551299
	.word	-1119967437
	.word	816776900
	.word	67231289
	.word	1043941103
	.word	1056351815
	.word	1332351483
	.word	-572056034
	.word	-1318385434
	.word	2043482689
	.word	-1549139004
	.word	-1589873690
	.word	-1763800613
	.word	-1529042888
	.word	-761657695
	.word	128571947
	.word	-224142282
	.word	62666477
	.word	-974364128
	.word	-1341875394
	.word	213598935
	.word	1133402691
	.word	1956759682
	.word	210519678
	.word	721724235
	.word	-739194372
	.word	1393567260
	.word	611170721
	.word	-507235518
	.word	1810505865
	.word	-1142572744
	.word	-886005379
	.word	-1454949258
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 6148
ct_out:
	.zero	6148
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
