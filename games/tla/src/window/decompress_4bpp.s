@ Why assembly: push saves r5/r6 without lr, and rrx / conditional rrxs consume
@ the shift carry in the bit reader (rrxseq ip, ip after each lsrs ip, ip, #1).
@ Its Thumb entry's bx pc switches to the ARM code that follows, a mode
@ switch inside a function; the halfword after bx pc is never run.
.syntax unified
	.include "games/tla/src/system/stub.inc"

.macro next_bit
	lsrs	ip, ip, #1
	ldreq	ip, [r0], #4
	rrxseq	ip, ip
.endm

@ Move nibble `idx` (1..6) from the low half of the MTF queue (r3) to the front.
.macro take_low idx
	lsr	r4, r3, #(\idx * 4 + 4)
	orr	r4, r4, r3, lsl #(32 - \idx * 4)
	and	r6, r5, r3, lsr #(\idx * 4)
	orr	r3, r6, r4, ror #(28 - \idx * 4)
	b	.Lput
.endm

@ Move nibble `idx` (9..14) from the high half of the MTF queue (r2) to r6 and
@ rotate the remaining nibbles into r4 for .Lpush_front.
.macro take_high idx
	and	r6, r5, r2, lsr #((\idx - 8) * 4)
	lsr	r4, r2, #((\idx - 8) * 4 + 4)
	orr	r4, r4, r2, lsl #(32 - (\idx - 8) * 4)
	ror	r4, r4, #(28 - (\idx - 8) * 4)
	b	.Lpush_front
.endm

	arm_entry mnTileDecompress4bppCode
	push	{r5, r6}
	adr	r5, .Lmtf_init
	ldm	r5, {r2, r3}
	mov	r5, #0xf
	mov	ip, #1
	ands	r6, r0, #3
	beq	.Lloop
	rsbs	r6, ip, r6, lsl #3
	bic	r0, r0, #3
	ldr	ip, [r0], #4
	rrx	ip, ip
	lsr	ip, ip, r6
	b	.Lloop

@ Initial move-to-front queue of the 16 4bpp colours, read beside the code.
.Lmtf_init:
	.4byte	0xfedcba98
	.4byte	0x76543210

.Lpush_front:
	orr	r2, r4, r3, lsr #28
	orr	r3, r6, r3, lsl #4
.Lfront:
	and	r6, r3, r5
.Lput:
	strb	r6, [r1], #1
	lsrs	ip, ip, #1
	bcs	.Lcode
	strb	r6, [r1], #1
.Lloop:
	lsrs	ip, ip, #1
	bcc	.Lfront
.Lcode:
	ldreq	ip, [r0], #4
	rrxseq	ip, ip
	bcc	.Lfront
	next_bit
	bcc	.Lcode_1_3
	next_bit
	bcc	.Lcode_4_5
	next_bit
	bcs	.Lcode_7_up
	take_low 6
.Lcode_7_up:
	next_bit
	bcs	.Lcode_9_up
	next_bit
	bcs	.Ltake_8
	ror	r3, r3, #28
	and	r6, r5, r3
	b	.Lput
.Ltake_8:
	and	r6, r5, r2
	bic	r4, r2, #0xf
	b	.Lpush_front
.Lcode_9_up:
	next_bit
	bcs	.Lcode_10_up
	take_high 9
.Lcode_10_up:
	next_bit
	bcs	.Lcode_12_up
	next_bit
	bcs	.Ltake_11
	take_high 10
.Ltake_11:
	take_high 11
.Lcode_12_up:
	next_bit
	bcs	.Lcode_13_up
	take_high 12
.Lcode_13_up:
	next_bit
	bcs	.Lcode_15_end
	next_bit
	bcs	.Ltake_14
	take_high 13
.Ltake_14:
	take_high 14
.Lcode_15_end:
	next_bit
	bcs	.Ldone
	and	r6, r5, r2, lsr #28
	lsl	r4, r2, #4
	b	.Lpush_front
.Lcode_4_5:
	next_bit
	bcc	.Ltake_4
	take_low 5
.Ltake_4:
	take_low 4
.Lcode_1_3:
	next_bit
	bcc	.Ltake_1
	next_bit
	bcs	.Ltake_3
	take_low 2
.Ltake_3:
	take_low 3
.Ltake_1:
	take_low 1
.Ldone:
	pop	{r5, r6}
	bx	lr
	.global TileDecompress4bppCodeSize
	.set TileDecompress4bppCodeSize, . - mnTileDecompress4bppCode
