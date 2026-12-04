@ Expands a grid of 8bpp bytes (low nibbles) into 4bpp 8x8 tiles, shared by
@ expand_masked.s (mnTileExpandMaskedCode, preserving destination pixels where
@ the source nibble is zero) and expand_opaque.s (mnTileExpandOpaqueCode,
@ overwriting every pixel).
@
@ Why assembly:
@ Line 12, push {r5, r6, r7, r8, r9, sl}: GCC 2.95.2 always pushes lr with saved
@ registers. Its Thumb entry is arm_entry's bx pc (stub.inc).

.macro tile_expand name:req, size_name:req, masked=0
	arm_entry \name
	push	{r5, r6, r7, r8, r9, sl}
	adr	sl, .Lmasks\@
	ldm	sl, {r4, r6, r7}
.Lline\@:
	add	sl, r0, r2, lsl #3
.Ltile\@:
	add	r9, r1, #32
.Lrow\@:
	ldm	r0, {r5, ip}
	orr	r5, r5, r5, lsr #4
	and	r5, r5, r4
	orr	r5, r5, r5, lsr #8
	and	r5, r5, r6
	orr	ip, ip, ip, lsr #4
	and	ip, ip, r4
	orr	ip, ip, ip, lsr #8
	orr	ip, r5, ip, lsl #16
.if \masked
	orr	r5, ip, ip, lsr #1
	orr	r5, r5, r5, lsr #2
	and	r5, r5, r7
	rsbs	r5, r5, r5, lsl #4
	mvns	r8, r5
	ldrne	r8, [r1]
	bicne	r8, r8, r5
	orrne	ip, ip, r8
.endif
	str	ip, [r1], #4
	add	r0, r0, r2, lsl #3
	cmp	r1, r9
	bne	.Lrow\@
	sub	r0, r0, r2, lsl #6
	add	r0, r0, #8
	cmp	r0, sl
	bne	.Ltile\@
	add	r0, r0, r2, lsl #6
	sub	r0, r0, r2, lsl #3
	subs	r3, r3, #1
	bne	.Lline\@
	pop	{r5, r6, r7, r8, r9, sl}
	bx	lr
@ The function's constants, which it reads beside its code.
.Lmasks\@:
	.4byte	0x00ff00ff
	.4byte	0x0000ffff
	.4byte	0x11111111
	.global \size_name
	.set \size_name, . - \name
.endm
