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
 #APP
# 47 "test.c" 1
	# ---- CASE 01 [normal]
# 0 "" 2
 #NO_APP
	lui	s0,%hi(.LANCHOR0)
	addi	a1,s0,%lo(.LANCHOR0)
	li	a0,4
	call	ct_set
	addi	s0,s0,%lo(.LANCHOR0)
	addi	a1,s0,64
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 51 "test.c" 1
	msettilemi 2
# 0 "" 2
# 53 "test.c" 1
	msettileni 3
# 0 "" 2
# 55 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	li	t0,3
 #APP
# 57 "test.c" 1
	msettilen t0  # msettilen t0 - t0 = 0x00000003
# 0 "" 2
 #NO_APP
	lui	s3,%hi(ct_out+4)
	li	a1,-1515872256
	addi	a0,s3,%lo(ct_out+4)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s2,%hi(ct_out+68)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s2,%lo(ct_out+68)
	li	a2,16
	call	ct_fill
	lui	s1,%hi(ct_out)
	addi	t0,s3,%lo(ct_out+4)
	addi	s1,s1,%lo(ct_out)
	li	t1,16
 #APP
# 61 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s2,%lo(ct_out+68)
 #APP
# 63 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+132)
	addi	a0,a0,%lo(ct_out+132)
	li	s2,1
	call	ct_dump
	sw	s2,0(s1)
 #APP
# 68 "test.c" 1
	# ---- CASE 02 [normal]
# 0 "" 2
 #NO_APP
	li	a0,4
	addi	a1,s0,128
	call	ct_set
	addi	a1,s0,192
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 72 "test.c" 1
	msettilemi 2
# 0 "" 2
# 74 "test.c" 1
	msettileni 3
# 0 "" 2
# 76 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	li	t0,4
 #APP
# 78 "test.c" 1
	msettilen t0  # msettilen t0 - t0 = 0x00000004
# 0 "" 2
 #NO_APP
	lui	s4,%hi(ct_out+644)
	li	a1,-1515872256
	addi	a0,s4,%lo(ct_out+644)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s3,%hi(ct_out+708)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s3,%lo(ct_out+708)
	li	a2,16
	call	ct_fill
	addi	t0,s4,%lo(ct_out+644)
	li	t1,16
 #APP
# 82 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s3,%lo(ct_out+708)
 #APP
# 84 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+772)
	addi	a0,a0,%lo(ct_out+772)
	call	ct_dump
	li	a5,2
	sw	a5,0(s1)
 #APP
# 89 "test.c" 1
	# ---- CASE 03 [normal]
# 0 "" 2
 #NO_APP
	li	a0,4
	addi	a1,s0,256
	call	ct_set
	addi	a1,s0,320
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 93 "test.c" 1
	msettilemi 2
# 0 "" 2
# 95 "test.c" 1
	msettileni 3
# 0 "" 2
# 97 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	mv	t0,s2
 #APP
# 99 "test.c" 1
	msettilen t0  # msettilen t0 - t0 = 0x00000001
# 0 "" 2
 #NO_APP
	lui	s3,%hi(ct_out+1284)
	li	a1,-1515872256
	addi	a0,s3,%lo(ct_out+1284)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s2,%hi(ct_out+1348)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s2,%lo(ct_out+1348)
	li	a2,16
	call	ct_fill
	addi	t0,s3,%lo(ct_out+1284)
	li	t1,16
 #APP
# 103 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s2,%lo(ct_out+1348)
 #APP
# 105 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1412)
	addi	a0,a0,%lo(ct_out+1412)
	call	ct_dump
	li	a5,3
	sw	a5,0(s1)
 #APP
# 110 "test.c" 1
	# ---- CASE 04 [edge]
# 0 "" 2
 #NO_APP
	li	a0,4
	addi	a1,s0,384
	call	ct_set
	addi	a1,s0,448
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 114 "test.c" 1
	msettilemi 2
# 0 "" 2
# 116 "test.c" 1
	msettileni 3
