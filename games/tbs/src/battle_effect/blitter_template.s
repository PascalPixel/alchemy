@ The template btEffectBuildBlitter (battle_effect_blitter.c) walks word by word
@ to write a canvas blitter into a heap block: each word it rewrites is marked,
@ and battle_effect_blitter.c describes its blocks. None of this code runs where
@ it is.
@
@ Why assembly:
@ btEffectBuildBlitter copies and patches these ARM instruction words at
@ runtime, and r11 (fp) is used as an ordinary column-wrap counter
@ (rsb fp, ip, #16; mov lr, fp), not a frame pointer.
.syntax unified
.text
	.arm

@ Patched branch placeholder (zero displacement; target filled in by btEffectBuildBlitter).
.macro branch_slot cond
	b\cond	. + 8
.endm

@ 4-word placeholder skipped by btEffectBuildBlitter when splicing a pixel fragment.
.macro pixel_fragment_slot
	ldrb	r5, [r1], #-1
	ldrb	r5, [r1], #1
	cmp	r5, #0
	strb	r5, [r9], #1
.endm

	.global BlitterTemplate
BlitterTemplate:
	@ Block 1: entry code (see battle_effect_blitter.c)
	push	{r5, r6, r7, r8, r9, sl, fp, lr}
	add	r4, sp, #32
	ldm	r4, {r4, r5}
	add	r6, r1, r4		@ [3] slot: written when mirrored across only
	sub	r1, r6, #1		@ [4] slot: written when mirrored across only
	lsl	r6, r4, #1		@ [5] slot: written when mirrored across only
	sub	r6, r5, #1		@ [6] slot: written when mirrored down only
	mla	r1, r6, r4, r1		@ [7] slot: written when mirrored down only
	rsb	r6, r4, #0		@ [8] slot: written when mirrored down only
	lsl	r6, r6, #1		@ [9] slot: written when mirrored down only
	mla	r1, r4, r5, r1		@ [10] slot: written when mirrored both ways
	sub	r1, r1, #1		@ [11] slot: written when mirrored both ways
	mov	r6, #0			@ [12] slot: written when mirrored both ways
	mov	r6, #0			@ [13] slot: written when not mirrored
	@ Block 2: vertical clip (see battle_effect_blitter.c)
	rsbs	ip, r3, #0		@ [14] slot: vertical clip only
	addpl	r5, r5, r3		@ [15] slot: vertical clip only
	mlapl	r1, r3, r4, r1		@ [16] slot: vertical clip, mirrored down
	mlapl	r1, ip, r4, r1		@ [17] slot: vertical clip, not mirrored down
	movpl	r3, #0			@ [18] slot: vertical clip only
	add	ip, r3, r5		@ [19] slot: vertical clip only
	cmp	ip, #0			@ [20] slot: vertical clip; patched: + cell height
	rsbgt	r5, r3, #0		@ [21] slot: vertical clip; patched: + cell height
	@ Block 3: columns (see battle_effect_blitter.c)
	cmp	r5, #0
	branch_slot le			@ [23] patched: branch to the exit when no rows remain
	and	r2, r2, #0		@ [24] slot: unclipped only; patched: + width mask
	rsbs	ip, r2, #0		@ [25] slot: horizontal clip only
	addpl	r4, r4, r2		@ [26] slot: horizontal clip only
	addpl	r6, r6, r2		@ [27] slot: horizontal clip, mirrored across
	addpl	r1, r1, r2		@ [28] slot: horizontal clip, mirrored across
	subpl	r6, r6, r2		@ [29] slot: horizontal clip, not mirrored
	subpl	r1, r1, r2		@ [30] slot: horizontal clip, not mirrored
	movpl	r2, #0			@ [31] slot: horizontal clip only
	add	ip, r2, r4		@ [32] slot: horizontal clip only
	subs	ip, ip, #0		@ [33] slot: horizontal clip; patched: + width bit operand
	subgt	r6, r6, ip		@ [34] slot: horizontal clip, mirrored across
	addgt	r6, r6, ip		@ [35] slot: horizontal clip, not mirrored
	rsbgt	r4, r2, #0		@ [36] slot: horizontal clip; patched: + width bit operand
	cmp	r4, #0
	branch_slot le			@ [38] patched: branch to the exit when no columns remain
	ands	r7, r2, #0x7
	beq	.Lrow_setup
	rsb	r7, r7, #8
	subs	r4, r4, r7
	addlt	r7, r4, r7
	movlt	r4, #0
.Lrow_setup:
	lsr	ip, r2, #3
	rsb	fp, ip, #16		@ [46] slot: unclipped only
	and	r2, r2, #0x7
	add	r2, r2, ip, lsl #6
	add	r0, r0, r2
	lsl	r3, r3, #3
	add	r2, r3, r5, lsl #3
	@ Block 4: row loop (see battle_effect_blitter.c)
	and	ip, r3, #0x38
	and	lr, r3, #0, 26		@ [53] patched: + rows per cell, less one
	orr	ip, ip, lr		@ [54] patched: + width shift
	add	r9, r0, ip
	mov	lr, fp			@ [56] slot: unclipped only
	cmp	r7, #0
	branch_slot eq			@ [58] patched: branch past an empty run
	sub	ip, r1, r7		@ [59] slot: mirrored across
	add	ip, r1, r7		@ [60] slot: not mirrored
	pixel_fragment_slot		@ [61..64] slot: replaced by the mode's one-pixel fragment
	cmp	r1, ip
	branch_slot ne			@ [66] patched: branch back to the partial run
	add	r9, r9, #56
	subs	lr, lr, #1		@ [68] slot: unclipped only
	subeq	r9, r9, #1024		@ [69] slot: unclipped only
	lsrs	ip, r4, #3
	branch_slot eq			@ [71] patched: branch past an empty run
	pixel_fragment_slot		@ [72..75] slot: replaced by the mode's 8-pixel fragment
	add	r9, r9, #56
	subs	lr, lr, #1		@ [77] slot: unclipped only
	subeq	r9, r9, #1024		@ [78] slot: unclipped only
	subs	ip, ip, #1
	branch_slot ne			@ [80] patched: branch back to the full-cell loop
	ands	ip, r4, #0x7
	branch_slot eq			@ [82] patched: branch past an empty run
	sub	ip, r1, ip		@ [83] slot: mirrored across
	add	ip, r1, ip		@ [84] slot: not mirrored
	pixel_fragment_slot		@ [85..88] slot: replaced by the mode's one-pixel fragment
	cmp	r1, ip
	branch_slot ne			@ [90] patched: branch back to the partial run
	add	r1, r1, r6
	add	r3, r3, #8
	cmp	r3, r2
	branch_slot ne			@ [94] patched: branch back to the row loop
	@ Block 5: exit (see battle_effect_blitter.c)
	pop	{r5, r6, r7, r8, r9, sl, fp, lr}
	bx	lr
