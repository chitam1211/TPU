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
 #APP
# 49 "test.c" 1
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
	li	t0,0
	li	t1,0
 #APP
# 53 "test.c" 1
	msettilemi 4
# 0 "" 2
# 55 "test.c" 1
	msettileni 4
# 0 "" 2
# 57 "test.c" 1
	msettileki 4
# 0 "" 2
# 59 "test.c" 1
	mfmax.s.mm acc0, acc1, acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4)
	addi	a0,a0,%lo(ct_out+4)
	call	ct_dump
	lui	s3,%hi(ct_out)
	addi	s3,s3,%lo(ct_out)
	li	a5,1
	sw	a5,0(s3)
 #APP
# 64 "test.c" 1
	# ---- CASE 02 [normal]
# 0 "" 2
 #NO_APP
	li	a0,6
	addi	a1,s0,128
	call	ct_set
	addi	a1,s0,192
	li	a0,7
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 68 "test.c" 1
	msettilemi 4
# 0 "" 2
# 70 "test.c" 1
	msettileni 4
# 0 "" 2
# 72 "test.c" 1
	msettileki 4
# 0 "" 2
# 74 "test.c" 1
	mfmax.s.mm acc1, acc2, acc3
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+516)
	addi	a0,a0,%lo(ct_out+516)
	call	ct_dump
	li	a5,2
	sw	a5,0(s3)
 #APP
# 79 "test.c" 1
	# ---- CASE 03 [normal]
# 0 "" 2
 #NO_APP
	li	a0,5
	addi	a1,s0,256
	call	ct_set
	addi	a1,s0,320
	li	a0,6
	call	ct_set
	addi	a1,s0,384
	li	a0,4
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 84 "test.c" 1
	msettilemi 2
# 0 "" 2
# 86 "test.c" 1
	msettileni 3
# 0 "" 2
# 88 "test.c" 1
	msettileki 4
# 0 "" 2
# 90 "test.c" 1
	mfmax.s.mm acc0, acc1, acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1028)
	addi	a0,a0,%lo(ct_out+1028)
	call	ct_dump
	li	a5,3
	sw	a5,0(s3)
 #APP
# 95 "test.c" 1
	# ---- CASE 04 [edge]
# 0 "" 2
 #NO_APP
	li	a0,5
	addi	a1,s0,448
	call	ct_set
	addi	a1,s0,512
	li	a0,6
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 99 "test.c" 1
	msettilemi 4
# 0 "" 2
# 101 "test.c" 1
	msettileni 4
# 0 "" 2
# 103 "test.c" 1
	msettileki 4
# 0 "" 2
# 105 "test.c" 1
	mfmax.s.mm acc0, acc1, acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1540)
	addi	a0,a0,%lo(ct_out+1540)
	call	ct_dump
	li	a5,4
	sw	a5,0(s3)
 #APP
# 110 "test.c" 1
	# ---- CASE 05 [edge]
# 0 "" 2
 #NO_APP
	li	a0,5
	addi	a1,s0,576
	call	ct_set
	addi	a1,s0,640
	li	a0,6
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 114 "test.c" 1
	msettilemi 4
# 0 "" 2
# 116 "test.c" 1
	msettileni 4
# 0 "" 2
# 118 "test.c" 1
	msettileki 4
# 0 "" 2
# 120 "test.c" 1
	mfmax.s.mm acc3, acc1, acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	li	s2,5
	call	ct_dump
	sw	s2,0(s3)
 #APP
# 125 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	li	a0,7
	addi	a1,s0,704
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
	msettileki 4
# 0 "" 2
# 134 "test.c" 1
	mfmax.s.mm acc3, acc3, acc3
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2564)
	addi	a0,a0,%lo(ct_out+2564)
	li	s1,6
	call	ct_dump
	sw	s1,0(s3)
 #APP
# 139 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,768
	mv	a0,s2
	call	ct_set
	addi	a1,s0,832
	mv	a0,s1
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 143 "test.c" 1
	msettilemi 0
# 0 "" 2
# 145 "test.c" 1
	msettileni 4
# 0 "" 2
# 147 "test.c" 1
	msettileki 4
# 0 "" 2
# 149 "test.c" 1
	mfmax.s.mm acc0, acc1, acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3076)
	addi	a0,a0,%lo(ct_out+3076)
	call	ct_dump
	li	a5,7
	sw	a5,0(s3)
 #APP
# 154 "test.c" 1
	# ---- CASE 08 [edge]
# 0 "" 2
 #NO_APP
	addi	a1,s0,896
	mv	a0,s2
	call	ct_set
	addi	a1,s0,960
	mv	a0,s1
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 158 "test.c" 1
	msettilemi 6
# 0 "" 2
# 160 "test.c" 1
	msettileni 5
