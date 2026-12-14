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
# 61 "test.c" 1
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
# 66 "test.c" 1
	msettilemi 4
# 0 "" 2
# 68 "test.c" 1
	msettileni 4
# 0 "" 2
# 70 "test.c" 1
	msettileki 4
# 0 "" 2
# 72 "test.c" 1
	mfmacc.s acc0, tr1, tr0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4)
	lui	s6,%hi(ct_out)
	addi	a0,a0,%lo(ct_out+4)
	addi	s6,s6,%lo(ct_out)
	li	s1,1
	call	ct_dump
	sw	s1,0(s6)
 #APP
# 77 "test.c" 1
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
# 82 "test.c" 1
	msettilemi 4
# 0 "" 2
# 84 "test.c" 1
	msettileni 4
# 0 "" 2
# 86 "test.c" 1
	msettileki 4
# 0 "" 2
# 88 "test.c" 1
	mfmacc.s acc1, tr3, tr2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+516)
	addi	a0,a0,%lo(ct_out+516)
	li	s4,2
	call	ct_dump
	sw	s4,0(s6)
 #APP
# 93 "test.c" 1
	# ---- CASE 03 [normal]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,384
	call	ct_set
	addi	a1,s0,448
	mv	a0,s1
	call	ct_set
	addi	a1,s0,512
	li	a0,6
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 98 "test.c" 1
	msettilemi 3
# 0 "" 2
# 100 "test.c" 1
	msettileni 2
# 0 "" 2
# 102 "test.c" 1
	msettileki 3
# 0 "" 2
# 104 "test.c" 1
	mfmacc.s acc2, tr1, tr0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1028)
	addi	a0,a0,%lo(ct_out+1028)
	li	s3,3
	call	ct_dump
	sw	s3,0(s6)
 #APP
# 109 "test.c" 1
	# ---- CASE 04 [normal]
# 0 "" 2
 #NO_APP
	addi	a1,s0,576
	mv	a0,s1
	call	ct_set
	addi	a1,s0,640
	mv	a0,s4
	call	ct_set
	addi	a1,s0,704
	li	a0,7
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
	msettileki 1
# 0 "" 2
# 120 "test.c" 1
	mfmacc.s acc3, tr2, tr1
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+1540)
	addi	a0,a0,%lo(ct_out+1540)
	li	s2,4
	call	ct_dump
	sw	s2,0(s6)
 #APP
# 125 "test.c" 1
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
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 130 "test.c" 1
	msettilemi 4
# 0 "" 2
# 132 "test.c" 1
	msettileni 4
# 0 "" 2
# 134 "test.c" 1
	msettileki 4
# 0 "" 2
# 136 "test.c" 1
	mfmacc.s acc0, tr1, tr0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2052)
	addi	a0,a0,%lo(ct_out+2052)
	li	s5,5
	call	ct_dump
	sw	s5,0(s6)
 #APP
# 141 "test.c" 1
	# ---- CASE 06 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s4
	addi	a1,s0,960
	call	ct_set
	addi	a1,s0,1024
	mv	a0,s3
	call	ct_set
	addi	a1,s0,1088
	mv	a0,s2
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 146 "test.c" 1
	msettilemi 4
# 0 "" 2
# 148 "test.c" 1
	msettileni 4
# 0 "" 2
# 150 "test.c" 1
	msettileki 4
# 0 "" 2
# 152 "test.c" 1
	mfmacc.s acc0, tr3, tr2
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+2564)
	addi	a0,a0,%lo(ct_out+2564)
	li	s4,6
	call	ct_dump
	sw	s4,0(s6)
 #APP
# 157 "test.c" 1
	# ---- CASE 07 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,1152
	call	ct_set
	addi	a1,s0,1216
	mv	a0,s1
	call	ct_set
	mv	a0,s4
	addi	a1,s0,1280
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 162 "test.c" 1
	msettilemi 4
# 0 "" 2
# 164 "test.c" 1
	msettileni 4
# 0 "" 2
# 166 "test.c" 1
	msettileki 4
# 0 "" 2
# 168 "test.c" 1
	mfmacc.s acc2, tr1, tr0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3076)
	addi	a0,a0,%lo(ct_out+3076)
	li	s4,7
	call	ct_dump
	sw	s4,0(s6)
 #APP
# 173 "test.c" 1
	# ---- CASE 08 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,1344
	call	ct_set
	addi	a1,s0,1408
	mv	a0,s1
	call	ct_set
	mv	a0,s5
	addi	a1,s0,1472
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 178 "test.c" 1
	msettilemi 4
# 0 "" 2
# 180 "test.c" 1
	msettileni 4
# 0 "" 2
# 182 "test.c" 1
	msettileki 8
# 0 "" 2
# 184 "test.c" 1
	mfmacc.s acc1, tr1, tr0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+3588)
	addi	a0,a0,%lo(ct_out+3588)
	call	ct_dump
	li	a5,8
	sw	a5,0(s6)
 #APP
# 189 "test.c" 1
	# ---- CASE 09 [edge]
# 0 "" 2
 #NO_APP
	li	a0,0
	addi	a1,s0,1536
	call	ct_set
	mv	a0,s1
	addi	a1,s0,1600
	call	ct_set
	mv	a0,s2
	addi	a1,s0,1664
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 194 "test.c" 1
	msettilemi 0
# 0 "" 2
# 196 "test.c" 1
	msettileni 4
# 0 "" 2
# 198 "test.c" 1
	msettileki 4
# 0 "" 2
# 200 "test.c" 1
	mfmacc.s acc0, tr1, tr0
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4100)
	addi	a0,a0,%lo(ct_out+4100)
	call	ct_dump
	li	a5,9
	sw	a5,0(s6)
 #APP
# 205 "test.c" 1
	# ---- CASE 10 [edge]
# 0 "" 2
 #NO_APP
	mv	a0,s3
	addi	a1,s0,1728
	call	ct_set
	addi	a1,s0,1792
	mv	a0,s4
	call	ct_set
	li	t0,0
	li	t1,0
 #APP
# 209 "test.c" 1
	msettilemi 4
# 0 "" 2
# 211 "test.c" 1
	msettileni 4
# 0 "" 2
# 213 "test.c" 1
	msettileki 4
# 0 "" 2
# 215 "test.c" 1
	mfmacc.s acc3, tr3, tr3
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+4612)
	addi	a0,a0,%lo(ct_out+4612)
	call	ct_dump
	li	a5,10
	sw	a5,0(s6)
 #APP
# 220 "test.c" 1
	# ---- CASE 11 [edge]
# 0 "" 2
 #NO_APP
	li	t0,0
	li	t1,0
 #APP
# 222 "test.c" 1
	msettilemi 4
# 0 "" 2
# 224 "test.c" 1
	msettileni 4
# 0 "" 2
# 226 "test.c" 1
	msettileki 4
# 0 "" 2
# 228 "test.c" 1
	.word 0x08140a2b  # mfmacc.s.h acc0, tr1, tr0  [phai bi tu choi]
# 0 "" 2
 #NO_APP
	lui	a0,%hi(ct_out+5124)
	addi	a0,a0,%lo(ct_out+5124)
	call	ct_dump
	lw	ra,28(sp)
	lw	s0,24(sp)
	li	a5,11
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
	.word	1065353216
	.word	1073741824
	.word	1077936128
	.word	1082130432
	.word	0
	.word	1065353216
	.word	0
	.word	1065353216
	.word	-1082130432
	.word	-1073741824
	.word	-1069547520
	.word	-1065353216
	.word	1056964608
	.word	1048576000
	.word	1073741824
	.word	1090519040
	.type	d1, @object
	.size	d1, 64
d1:
	.word	1065353216
	.word	0
	.word	0
	.word	0
	.word	0
	.word	1065353216
	.word	0
	.word	0
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1073741824
	.word	-1082130432
	.word	1056964608
	.word	-1098907648
	.type	d2, @object
	.size	d2, 64
d2:
	.word	0
	.word	0
	.word	0
	.word	0
	.word	1092616192
	.word	1101004800
	.word	1106247680
	.word	1109393408
	.word	1056964608
	.word	-1090519040
	.word	1069547520
	.word	-1077936128
	.word	1120403456
	.word	1128792064
	.word	1133903872
	.word	1137180672
	.type	d3, @object
	.size	d3, 64
d3:
	.word	-1112434267
	.word	-1077721268
	.word	1114970351
	.word	-1097549285
	.word	-1071326700
	.word	1043431188
	.word	-1089728765
	.word	1016331150
	.word	1082261796
	.word	-1088871759
	.word	-1049699657
	.word	1080394365
	.word	1030043468
	.word	1086011924
	.word	1066473918
	.word	-1093586985
	.type	d4, @object
	.size	d4, 64
