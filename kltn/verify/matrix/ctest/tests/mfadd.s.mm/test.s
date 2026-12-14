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
	mfadd.s.mm acc0, acc1, acc2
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
	mfadd.s.mm acc1, acc2, acc3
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
	mfadd.s.mm acc0, acc1, acc2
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
	mfadd.s.mm acc0, acc1, acc2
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
	mfadd.s.mm acc3, acc1, acc2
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
	mfadd.s.mm acc3, acc3, acc3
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
	mfadd.s.mm acc0, acc1, acc2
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
	mfadd.s.mm acc0, acc1, acc2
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
	.word 0x085b1a2b  # mfadd acc0, acc1, acc2[0] (.mv.i)  [phai bi tu choi]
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
	.word 0x0bd7162b  # mfadd.h.mm acc0, acc1, acc2  [phai bi tu choi]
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
	.word	1015688769
	.word	-1104905683
	.word	-1084390050
	.word	-1068008621
	.word	1065743700
	.word	-1069448923
	.word	1003767913
	.word	-1086285286
	.word	1082406544
	.word	-1035562796
	.word	1046305084
	.word	1104524113
	.word	-1079136503
	.word	1077162693
	.word	1086563726
	.word	1081388138
	.type	d3, @object
	.size	d3, 64
d3:
	.word	1085722098
	.word	1113663485
	.word	1095748952
	.word	-1095752380
	.word	-1088117170
	.word	1097762087
	.word	1078787960
	.word	1034752995
	.word	1031518032
	.word	-1036313701
	.word	1081109971
	.word	1029660333
	.word	1033302768
	.word	-1084989488
	.word	1079272987
	.word	-1098389916
	.type	d4, @object
	.size	d4, 64
d4:
	.word	-1098743438
	.word	-1078290920
	.word	1029156693
	.word	1052602221
	.word	-1043265012
	.word	-1094173584
	.word	1080781530
	.word	1013245856
	.word	-1115147140
	.word	1122821042
	.word	-1078917208
	.word	1085307551
	.word	1060086574
	.word	-1087416873
	.word	1033743790
	.word	1056306423
	.type	d5, @object
	.size	d5, 64
d5:
	.word	-1113253956
	.word	-1075039663
	.word	-1089793065
	.word	1050231728
	.word	-1088058157
	.word	1102266679
	.word	1011293226
	.word	1037981854
	.word	-1132671330
	.word	1074743426
	.word	1070380728
	.word	-1096028408
	.word	1049683843
	.word	1086138322
	.word	-1101441708
	.word	-1083105204
	.type	d6, @object
	.size	d6, 64
d6:
	.word	601415845
	.word	-1826866439
	.word	-625269192
	.word	369521636
	.word	-1722485822
	.word	682417824
	.word	1054366206
	.word	2135820925
	.word	-2038649916
	.word	182103573
	.word	1063774525
	.word	-5905317
	.word	-2031691445
	.word	-683052575
	.word	-416773482
	.word	-2068908109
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
	.word	1037291739
	.word	1047143715
	.word	1050334369
	.word	-1061055870
	.word	-1100133122
	.word	-1133016852
	.word	-1062900144
	.word	-1079110374
	.word	-1083937525
	.word	1106189914
	.word	1076287119
	.word	1126366330
	.word	1075314473
	.word	1070123649
	.word	-1058207219
	.word	1027506470
	.type	d12, @object
	.size	d12, 64
d12:
	.word	1031731276
	.word	-1070620084
	.word	-1110632092
	.word	-1116493583
	.word	1088081219
	.word	1131588336
	.word	-1124817002
	.word	1041222662
	.word	1040171027
	.word	-1081366250
	.word	1046126181
	.word	-1093157859
	.word	1024356618
	.word	1070728174
	.word	1119630988
	.word	1078824615
	.type	d13, @object
	.size	d13, 64
d13:
	.word	-1124849791
	.word	1060481394
	.word	-1063560667
	.word	1050401439
	.word	-1101197052
	.word	1051042907
	.word	1015079346
	.word	-1118523597
	.word	1091017153
	.word	-1057834506
	.word	-1038084315
	.word	-1076619591
	.word	1059246425
	.word	1122858385
	.word	-1029372038
	.word	-1080253829
	.type	d14, @object
	.size	d14, 64
d14:
	.word	1021656139
	.word	-1085522259
	.word	1096891479
	.word	-1104183370
	.word	1054318566
	.word	1052094566
	.word	1055049933
	.word	-1058286042
	.word	-1135086783
	.word	1069247831
	.word	-1070822305
	.word	1039880914
	.word	-1070860048
	.word	-1128006761
	.word	1033170702
	.word	1020109288
	.type	d15, @object
	.size	d15, 64
d15:
	.word	1071130164
	.word	-1114395742
	.word	-1055818994
	.word	1088937563
	.word	1073162372
	.word	-1034768265
	.word	1065673486
	.word	-1076406775
	.word	-1068362147
	.word	-1104077480
	.word	1078497420
	.word	-1082224702
	.word	-1099550270
	.word	1042653759
	.word	-1084182117
	.word	1105642312
	.type	d16, @object
	.size	d16, 64
d16:
	.word	1107227070
	.word	-1049151750
	.word	1048088225
	.word	1082621368
	.word	1119920687
	.word	-1049144358
	.word	1088778718
	.word	-1060446651
	.word	-1080568149
	.word	-1055909434
	.word	-1081954955
	.word	-1074217579
	.word	1086586714
	.word	1119820893
	.word	1036850365
	.word	-1057379761
	.type	d17, @object
	.size	d17, 64
d17:
	.word	-1130420594
	.word	1059192247
	.word	-1051824051
	.word	-1089499306
	.word	1020432212
	.word	-1080238211
	.word	-1090377034
	.word	1094412982
	.word	1055088757
	.word	-1083537705
	.word	1034073589
	.word	-1110249797
	.word	-1030852582
	.word	1053791022
	.word	-1064556935
	.word	1025110473
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5124
ct_out:
	.zero	5124
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
