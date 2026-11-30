@ The bit-command picture decoder, shared by the battle backgrounds
@ (background_decode.s) and the credits pictures (menu/credits_background_decode.s).
@ The cartridge holds a separate copy of it for each; each copy is an instance
@ of bit_decoder.
@
@ bit_decoder decodes the packed bitstream at r0 into 8bpp tiles at r1: 15 bands
@ of 8 columns of rows rows (8 pixels per row), band_bytes bytes per band,
@ adding the palette offset, the same in every byte, to each pixel. The offset
@ is the word offset, read from .Lpalette_offset, or with offset_in_r2 the
@ caller's r2, which leaves that word unread. The instance begins at its push,
@ so the caller places the entry label before it. Its caller copies it into a
@ heap block and calls it there, so the opening loop relocates the command
@ table indexed by the dispatcher's computed ldr pc.

@ Decodes four pixels (four dispatches through dispatch) into one word of
@ tiles, adds the offset (sl) and stores it, stepping r1 by stride.
.macro decode_word dispatch, stride
	bl	\dispatch
	lsr	r6, r5, #25
	bl	\dispatch
	orr	r6, r6, r5, lsr #17
	bl	\dispatch
	orr	r6, r6, r5, lsr #9
	bl	\dispatch
	orr	r6, r6, r5, lsr #1
	add	r6, r6, sl
	str	r6, [r1], #\stride
.endm

@ Ends a handler: drops bits from the count in r2, refilling the bit buffer
@ (r3) with the stream's next halfword when it runs out, and returns.
.macro bit_refill bits
	subs	r2, r2, #\bits
	movpl	pc, lr
	ldrh	ip, [r0], #2
	add	r2, r2, #16
	orr	r3, r3, ip, lsl r2
	mov	pc, lr
.endm

@ A 4-bit command: adds or subtracts (op) 1, or 2 when bit 3 is set, to the
@ pixel held in the top 7 bits of r5.
.macro short_delta op
	and	ip, r3, #0x8
	lsrs	r3, r3, #4
	add	ip, ip, #8
	\op	r5, r5, ip, lsl #22
	bit_refill 4
.endm

@ A 6-bit command: adds or subtracts (op) 3 plus bits 3..5 (3..10) to the pixel.
.macro long_delta op
	and	ip, fp, r3, lsr #3
	lsr	r3, r3, #6
	add	ip, ip, #3
	\op	r5, r5, ip, lsl #25
	bit_refill 6
.endm

.macro bit_decoder rows, band_bytes, offset, offset_in_r2=0
	push	{r5, r6, r7, r8, r9, sl, fp, lr}
.if \offset_in_r2
	mov	sl, r2
.endif
	ldr	r2, .Lhandlers_addr_\@
	adr	r3, .Ldispatch_handlers_\@
	sub	r2, r3, r2
	adr	r4, .Ldispatch_table_\@
	mov	r5, #8
.Lrelocate_\@:
	ldr	r6, [r3], #4
	add	r6, r6, r2
	str	r6, [r4], #4
	subs	r5, r5, #1
	bne	.Lrelocate_\@
	mov	fp, #0x7
	ldrh	r3, [r0], #2
	mov	r2, #0
	mov	r5, #0
	mov	r9, #15
.if \offset_in_r2 == 0
	ldr	sl, .Lpalette_offset_\@
.endif
.Lband_\@:
	mov	r8, #8
.Lcolumn_\@:
	mov	r7, #\rows
.Lrow_\@:
	decode_word .Ldispatch_bit_command_\@, 4
	decode_word .Ldispatch_bit_command_\@, 60
	subs	r7, r7, #1
	bne	.Lrow_\@
	sub	r1, r1, #\band_bytes
	add	r1, r1, #8
	subs	r8, r8, #1
	bne	.Lcolumn_\@
	sub	r1, r1, #64
	add	r1, r1, #\band_bytes
	subs	r9, r9, #1
	bne	.Lband_\@
	pop	{r5, r6, r7, r8, r9, sl, fp, lr}
	bx	lr

	.balign 4
.Lpalette_offset_\@:
	.4byte	\offset
.Lhandlers_addr_\@:
	.4byte	.Ldispatch_handlers_\@

.Ldispatch_bit_command_\@:
	and	ip, r3, #0x7
	ldr	pc, [pc, ip, lsl #2]
	nop
@ Branch targets filled in at runtime in the RAM copy.
.Ldispatch_table_\@:
	.space	32, 0
.Ldispatch_handlers_\@:
	.4byte	.Lrepeat_pixel_\@, .Ladd_short_delta_\@
	.4byte	.Ladd_signed_delta_\@, .Ladd_long_delta_\@
	.4byte	.Lrepeat_pixel_\@, .Lsub_short_delta_\@
	.4byte	.Lset_pixel_\@, .Lsub_long_delta_\@

@ The handlers, each named for its command. A 2-bit command keeps the pixel.
.Lrepeat_pixel_\@:
	lsr	r3, r3, #2
	bit_refill 2

.Ladd_short_delta_\@:
	short_delta add

.Lsub_short_delta_\@:
	short_delta sub

.Ladd_long_delta_\@:
	long_delta add

.Lsub_long_delta_\@:
	long_delta sub

@ An 8-bit command: adds 11 plus bits 4..7 (11..26), negated when bit 3 is set.
.Ladd_signed_delta_\@:
	mov	ip, #0xf
	ands	ip, ip, r3, lsr #4
	add	ip, ip, #11
	rsbcs	ip, ip, #0
	add	r5, r5, ip, lsl #25
	lsr	r3, r3, #8
	bit_refill 8

@ A 10-bit command: sets the pixel to bits 3..9.
.Lset_pixel_\@:
	ror	r5, r3, #10
	and	r5, r5, #0xfe000000
	lsr	r3, r3, #10
	bit_refill 10
.endm