d4:
	.word	1046724949
	.word	1059905858
	.word	-1075575310
	.word	1081363705
	.word	-1115494253
	.word	-1096524266
	.word	1111718599
	.word	-1099449905
	.word	1031320992
	.word	1060148510
	.word	1052979813
	.word	-1044723581
	.word	1050679410
	.word	-1066928849
	.word	-1048922164
	.word	1047761028
	.type	d5, @object
	.size	d5, 64
d5:
	.word	-1105032852
	.word	-1039347127
	.word	1089792510
	.word	-1119165394
	.word	1054517267
	.word	1078795298
	.word	1113755256
	.word	1043363337
	.word	1046013679
	.word	-1135983025
	.word	1021711155
	.word	-1079851068
	.word	1025008797
	.word	1108781493
	.word	-1073929018
	.word	-1090228630
	.type	d6, @object
	.size	d6, 64
d6:
	.word	-1076064604
	.word	-1079820074
	.word	-1042076322
	.word	1083574517
	.word	1069049300
	.word	-1079555822
	.word	1043715818
	.word	1069653678
	.word	1064447884
	.word	-1117368379
	.word	-1062915926
	.word	-1076217596
	.word	1076104997
	.word	1011790687
	.word	1033240255
	.word	1101912935
	.type	d7, @object
	.size	d7, 64
d7:
	.word	1053928343
	.word	-1053492834
	.word	1055164664
	.word	-1110483273
	.word	-1079522630
	.word	-1062633355
	.word	-1080483231
	.word	-1051123818
	.word	1084723402
	.word	-1125187182
	.word	1065867822
	.word	1066768409
	.word	1093263311
	.word	1078771739
	.word	-1125255647
	.word	1061161592
	.type	d8, @object
	.size	d8, 64
d8:
	.word	1046873680
	.word	-1114236172
	.word	1075278153
	.word	-1108862061
	.word	1055433922
	.word	-1069450271
	.word	1072687984
	.word	1094698868
	.word	1062045513
	.word	1073256074
	.word	1088851113
	.word	-1050128449
	.word	1044673727
	.word	1110426873
	.word	-1083353050
	.word	1091958330
	.type	d9, @object
	.size	d9, 64
d9:
	.word	-1116672296
	.word	1050036091
	.word	-1063888596
	.word	1087358868
	.word	1082168183
	.word	-1057826035
	.word	1084574025
	.word	-1098918435
	.word	1036801245
	.word	1047123581
	.word	1090054364
	.word	1064908047
	.word	1078655163
	.word	-1051399644
	.word	1077496661
	.word	1072660138
	.type	d10, @object
	.size	d10, 64
d10:
	.word	-1093433677
	.word	1106252673
	.word	1042033123
	.word	-1089888288
	.word	-1040243339
	.word	1090878303
	.word	-1050644172
	.word	1017058208
	.word	-1035995237
	.word	1072392758
	.word	1091486394
	.word	1094446525
	.word	-1065906303
	.word	1072099804
	.word	-1069969540
	.word	1064873437
	.type	d11, @object
	.size	d11, 64
d11:
	.word	-1066366249
	.word	-1039596300
	.word	-1077195029
	.word	-1070113502
	.word	-1104185288
	.word	-1083276960
	.word	1038381652
	.word	1096867049
	.word	1017257743
	.word	-1079546526
	.word	1043661299
	.word	-1118952956
	.word	-1075318900
	.word	-1138001788
	.word	1032669966
	.word	-1114701645
	.type	d12, @object
	.size	d12, 64
d12:
	.word	2139095040
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	-2147483648
	.word	-2147483648
	.word	-2147483648
	.word	-2147483648
	.word	2143289344
	.word	1073741824
	.word	1077936128
	.word	1082130432
	.type	d13, @object
	.size	d13, 64
d13:
	.word	0
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	2139095041
	.word	1065353216
	.word	1065353216
	.type	d14, @object
	.size	d14, 64
d14:
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	-8388608
	.word	2139095040
	.word	1084227584
	.word	-1063256064
	.word	-2147483648
	.word	0
	.word	-2147483648
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.type	d15, @object
	.size	d15, 64
d15:
	.word	1621981420
	.word	1065353216
	.word	-525502228
	.word	1065353216
	.word	1065353216
	.word	1621981420
	.word	1065353216
	.word	-525502228
	.word	1077936128
	.word	-1069547520
	.word	813694976
	.word	1065353216
	.word	1065353217
	.word	-1082130432
	.word	864026624
	.word	864026624
	.type	d16, @object
	.size	d16, 64
d16:
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.word	-1082130432
	.word	1065353216
	.word	-1082130432
	.type	d17, @object
	.size	d17, 64
d17:
	.zero	64
	.type	d18, @object
	.size	d18, 64