# 0 "" 2
# 162 "test.c" 1
	msettileki 4
# 0 "" 2
# 164 "test.c" 1
	mfmax.s.mm acc0, acc1, acc2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3588)
	addi	a0,a0,%lo(ct_out+3588)
	call	ct_dump
	li	a5,8
	sw	a5,0(s3)
 #APP
# 169 "test.c" 1
	# ---- CASE 09 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s2
	addi	a1,s0,1024
	call	ct_set
	addi	a1,s0,1088
	mv	a0,s1
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 173 "test.c" 1
	msettilemi 4
# 0 "" 2
# 175 "test.c" 1
	msettileni 4
# 0 "" 2
# 177 "test.c" 1
	msettileki 4
# 0 "" 2
# 179 "test.c" 1
	.word 0x385b1a2b  # mfmax acc0, acc1, acc2[0] (.mv.i)  [phai bi tu choi]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4100)
	addi	a0,a0,%lo(ct_out+4100)
	call	ct_dump
	li	a5,9
	sw	a5,0(s3)
 #APP
# 184 "test.c" 1
	# ---- CASE 10 [edge]
# 0 "" 2
 #NO_APP
	li	t0,0
	li	t1,0
 #APP
# 186 "test.c" 1
	msettilemi 4
# 0 "" 2
# 188 "test.c" 1
	msettileni 4
# 0 "" 2
# 190 "test.c" 1
	msettileki 4
# 0 "" 2
# 192 "test.c" 1
	.word 0x3bd7162b  # mfmax.h.mm acc0, acc1, acc2  [phai bi tu choi]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4612)
	addi	a0,a0,%lo(ct_out+4612)
	call	ct_dump
	lw	ra,28(sp)
	lw	s0,24(sp)
	li	a5,10
	sw	a5,0(s3)
	lw	s1,20(sp)
	lw	s2,16(sp)
	lw	s3,12(sp)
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
	.word	1065353216
	.word	1073741824
	.word	1077936128
	.word	1082130432
	.word	-1077936128
	.word	1048576000
	.word	1092616192
	.word	-1027080192
	.word	1148854272
	.word	-1107296256
	.word	1088421888
	.word	1199570944
	.word	1081081856
	.word	-1056964608
	.word	1056964608
	.word	1178657792
	.type	d1, @object
	.size	d1, 64
d1:
	.word	1056964608
	.word	-1073741824
	.word	1069547520
	.word	1082130432
	.word	1075838976
	.word	1061158912
	.word	-1054867456
	.word	1008981770
	.word	1056964608
	.word	1090519040
	.word	-1069547520
	.word	1149239296
	.word	-1066401792
	.word	1073741824
	.word	1056964608
	.word	-1082130432
	.type	d2, @object
	.size	d2, 64
d2:
	.word	1102547264
	.word	1044257285
	.word	-1079441723
	.word	1043859459
	.word	1107414743
	.word	1025070148
	.word	-1096163297
	.word	1035802578
	.word	1070078175
	.word	-1099056963
	.word	-1070668581
	.word	1012696215
	.word	1052536620
	.word	-1078744085
	.word	-1112616317
	.word	1060178908
	.type	d3, @object
	.size	d3, 64
d3:
	.word	-1051000679
	.word	-1047211473
	.word	-1035637444
	.word	1072927222
	.word	1049364412
	.word	-1077759938
	.word	-1053176228
	.word	1073494167
	.word	-1091533674
	.word	-1074746394
	.word	1101094022
	.word	1019215256
	.word	1058791412
	.word	1079435977
	.word	-1082592556
	.word	1107052317
	.type	d4, @object
	.size	d4, 64
d4:
	.word	1074609693
	.word	1048575270
	.word	-1050837261
	.word	-1086414522
	.word	-1092890906
	.word	1050689782
	.word	-1097137235
	.word	1074998580
	.word	1046491051
	.word	-1089286749
	.word	1039964906
	.word	1045345290
	.word	1088201725
	.word	1074999291
	.word	1109176473
	.word	1035704575
	.type	d5, @object
	.size	d5, 64
d5:
	.word	-1033273783
	.word	1069464131
	.word	1070783215
	.word	-1042518688
	.word	-1092875622
	.word	-1120161422
	.word	-1105625141
	.word	-1084435691
	.word	1060315757
	.word	1027300517
	.word	1037682294
	.word	-1100546938
	.word	-1082088962
	.word	-1028584144
	.word	-1103843891
	.word	1086540989
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-755028460
	.word	387847593
	.word	1610418367
	.word	417404692
	.word	-804094876
	.word	-1745825877
	.word	1560023987
	.word	291961471
	.word	1415455384
	.word	-943719210
	.word	861577663
	.word	1470959796
	.word	1061876359
	.word	-794892120
	.word	-2014210371
	.word	-144411178
	.type	d7, @object
	.size	d7, 64