# 0 "" 2
# 118 "test.c" 1
	msettileki 5
# 0 "" 2
# 120 "test.c" 1
	msettilen t0  # msettilen t0 - t0 = 0x00000000
# 0 "" 2
 #NO_APP
	lui	s3,%hi(ct_out+1924)
	li	a1,-1515872256
	addi	a0,s3,%lo(ct_out+1924)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s2,%hi(ct_out+1988)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s2,%lo(ct_out+1988)
	li	a2,16
	call	ct_fill
	addi	t0,s3,%lo(ct_out+1924)
	li	t1,16
 #APP
# 124 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s2,%lo(ct_out+1988)
 #APP
# 126 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	li	s2,4
	call	ct_dump
	sw	s2,0(s1)
 #APP
# 131 "test.c" 1
	# ---- CASE 05 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,512
	mv	a0,s2
	call	ct_set
	addi	a1,s0,576
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 135 "test.c" 1
	msettilemi 2
# 0 "" 2
# 137 "test.c" 1
	msettileni 3
# 0 "" 2
# 139 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	li	t0,5
 #APP
# 141 "test.c" 1
	msettilen t0  # msettilen t0 - t0 = 0x00000005
# 0 "" 2
 #NO_APP
	lui	s4,%hi(ct_out+2564)
	li	a1,-1515872256
	addi	a0,s4,%lo(ct_out+2564)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s3,%hi(ct_out+2628)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s3,%lo(ct_out+2628)
	li	a2,16
	call	ct_fill
	addi	t0,s4,%lo(ct_out+2564)
	li	t1,16
 #APP
# 145 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s3,%lo(ct_out+2628)
 #APP
# 147 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2692)
	addi	a0,a0,%lo(ct_out+2692)
	call	ct_dump
	li	a5,5
	sw	a5,0(s1)
 #APP
# 152 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,640
	mv	a0,s2
	call	ct_set
	addi	a1,s0,704
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 156 "test.c" 1
	msettilemi 2
# 0 "" 2
# 158 "test.c" 1
	msettileni 3
# 0 "" 2
# 160 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	li	t0,-1
 #APP
# 162 "test.c" 1
	msettilen t0  # msettilen t0 - t0 = 0xFFFFFFFF
# 0 "" 2
 #NO_APP
	lui	s4,%hi(ct_out+3204)
	li	a1,-1515872256
	addi	a0,s4,%lo(ct_out+3204)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s3,%hi(ct_out+3268)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s3,%lo(ct_out+3268)
	li	a2,16
	call	ct_fill
	addi	t0,s4,%lo(ct_out+3204)
	li	t1,16
 #APP
# 166 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s3,%lo(ct_out+3268)
 #APP
# 168 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3332)
	addi	a0,a0,%lo(ct_out+3332)
	call	ct_dump
	li	a5,6
	sw	a5,0(s1)
 #APP
# 173 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,768
	mv	a0,s2
	call	ct_set
	addi	a1,s0,832
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 177 "test.c" 1
	msettilemi 2
# 0 "" 2
# 179 "test.c" 1
	msettileni 3
# 0 "" 2
# 181 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	li	t0,-2147483648
 #APP
# 183 "test.c" 1
	msettilen t0  # msettilen t0 - t0 = 0x80000000
# 0 "" 2
 #NO_APP
	lui	s4,%hi(ct_out+3844)
	li	a1,-1515872256
	addi	a0,s4,%lo(ct_out+3844)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s3,%hi(ct_out+3908)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s3,%lo(ct_out+3908)
	li	a2,16
	call	ct_fill
	addi	t0,s4,%lo(ct_out+3844)
	li	t1,16
 #APP
# 187 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s3,%lo(ct_out+3908)
 #APP
# 189 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3972)
	addi	a0,a0,%lo(ct_out+3972)
	call	ct_dump
	li	a5,7
	sw	a5,0(s1)
 #APP