d18:
	.word	2139095039
	.word	2139095039
	.word	1065353216
	.word	1065353216
	.word	478150656
	.word	478150656
	.word	478150656
	.word	478150656
	.word	8388608
	.word	1
	.word	1056964608
	.word	1056964608
	.word	-8388609
	.word	1065353216
	.word	1065353216
	.word	1065353216
	.type	d19, @object
	.size	d19, 64
d19:
	.word	1073741824
	.word	1073741824
	.word	0
	.word	0
	.word	478150656
	.word	478150656
	.word	478150656
	.word	478150656
	.word	1056964608
	.word	1056964608
	.word	8388608
	.word	4194304
	.word	1082130432
	.word	0
	.word	0
	.word	0
	.type	d20, @object
	.size	d20, 64
d20:
	.zero	64
	.type	d21, @object
	.size	d21, 64
d21:
	.word	-1095426151
	.word	1036528974
	.word	1030825197
	.word	1072561286
	.word	1054705045
	.word	1063169162
	.word	-1101718710
	.word	1069974584
	.word	-1099485721
	.word	-1099827253
	.word	1098603876
	.word	-1045680851
	.word	-1054704296
	.word	-1095960293
	.word	-1088583620
	.word	-1085251696
	.type	d22, @object
	.size	d22, 64
d22:
	.word	1058822356
	.word	-1104801525
	.word	-1059980042
	.word	-1111709659
	.word	-1074253706
	.word	1049213798
	.word	1037351468
	.word	-1127773381
	.word	-1096073245
	.word	1082904049
	.word	-1084242492
	.word	-1042494566
	.word	1060557750
	.word	1068299551
	.word	1076803243
	.word	1047247873
	.type	d23, @object
	.size	d23, 64
d23:
	.word	-1078211246
	.word	-1084214933
	.word	-1051410008
	.word	-1123543545
	.word	-1092406253
	.word	-1044469456
	.word	-1087062254
	.word	-1132175754
	.word	-1061869123
	.word	1044992558
	.word	1051145499
	.word	-1120065521
	.word	-1104150946
	.word	-1056544252
	.word	-1101544783
	.word	-1107412579
	.type	d24, @object
	.size	d24, 64
d24:
	.word	-1022414018
	.word	1073323401
	.word	1039866964
	.word	1071685817
	.word	-1062140699
	.word	-1063365883
	.word	-1092565933
	.word	1060710799
	.word	-1108172990
	.word	-1117527430
	.word	-1099385747
	.word	1043414220
	.word	-1071449691
	.word	1056505040
	.word	1036100785
	.word	1064882075
	.type	d25, @object
	.size	d25, 64
d25:
	.word	-1064878256
	.word	-1079472547
	.word	1072258691
	.word	1049378839
	.word	-1054341335
	.word	-1080326130
	.word	-1107079180
	.word	-1078792538
	.word	-1043692850
	.word	1048200184
	.word	1071296165
	.word	1057743446
	.word	1127150786
	.word	-1083125073
	.word	1052219582
	.word	1053015196
	.type	d26, @object
	.size	d26, 64
d26:
	.word	1055291861
	.word	-1074286624
	.word	1084117251
	.word	-1054225757
	.word	1049532198
	.word	1053679078
	.word	1067543808
	.word	-1081660115
	.word	1105388822
	.word	1092651528
	.word	-1063851656
	.word	-1039691499
	.word	1082329646
	.word	1063677766
	.word	1116658026
	.word	1100300623
	.type	d27, @object
	.size	d27, 64
d27:
	.word	1042217966
	.word	-1053521572
	.word	1039444880
	.word	1063936155
	.word	1011640197
	.word	1030254829
	.word	1054192014
	.word	1060756156
	.word	-1023423127
	.word	1018983228
	.word	1131292046
	.word	1072069343
	.word	1057496225
	.word	-1105029310
	.word	-1065318491
	.word	1097296440
	.type	d28, @object
	.size	d28, 64
d28:
	.word	-1100552096
	.word	-1043101391
	.word	-1060638229
	.word	-1099480602
	.word	-1128700646
	.word	1096305810
	.word	1020568452
	.word	1072756339
	.word	-1064723658
	.word	-1053102522
	.word	1109728377
	.word	-1090542274
	.word	-1083752700
	.word	-1096218898
	.word	1036027204
	.word	-1068097178
	.bss
	.align	4
	.type	ct_out, @object
	.size	ct_out, 5636
ct_out:
	.zero	5636
	.ident	"GCC: (14.2.0+19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
