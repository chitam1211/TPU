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
# 44 "test.c" 1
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
# 48 "test.c" 1
	msettilemi 2
# 0 "" 2
# 50 "test.c" 1
	msettileni 3
# 0 "" 2
# 52 "test.c" 1
	msettileki 5
# 0 "" 2
# 54 "test.c" 1
	msettileki 16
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
# 58 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s2,%lo(ct_out+68)
 #APP
# 60 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+132)
	addi	a0,a0,%lo(ct_out+132)
	call	ct_dump
	li	a5,1
	sw	a5,0(s1)
 #APP
# 65 "test.c" 1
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
# 69 "test.c" 1
	msettilemi 2
# 0 "" 2
# 71 "test.c" 1
	msettileni 3
# 0 "" 2
# 73 "test.c" 1
	msettileki 5
# 0 "" 2
# 75 "test.c" 1
	msettileki 2
# 0 "" 2
 #NO_APP
	lui	s3,%hi(ct_out+644)
	li	a1,-1515872256
	addi	a0,s3,%lo(ct_out+644)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s2,%hi(ct_out+708)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s2,%lo(ct_out+708)
	li	a2,16
	call	ct_fill
	addi	t0,s3,%lo(ct_out+644)
	li	t1,16
 #APP
# 79 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s2,%lo(ct_out+708)
 #APP
# 81 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+772)
	addi	a0,a0,%lo(ct_out+772)
	call	ct_dump
	li	a5,2
	sw	a5,0(s1)
 #APP
# 86 "test.c" 1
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
# 90 "test.c" 1
	msettilemi 2
# 0 "" 2
# 92 "test.c" 1
	msettileni 3
# 0 "" 2
# 94 "test.c" 1
	msettileki 5
# 0 "" 2
# 96 "test.c" 1
	msettileki 1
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
# 100 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s2,%lo(ct_out+1348)
 #APP
# 102 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1412)
	addi	a0,a0,%lo(ct_out+1412)
	call	ct_dump
	li	a5,3
	sw	a5,0(s1)
 #APP
# 107 "test.c" 1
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
# 111 "test.c" 1
	msettilemi 2
# 0 "" 2
# 113 "test.c" 1
	msettileni 3
# 0 "" 2
# 115 "test.c" 1
	msettileki 5
# 0 "" 2
# 117 "test.c" 1
	msettileki 0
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
# 121 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s2,%lo(ct_out+1988)
 #APP
# 123 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	li	s2,4
	call	ct_dump
	sw	s2,0(s1)
 #APP
# 128 "test.c" 1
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
# 132 "test.c" 1
	msettilemi 2
# 0 "" 2
# 134 "test.c" 1
	msettileni 3
# 0 "" 2
# 136 "test.c" 1
	msettileki 5
# 0 "" 2
# 138 "test.c" 1
	msettileki 17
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
# 142 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s3,%lo(ct_out+2628)
 #APP
# 144 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2692)
	addi	a0,a0,%lo(ct_out+2692)
	call	ct_dump
	li	a5,5
	sw	a5,0(s1)
 #APP
# 149 "test.c" 1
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
# 153 "test.c" 1
	msettilemi 2
# 0 "" 2
# 155 "test.c" 1
	msettileni 3
# 0 "" 2
# 157 "test.c" 1
	msettileki 5
# 0 "" 2
# 159 "test.c" 1
	msettileki 1023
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
# 163 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s3,%lo(ct_out+3268)
 #APP
# 165 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3332)
	addi	a0,a0,%lo(ct_out+3332)
	call	ct_dump
	li	a5,6
	sw	a5,0(s1)
 #APP
# 170 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s2
	addi	a1,s0,768
	call	ct_set
	addi	a1,s0,832
	li	a0,0
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 174 "test.c" 1
	msettilemi 2
# 0 "" 2
# 176 "test.c" 1
	msettileni 3
# 0 "" 2
# 178 "test.c" 1
	msettileki 5
# 0 "" 2
# 180 "test.c" 1
	msettileki 15
# 0 "" 2
 #NO_APP
	lui	s2,%hi(ct_out+3844)
	li	a1,-1515872256
	addi	a0,s2,%lo(ct_out+3844)
	addi	a1,a1,1445
	li	a2,16
	call	ct_fill
	lui	s0,%hi(ct_out+3908)
	li	a1,-1515872256
	addi	a1,a1,1445
	addi	a0,s0,%lo(ct_out+3908)
	li	a2,16
	call	ct_fill
	addi	t0,s2,%lo(ct_out+3844)
	li	t1,16
 #APP
# 184 "test.c" 1
	msce32 acc0, (t0), t1  # msce32 acc0, (t0), t1 - probe M x N
# 0 "" 2
 #NO_APP
	addi	t0,s0,%lo(ct_out+3908)
 #APP
# 186 "test.c" 1
	msae8 tr0, (t0), t1  # msae8 tr0, (t0), t1 - probe M x K
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3972)
	addi	a0,a0,%lo(ct_out+3972)
	call	ct_dump
	lw	ra,28(sp)
	lw	s0,24(sp)
	li	a5,7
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
	.word	699464054
	.word	-103747676
	.word	1861969294
	.word	1975256275
	.word	998610775
	.word	-1356087933
	.word	-928454551
	.word	519022171
	.word	-984113069
	.word	718219123
	.word	-452759405
	.word	-1908477319
	.word	629275679
	.word	105437590
	.word	-1627535287
	.word	1230247969
	.type	d1, @object
	.size	d1, 64
