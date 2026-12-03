@ The sine and cosine, in Thumb in ROM (`slSin`, `slCos`), and their quarter-turn table.
@ Why slSin is assembly:
@ Line 42, adr r3, TrigSineTable (add r3, pc, #12): alchemy-gcc and old_agbcc print no Thumb adr.
@ .L_sin_on_axis is part of it.
@ Why slCos is assembly:
@ Line 27, adds r0, r0, r1, its last instruction, falls into slSin: alchemy-gcc and old_agbcc end a
@ function with a return, a noreturn one too.
.syntax unified
.text
	.thumb
.L_sin_on_axis:
	lsrs	r2, r0, #14
	movs	r0, #1
	ands	r0, r2
	lsls	r0, r0, #16
	lsrs	r2, r2, #2
	bcc.n	.L_helper_return
	negs	r0, r0
.L_helper_return:
	bx	lr

	.global slCos
	.thumb_func
slCos:
	movs	r1, #64
	lsls	r1, r1, #8
	adds	r0, r0, r1
	.global slSin
	.thumb_func
slSin:
	adds	r0, #32
	lsls	r1, r0, #18
	lsrs	r1, r1, #24
	beq.n	.L_sin_on_axis
	lsrs	r2, r0, #15
	bcc.n	.L_index
	movs	r3, #128
	lsls	r3, r3, #1
	subs	r1, r3, r1
.L_index:
	lsls	r1, r1, #1
	adr	r3, TrigSineTable
	ldrh	r0, [r3, r1]
	lsrs	r2, r2, #1
	bcc.n	.L_return
	negs	r0, r0
	bx	lr
.L_return:
	bx	lr

	.balign 4
TrigSineTable:
	.hword	0, 402, 804, 1206, 1608, 2010, 2412, 2814
	.hword	3216, 3617, 4019, 4420, 4821, 5222, 5623, 6023
	.hword	6424, 6824, 7224, 7623, 8022, 8421, 8820, 9218
	.hword	9616, 10014, 10411, 10808, 11204, 11600, 11996, 12391
	.hword	12785, 13180, 13573, 13966, 14359, 14751, 15143, 15534
	.hword	15924, 16314, 16703, 17091, 17479, 17867, 18253, 18639
	.hword	19024, 19409, 19792, 20175, 20557, 20939, 21320, 21699
	.hword	22078, 22457, 22834, 23210, 23586, 23961, 24335, 24708
	.hword	25080, 25451, 25821, 26190, 26558, 26925, 27291, 27656
	.hword	28020, 28383, 28745, 29106, 29466, 29824, 30182, 30538
	.hword	30893, 31248, 31600, 31952, 32303, 32652, 33000, 33347
	.hword	33692, 34037, 34380, 34721, 35062, 35401, 35738, 36075
	.hword	36410, 36744, 37076, 37407, 37736, 38064, 38391, 38716
	.hword	39040, 39362, 39683, 40002, 40320, 40636, 40951, 41264
	.hword	41576, 41886, 42194, 42501, 42806, 43110, 43412, 43713
	.hword	44011, 44308, 44604, 44898, 45190, 45480, 45769, 46056
	.hword	46341, 46624, 46906, 47186, 47464, 47741, 48015, 48288
	.hword	48559, 48828, 49095, 49361, 49624, 49886, 50146, 50404
	.hword	50660, 50914, 51166, 51417, 51665, 51911, 52156, 52398
	.hword	52639, 52878, 53114, 53349, 53581, 53812, 54040, 54267
	.hword	54491, 54714, 54934, 55152, 55368, 55582, 55794, 56004
	.hword	56212, 56418, 56621, 56823, 57022, 57219, 57414, 57607
	.hword	57798, 57986, 58172, 58356, 58538, 58718, 58896, 59071
	.hword	59244, 59415, 59583, 59750, 59914, 60075, 60235, 60392
	.hword	60547, 60700, 60851, 60999, 61145, 61288, 61429, 61568
	.hword	61705, 61839, 61971, 62101, 62228, 62353, 62476, 62596
	.hword	62714, 62830, 62943, 63054, 63162, 63268, 63372, 63473
	.hword	63572, 63668, 63763, 63854, 63944, 64031, 64115, 64197
	.hword	64277, 64354, 64429, 64501, 64571, 64639, 64704, 64766
	.hword	64827, 64884, 64940, 64993, 65043, 65091, 65137, 65180
	.hword	65220, 65259, 65294, 65328, 65358, 65387, 65413, 65436
	.hword	65457, 65476, 65492, 65505, 65516, 65525, 65531, 65535