d7:
	.word	0
	.word	-2147483648
	.word	2139095040
	.word	-8388608
	.word	2143289344
	.word	2139095041
	.word	1065353216
	.word	-1082130432
	.word	2139095039
	.word	-8388609
	.word	1
	.word	8388607
	.word	8388608
	.word	1077936128
	.word	-2147483648
	.word	2139095040
	.type	d8, @object
	.size	d8, 64
d8:
	.word	-2147483648
	.word	-2147483648
	.word	-8388608
	.word	-8388608
	.word	1065353216
	.word	1065353216
	.word	2143289344
	.word	2139095041
	.word	2139095039
	.word	2139095039
	.word	1
	.word	-2147483647
	.word	-2139095040
	.word	0
	.word	0
	.word	0
	.type	d9, @object
	.size	d9, 64
d9:
	.word	1065353216
	.word	1065353216
	.word	2139095039
	.word	8388608
	.word	1
	.word	-2147483647
	.word	1900671690
	.word	1077936128
	.word	-1077936128
	.word	1065353217
	.word	436207616
	.word	1602224128
	.word	-2147483648
	.word	0
	.word	8388609
	.word	1065353216
	.type	d10, @object
	.size	d10, 64
d10:
	.word	864026624
	.word	876609536
	.word	2139095039
	.word	-2147483647
	.word	1
	.word	-2147483647
	.word	1065353216
	.word	1051372203
	.word	1069547520
	.word	1065353217
	.word	436207616
	.word	1602224128
	.word	-2147483648
	.word	-2147483648
	.word	-2139095040
	.word	-1082130432
	.type	d11, @object
	.size	d11, 64
d11:
	.word	-1085381201
	.word	-1093169068
	.word	-1039423183
	.word	1041451128
	.word	1033656033
	.word	-1123312313
	.word	1096328094
	.word	-1078144085
	.word	1029540420
	.word	1073255541
	.word	-1065584984
	.word	-1083980409
	.word	1059548009
	.word	-1110928556
	.word	1075950097
	.word	1066157837
	.type	d12, @object
	.size	d12, 64
d12:
	.word	-1084232445
	.word	1077080488
	.word	1080515783
	.word	-1100692414
	.word	1066938785
	.word	1093967128
	.word	-1090067010
	.word	-1052491507
	.word	-1063920356
	.word	1025462424
	.word	1035152406
	.word	-1072935266
	.word	-1083899315
	.word	1056803866
	.word	1025661247
	.word	-1055929044
	.type	d13, @object
	.size	d13, 64
d13:
	.word	1077651926
	.word	1089009301
	.word	-1095559303
	.word	-1043426283
	.word	1062411554
	.word	-1097010657
	.word	-1075650652
	.word	1042813130
	.word	-1116929901
	.word	1125787784
	.word	1121070420
	.word	1043003932
	.word	-1090696717
	.word	1027830162
	.word	1077228918
	.word	-1047897625
	.type	d14, @object
	.size	d14, 64
d14:
	.word	-1056334010
	.word	1088749663
	.word	-1120989050
	.word	-1078506990
	.word	1059209666
	.word	-1096041832
	.word	-1080478834
	.word	-1074991195
	.word	1087762570
	.word	-1079939185
	.word	-1132759162
	.word	-1095366131
	.word	1026690653
	.word	-1082905086
	.word	-1133629739
	.word	1057786476
	.type	d15, @object
	.size	d15, 64
d15:
	.word	-1112987328
	.word	1019023757
	.word	1057354173
	.word	-1049738029
	.word	1087608688
	.word	1065140962
	.word	-1149094663
	.word	-1042332723
	.word	1063611007
	.word	-1100645654
	.word	1057618544
	.word	-1057328782
	.word	-1051817654
	.word	-1114690793
	.word	1051866114
	.word	-1089411658
	.type	d16, @object
	.size	d16, 64
d16:
	.word	-1099709370
	.word	1080856694
	.word	1085043973
	.word	-1085100009
	.word	999134693
	.word	1092392511
	.word	-1102235531
	.word	1028294563
	.word	1073585161
	.word	-1079364332
	.word	-1069475543
	.word	1121172704
	.word	-1084261264
	.word	-1130305581
	.word	1007836603
	.word	1042046843
	.type	d17, @object
	.size	d17, 64
d17:
	.word	-1103752065
	.word	1078006629
	.word	1051711439
	.word	-1128062445
	.word	1068760498
	.word	1082978401
	.word	-1125553418
	.word	1020345274
	.word	-1075095199
	.word	-1065058859
	.word	1027026603
	.word	-1080438154
	.word	-1049344422
	.word	1058422179
	.word	1052916498
	.word	-1068211310
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5124
ct_out:
	.zero	5124
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
