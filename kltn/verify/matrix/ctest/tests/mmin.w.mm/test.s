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
	mmin.w.mm acc0, acc1, acc2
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
	mmin.w.mm acc3, acc2, acc0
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
	mmin.w.mm acc3, acc1, acc2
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
	mmin.w.mm acc0, acc1, acc2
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
	mmin.w.mm acc1, acc1, acc2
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
	mmin.w.mm acc2, acc2, acc2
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
	mmin.w.mm acc1, acc0, acc3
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
	mmin.w.mm acc0, acc1, acc2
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
	mmin.w.mm acc1, acc3, acc0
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
	.word 0x67d3122b  # mmin.w.mm (s_size = d_size = 00)  [phai bi tu choi]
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
	.word	497179369
	.word	2047452170
	.word	-1319569066
	.word	2053213098
	.word	1242136548
	.word	-1748977204
	.word	-2043439944
	.word	-56930118
	.word	1349779970
	.word	-1574675344
	.word	1901050891
	.word	-1032237621
	.word	-1415901298
	.word	-824488532
	.word	1237138870
	.word	-2086175298
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-387738526
	.word	-1973679801
	.word	2119706972
	.word	596275142
	.word	-1942309307
	.word	1917910572
	.word	1472339633
	.word	-1297625263
	.word	1672340853
	.word	32293807
	.word	1130496476
	.word	1451511673
	.word	57367907
	.word	305396281
	.word	-1566522328
	.word	882219394
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-716491762
	.word	24421336
	.word	1992292214
	.word	-847664763
	.word	-1260729831
	.word	750164817
	.word	-2025257582
	.word	667009785
	.word	1884887822
	.word	-726672035
	.word	-1015178860
	.word	469259396
	.word	-1587658267
	.word	-528937528
	.word	-1395127725
	.word	-523499671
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
	.word	-2122486508
	.word	-1981225766
	.word	489050729
	.word	897346347
	.word	-329535009
	.word	527681668
	.word	-951876072
	.word	-345461345
	.word	410478936
	.word	1900564111
	.word	1511858289
	.word	-594766120
	.word	68015790
	.word	1840489703
	.word	112695968
	.word	1984846621
	.type	d6, @object
	.size	d6, 64
d6:
	.word	409880826
	.word	-2057400291
	.word	-1778014002
	.word	-171077084
	.word	-699253139
	.word	-1089692097
	.word	-261998608
	.word	-1518826031
	.word	-63404387
	.word	-157815176
	.word	-132081779
	.word	1762856631
	.word	-714846709
	.word	1453398276
	.word	1407708922
	.word	833783261
	.type	d7, @object
	.size	d7, 64
d7:
	.word	-617751332
	.word	1450410332
	.word	535960895
	.word	42239462
	.word	17430899
	.word	1039296115
	.word	577730928
	.word	-192817164
	.word	-794641897
	.word	-977723534
	.word	1443999984
	.word	636611103
	.word	1334640452
	.word	-917363661
	.word	-1582218836
	.word	-885117152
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
	.word	-272165229
	.word	-1919148037
	.word	-1284825809
	.word	-1543063098
	.word	-859742386
	.word	-259385702
	.word	541915671
	.word	659993008
	.word	1930407894
	.word	-1015055384
	.word	301851468
	.word	1693334704
	.word	1990422182
	.word	825494090
	.word	-1465731485
	.word	-370719252
	.type	d11, @object
	.size	d11, 64
d11:
	.word	-10513478
	.word	-1980068996
	.word	1405499471
	.word	-1846623713
	.word	990747357
	.word	2001513059
	.word	-1652401353
	.word	759315324
	.word	680541796
	.word	363250404
	.word	1186957584
	.word	1123856503
	.word	322340568
	.word	-1067832259
	.word	938824668
	.word	-2060404437
	.type	d12, @object
	.size	d12, 64
d12:
	.word	1795501002
	.word	-1239692055
	.word	1456934293
	.word	-703914757
	.word	689658074
	.word	-1600284552
	.word	1987375084
	.word	59528019
	.word	-386363095
	.word	2082242644
	.word	-1559326172
	.word	-997232254
	.word	943118567
	.word	830328086
	.word	479608843
	.word	-2043855877
	.type	d13, @object
	.size	d13, 64
d13:
	.word	908722253
	.word	-131292945
	.word	-1177424120
	.word	-760389531
	.word	1082105597
	.word	821833939
	.word	904428445
	.word	514603788
	.word	-1603140721
	.word	523729248
	.word	508574024
	.word	-1470675102
	.word	-1664373768
	.word	1969777063
	.word	-104846592
	.word	-1183344873
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-9239021
	.word	778144511
	.word	973331289
	.word	-1801506591
	.word	-949014100
	.word	620757161
	.word	646730325
	.word	-1153182474
	.word	278371039
	.word	1760470544
	.word	-716277123
	.word	1580586130
	.word	1900325635
	.word	1110674026
	.word	1941702773
	.word	-1712582563
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-814538676
	.word	-1889026019
	.word	-1204821309
	.word	-821130521
	.word	968153897
	.word	-1435082919
	.word	-605557794
	.word	899584703
	.word	-1046142856
	.word	1219340875
	.word	1444807436
	.word	654348309
	.word	-1790970659
	.word	787743859
	.word	-847981535
	.word	14671583
	.type	d16, @object
	.size	d16, 64
d16:
	.word	-619159663
	.word	-1737571108
	.word	-1755313498
	.word	1119898006
	.word	215096549
	.word	-1834474935
	.word	1233450605
	.word	1469003686
	.word	-96725527
	.word	934380494
	.word	393027728
	.word	-1334434337
	.word	-742041818
	.word	1818541938
	.word	-107689653
	.word	2087540929
	.type	d17, @object
	.size	d17, 64
d17:
	.word	348496013
	.word	625955421
	.word	-1270344655
	.word	-1232552042
	.word	-1141753647
	.word	1325707959
	.word	1395288200
	.word	-2087302569
	.word	-666054467
	.word	1989204544
	.word	1005350300
	.word	82880321
	.word	-1174181895
	.word	832447445
	.word	596708176
	.word	-1245010189
	.type	d18, @object
	.size	d18, 64
d18:
	.word	-305207601
	.word	1927501333
	.word	998798715
	.word	196492637
	.word	971462889
	.word	-214870509
	.word	-20502015
	.word	-783771721
	.word	1300860368
	.word	-1703806329
	.word	-1228680694
	.word	85168138
	.word	343613225
	.word	968209430
	.word	116802531
	.word	1009420231
	.type	d19, @object
	.size	d19, 64
d19:
	.word	-1679070332
	.word	1328317970
	.word	18840148
	.word	947748886
	.word	2068308269
	.word	-1166598364
	.word	1512367954
	.word	239928789
	.word	-1463329449
	.word	-330311185
	.word	-124888663
	.word	159668427
	.word	-63315667
	.word	1855735464
	.word	-1547081344
	.word	1313800031
	.type	d20, @object
	.size	d20, 64
d20:
	.word	-1461383186
	.word	-1317966376
	.word	-1723105948
	.word	152122878
	.word	1587361103
	.word	-550719290
	.word	-233393913
	.word	-1275239080
	.word	1123877872
	.word	361317819
	.word	-1866882014
	.word	1108374055
	.word	-1341051717
	.word	952099662
	.word	316400787
	.word	-1511895503
	.type	d21, @object
	.size	d21, 64
d21:
	.word	-211191135
	.word	-921126824
	.word	1825229205
	.word	1272500593
	.word	-1171830197
	.word	1135183022
	.word	1901088966
	.word	2036932763
	.word	-2039153470
	.word	-1568340694
	.word	724836130
	.word	-1521440636
	.word	1000749645
	.word	679595782
	.word	1633757501
	.word	-626630491
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5124
ct_out:
	.zero	5124
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