# 194 "test.c" 1
	# ---- CASE 08 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s2
	addi	a1,s0,896
	call	ct_set
	addi	a1,s0,960
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 198 "test.c" 1
	msettilemi 2
# 0 "" 2
# 200 "test.c" 1
	msettileni 3
# 0 "" 2
# 202 "test.c" 1
	msettileki 5
# 0 "" 2
 #NO_APP
	li	t0,65536
	addi	t0,t0,2
 #APP
# 204 "test.c" 1
	msettilen t0  # msettilen t0 - t0 = 0x00010002
# 0 "" 2
 #NO_APP
	lui	s2,%hi(ct_out+4484)
	li	a1,-1515872256
	addi	a0,s2,%lo(ct_out+4484)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s0,%hi(ct_out+4548)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s0,%lo(ct_out+4548)
	li	a2,16
	call	ct_fill
	addi	t0,s2,%lo(ct_out+4484)
	li	t1,16
 #APP
# 208 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s0,%lo(ct_out+4548)
 #APP
# 210 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4612)
	addi	a0,a0,%lo(ct_out+4612)
	call	ct_dump
	lw	ra,28(sp)
	lw	s0,24(sp)
	li	a5,8
	sw	a5,0(s1)
	lw	s2,16(sp)
	lw	s1,20(sp)
	lw	s3,12(sp)
	lw	s4,8(sp)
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
	.word	865993149
	.word	466910996
	.word	988148164
	.word	365360639
	.word	-907936548
	.word	-431733422
	.word	1818128454
	.word	1156605084
	.word	728551934
	.word	333470512
	.word	-809489748
	.word	-1325461440
	.word	-366821855
	.word	1514523134
	.word	-1836071226
	.word	1120851852
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-21507076
	.word	161707017
	.word	1810411780
	.word	-361619016
	.word	2044646332
	.word	-1376530656
	.word	1511034001
	.word	1655109065
	.word	-2023515334
	.word	365179851
	.word	526938063
	.word	2094401169
	.word	283689143
	.word	1640327039
	.word	2143361791
	.word	-129653914
	.type	d2, @object
	.size	d2, 64
d2:
	.word	1900120893
	.word	-1523142010
	.word	-1397959955
	.word	-1042172510
	.word	-2026907122
	.word	1619780254
	.word	874506387
	.word	1756063581
	.word	2141788854
	.word	1233575172
	.word	902141579
	.word	-1171502862
	.word	1701569764
	.word	-1599171279
	.word	1842220048
	.word	685560730
	.type	d3, @object
	.size	d3, 64
d3:
	.word	-1078004523
	.word	-971728727
	.word	-1706612206
	.word	-493036952
	.word	58232949
	.word	302168095
	.word	-31053451
	.word	355866866
	.word	10122025
	.word	-666782906
	.word	1543671144
	.word	-225440102
	.word	-85542128
	.word	-1725743372
	.word	-989386902
	.word	755121057
	.type	d4, @object
	.size	d4, 64
d4:
	.word	1881328977
	.word	-1274658017
	.word	907321166
	.word	887171602
	.word	-1006088778
	.word	-1955010540
	.word	-89048349
	.word	1300503438
	.word	1149228116
	.word	-1969502374
	.word	417096468
	.word	1037874183
	.word	200059689
	.word	-41461662
	.word	-297948259
	.word	-636351926
	.type	d5, @object
	.size	d5, 64
d5:
	.word	1119809239
	.word	-135963148
	.word	1242801184
	.word	-952281941
	.word	-986625850
	.word	-1836799631
	.word	-993999105
	.word	297342938
	.word	-1949185700
	.word	1750864772
	.word	-954360736
	.word	-1879833602
	.word	-637537858
	.word	-211119082
	.word	-1636451932
	.word	-1419524812
	.type	d6, @object
	.size	d6, 64