d1:
	.word	-1046530546
	.word	-434031235
	.word	1244408542
	.word	566360621
	.word	-1078741586
	.word	437240573
	.word	857688823
	.word	2096794544
	.word	-2012614527
	.word	-415460856
	.word	782565178
	.word	1871761533
	.word	-1350157588
	.word	117166240
	.word	-1404445578
	.word	-658953301
	.type	d2, @object
	.size	d2, 64
d2:
	.word	-991053933
	.word	-690302852
	.word	-1752234956
	.word	-1226203517
	.word	735938713
	.word	-2018642216
	.word	1674713095
	.word	-1362442178
	.word	-2101549014
	.word	-2038833018
	.word	130377637
	.word	-1509090994
	.word	1788264414
	.word	1990766529
	.word	-57018507
	.word	1897916051
	.type	d3, @object
	.size	d3, 64
d3:
	.word	1571958410
	.word	488486717
	.word	-450903458
	.word	-873201073
	.word	-1107993913
	.word	13090845
	.word	1741928834
	.word	-1510201178
	.word	-696999360
	.word	668247470
	.word	-615502521
	.word	-458556205
	.word	-1752379313
	.word	1033541719
	.word	-1936407683
	.word	823694065
	.type	d4, @object
	.size	d4, 64
d4:
	.word	118835703
	.word	-1760773859
	.word	2086225717
	.word	-1039215618
	.word	1926747819
	.word	-1668479785
	.word	2055080179
	.word	1674618034
	.word	-400058933
	.word	1456836051
	.word	82789453
	.word	-1969428317
	.word	-1779235475
	.word	1964688718
	.word	1146050587
	.word	-1640635786
	.type	d5, @object
	.size	d5, 64
d5:
	.word	1552684835
	.word	621465615
	.word	266201982
	.word	-619973236
	.word	-1035730385
	.word	-668963553
	.word	-205280255
	.word	108344774
	.word	-954440471
	.word	-1434339853
	.word	601760320
	.word	902107622
	.word	1044503977
	.word	1702475475
	.word	-1828306865
	.word	111343540
	.type	d6, @object
	.size	d6, 64
d6:
	.word	959822858
	.word	-772819807
	.word	823553915
	.word	-1575975206
	.word	-1102486185
	.word	-20694870
	.word	1560839702
	.word	-453920017
	.word	-1540567384
	.word	169067602
	.word	1162364359
	.word	1032088993
	.word	1649938297
	.word	990471787
	.word	109101852
	.word	1734447321
	.type	d7, @object
	.size	d7, 64
d7:
	.word	327277504
	.word	-405765363
	.word	-848016708
	.word	-672390188
	.word	574658074
	.word	-29858433
	.word	1493384204
	.word	-910370279
	.word	-1745003193
	.word	516802111
	.word	1173122246
	.word	1680062719
	.word	2120959212
	.word	1424801813
	.word	-1546445186
	.word	-1666125097
	.type	d8, @object
	.size	d8, 64
d8:
	.word	1176747290
	.word	534864014
	.word	1094627635
	.word	1164225784
	.word	-1938244779
	.word	-900681800
	.word	-2127410371
	.word	618447295
	.word	-289769523
	.word	1755264673
	.word	496676616
	.word	285782890
	.word	-1495606124
	.word	-1487376321
	.word	-1099740011
	.word	827943935
	.type	d9, @object
	.size	d9, 64
d9:
	.word	329851406
	.word	954080762
	.word	1069902641
	.word	1878783973
	.word	274359919
	.word	-1754467881
	.word	-1380385789
	.word	1317712562
	.word	403566985
	.word	-1186211424
	.word	490757380
	.word	-910774617
	.word	359362452
	.word	744950300
	.word	-1732969763
	.word	808829118
	.type	d10, @object
	.size	d10, 64
d10:
	.word	1748275659
	.word	-444607948
	.word	40756369
	.word	-1485757031
	.word	-184989513
	.word	967326852
	.word	-579896593
	.word	-1752929632
	.word	21949434
	.word	-1419933584
	.word	85086698
	.word	1179510749
	.word	1038945435
	.word	1721078556
	.word	-1639293327
	.word	-1908462040
	.type	d11, @object
	.size	d11, 64
d11:
	.word	465953802
	.word	693284136
	.word	1808380661
	.word	-222104930
	.word	19303633
	.word	-1776290446
	.word	-1966225158
	.word	1237524404
	.word	-256888655
	.word	641844986
	.word	-1784004163
	.word	-1777864929
	.word	-404688183
	.word	36272297
	.word	-1634700747
	.word	2059769664
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-626123937
	.word	-1312018933
	.word	-1184578848
	.word	584929012
	.word	1894958066
	.word	998436304
	.word	649884402
	.word	-74366281
	.word	-920983509
	.word	-1450092516
	.word	1471389344
	.word	-1973693804
	.word	123837676
	.word	896183393
	.word	-459941657
	.word	2012336155
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-1495141607
	.word	385815835
	.word	1376032242
	.word	-1047563984
	.word	1830653401
	.word	13052276
	.word	791070856
	.word	-414499176
	.word	-309466284
	.word	523093270
	.word	1376130761
	.word	1981231389
	.word	-1662593511
	.word	-821334998
	.word	-1252417380
	.word	-957816754
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 4484
ct_out:
	.zero	4484
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
