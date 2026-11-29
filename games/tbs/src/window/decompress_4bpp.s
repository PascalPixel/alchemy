@ Decodes a move-to-front bitstream (r0) of 4-bit palette indices into bytes
@ (r1). The 16-entry MTF queue lives in r3 (positions 0..7) and r2 (8..15).
@
@ Why assembly:
@ push saves r5/r6 without lr, and rrx / conditional rrxs consume the shift
@ carry in the bit reader.
.syntax unified
.text
	.arm

.macro next_bit
	lsrs	ip, ip, #1
	ldreq	ip, [r0], #4
	rrxseq	ip, ip
.endm

@ Pull nibble pos (1..6) of r3 to the front (nibble 0) of r3 and emit it.
.macro take_low pos
	lsr	r4, r3, #((\pos + 1) * 4)
	orr	r4, r4, r3, lsl #(32 - \pos * 4)
	and	r6, r5, r3, lsr #(\pos * 4)
	orr	r3, r6, r4, ror #(28 - \pos * 4)
	b	.Lput
.endm

@ Pull nibble pos-8 (pos in 9..14) of r2 to the front of r3 via .Lpush_front.
.macro take_high pos
	and	r6, r5, r2, lsr #((\pos - 8) * 4)
	lsr	r4, r2, #((\pos - 7) * 4)
	orr	r4, r4, r2, lsl #(32 - (\pos - 8) * 4)
	ror	r4, r4, #(28 - (\pos - 8) * 4)
	b	.Lpush_front
.endm

	.global mnTileDecompress4bpp
mnTileDecompress4bpp:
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
	.set TileDecompress4bppCodeSize, . - mnTileDecompress4bpp