d6:
	.word	399229806
	.word	1245576350
	.word	1021766949
	.word	673317157
	.word	-1143616031
	.word	-211098257
	.word	1334256446
	.word	1147414705
	.word	-2074197854
	.word	480030607
	.word	1830290244
	.word	-2017804001
	.word	-1716401592
	.word	-298209735
	.word	1595263165
	.word	-1893764441
	.type	d7, @object
	.size	d7, 64
d7:
	.word	-1530864163
	.word	-1160347155
	.word	900335492
	.word	-584693909
	.word	-943995124
	.word	-1551372902
	.word	-1108133535
	.word	17756881
	.word	615540704
	.word	-137446312
	.word	-440737280
	.word	-1754976446
	.word	-760390049
	.word	58158337
	.word	1802894604
	.word	1562001527
	.type	d8, @object
	.size	d8, 64
d8:
	.word	-1467946363
	.word	1380521216
	.word	1697229032
	.word	335278445
	.word	459777117
	.word	46356547
	.word	-1014388666
	.word	-416121801
	.word	-1859688957
	.word	1600515611
	.word	2016654898
	.word	-896241761
	.word	470594903
	.word	-1763182705
	.word	-813113853
	.word	1824082037
	.type	d9, @object
	.size	d9, 64
d9:
	.word	968167316
	.word	462670835
	.word	313497142
	.word	-128468716
	.word	812295333
	.word	-1256080882
	.word	1902007505
	.word	-679396639
	.word	-2102010187
	.word	1613899997
	.word	1433308275
	.word	-816609500
	.word	-2090868016
	.word	661310784
	.word	467474827
	.word	585213271
	.type	d10, @object
	.size	d10, 64
d10:
	.word	826197085
	.word	-1096614089
	.word	-1844678167
	.word	-393032481
	.word	418547092
	.word	-978133788
	.word	-1095835411
	.word	-1865414085
	.word	-1375753018
	.word	-170195343
	.word	-1522483609
	.word	518377011
	.word	1386719537
	.word	-1911508855
	.word	950745498
	.word	-1200411272
	.type	d11, @object
	.size	d11, 64
d11:
	.word	1670668396
	.word	1315209780
	.word	2120623466
	.word	-321962197
	.word	-1335809811
	.word	111680711
	.word	-2111098944
	.word	281444634
	.word	-1058530189
	.word	2037372238
	.word	910145027
	.word	-602196442
	.word	-1735058315
	.word	-2005216185
	.word	249504261
	.word	1619915038
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-1805119405
	.word	-787036390
	.word	-248502164
	.word	-222818459
	.word	-1136811489
	.word	1654024510
	.word	-1538353338
	.word	-2074644874
	.word	-881254847
	.word	1304357642
	.word	-819319816
	.word	988604768
	.word	-584268559
	.word	1784865871
	.word	-857710891
	.word	2056982909
	.type	d13, @object
	.size	d13, 64
d13:
	.word	324982809
	.word	1998634124
	.word	1014238091
	.word	1546466594
	.word	462855012
	.word	816322337
	.word	1084795187
	.word	228459258
	.word	2127421524
	.word	-186021283
	.word	-1948714866
	.word	-984800024
	.word	-815157086
	.word	486106481
	.word	-1328404964
	.word	-1709985258
	.type	d14, @object
	.size	d14, 64
d14:
	.word	1916478595
	.word	-2080513024
	.word	689259577
	.word	-2087175414
	.word	-585118883
	.word	-636110970
	.word	1379175161
	.word	-181223110
	.word	-1465435792
	.word	732666037
	.word	-532206248
	.word	1975595370
	.word	-1055021844
	.word	-1506881103
	.word	1258077699
	.word	1610699010
	.type	d15, @object
	.size	d15, 64
d15:
	.word	1616903136
	.word	42101301
	.word	1476262934
	.word	-1989827943
	.word	1032098687
	.word	1402712444
	.word	1911869254
	.word	1334146549
	.word	1527006140
	.word	914306022
	.word	292206741
	.word	-491734606
	.word	1042206580
	.word	303296230
	.word	-253625743
	.word	441342905
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5124
ct_out:
	.zero	5124
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
