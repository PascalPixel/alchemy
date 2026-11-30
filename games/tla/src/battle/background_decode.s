@ Decodes a battle background's packed bitstream (r0) into 8bpp tiles (r1):
@ 15 bands of 8 columns of 32 rows (8 pixels per row), biasing every pixel by
@ 0x60. btLoadBattleBackground (battle_background.c) copies this block into a
@ heap slot and calls it there, so the opening loop relocates the command table
@ indexed by the dispatcher's computed ldr pc.
@
@ Why btModelDecodeCode is assembly:
@ its Thumb entry's bx pc switches to the ARM code that follows, a mode switch
@ inside a function; the halfword after bx pc is never run.
@ Its dispatcher (.Ldispatch_bit_command) is a two-instruction fragment with
@ no entry code and no return of its own: and ip, r3, #0x7 /
@ ldr pc, [pc, ip, lsl #2] jumps unconditionally, with no bounds test, where
@ the compiler's casesi always emits cmp, ldrls pc and a default branch; the
@ table it indexes starts right after the nop. It enters seven internal
@ handlers that share live r0/r2/r3 bitstream state, update unsaved r5, and
@ use r11/fp as the bitmask 0x7 rather than a frame pointer; the opening loop
@ rewrites the jump table in place for the RAM copy's address.
.syntax unified
	.include "games/tla/src/system/stub.inc"

.macro decode_word stride
	bl	.Ldispatch_bit_command
	lsr	r6, r5, #25
	bl	.Ldispatch_bit_command
	orr	r6, r6, r5, lsr #17
	bl	.Ldispatch_bit_command
	orr	r6, r6, r5, lsr #9
	bl	.Ldispatch_bit_command
	orr	r6, r6, r5, lsr #1
	add	r6, r6, sl
	str	r6, [r1], #\stride
.endm

.macro bit_refill bits
	subs	r2, r2, #\bits
	movpl	pc, lr
	ldrh	ip, [r0], #2
	add	r2, r2, #16
	orr	r3, r3, ip, lsl r2
	mov	pc, lr
.endm

.macro short_delta op
	and	ip, r3, #0x8
	lsrs	r3, r3, #4
	add	ip, ip, #8
	\op	r5, r5, ip, lsl #22
	bit_refill 4
.endm

.macro long_delta op
	and	ip, fp, r3, lsr #3
	lsr	r3, r3, #6
	add	ip, ip, #3
	\op	r5, r5, ip, lsl #25
	bit_refill 6
.endm

	arm_entry btModelDecodeCode
	push	{r5, r6, r7, r8, r9, sl, fp, lr}
	ldr	r2, .Lhandlers_addr
	adr	r3, .Ldispatch_handlers
	sub	r2, r3, r2
	adr	r4, .Ldispatch_table
	mov	r5, #8
.Lrelocate:
	ldr	r6, [r3], #4
	add	r6, r6, r2
	str	r6, [r4], #4
	subs	r5, r5, #1
	bne	.Lrelocate
	mov	fp, #0x7
	ldrh	r3, [r0], #2
	mov	r2, #0
	mov	r5, #0
	mov	r9, #15
	ldr	sl, .Lpalette_offset
.Lband:
	mov	r8, #8
.Lcolumn:
	mov	r7, #32
.Lrow:
	decode_word 4
	decode_word 60
	subs	r7, r7, #1
	bne	.Lrow
	sub	r1, r1, #0x800
	add	r1, r1, #8
	subs	r8, r8, #1
	bne	.Lcolumn
	sub	r1, r1, #64
	add	r1, r1, #0x800
	subs	r9, r9, #1
	bne	.Lband
	pop	{r5, r6, r7, r8, r9, sl, fp, lr}
	bx	lr

	.balign 4
.Lpalette_offset:
	.4byte	0x60606060
.Lhandlers_addr:
	.4byte	.Ldispatch_handlers

.Ldispatch_bit_command:
	and	ip, r3, #0x7
	ldr	pc, [pc, ip, lsl #2]
	nop
@ Branch targets filled in at runtime in the RAM copy.
.Ldispatch_table:
	.space	32, 0
.Ldispatch_handlers:
	.4byte	.Lrepeat_pixel, .Ladd_short_delta, .Ladd_signed_delta, .Ladd_long_delta
	.4byte	.Lrepeat_pixel, .Lsub_short_delta, .Lset_pixel, .Lsub_long_delta

.Lrepeat_pixel:
	lsr	r3, r3, #2
	bit_refill 2

.Ladd_short_delta:
	short_delta add

.Lsub_short_delta:
	short_delta sub

.Ladd_long_delta:
	long_delta add

.Lsub_long_delta:
	long_delta sub

.Ladd_signed_delta:
	mov	ip, #0xf
	ands	ip, ip, r3, lsr #4
	add	ip, ip, #11
	rsbcs	ip, ip, #0
	add	r5, r5, ip, lsl #25
	lsr	r3, r3, #8
	bit_refill 8

.Lset_pixel:
	ror	r5, r3, #10
	and	r5, r5, #0xfe000000
	lsr	r3, r3, #10
	bit_refill 10

	.global btModelDecodeEnd
btModelDecodeEnd:
