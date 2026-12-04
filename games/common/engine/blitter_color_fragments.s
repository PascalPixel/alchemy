@ The colour fragments btEffectBuildBlitter (battle_effect_blitter.c) builds
@ canvas blitters from, as it does the others in blitter_fragments.s: each adds
@ four picture pixels to a canvas word at once, forward or reverse, and caps
@ each byte that reaches the cap mask's bit at the brightest canvas level. None
@ of this code runs where it is.
@
@ Why assembly:
@ They are fragments with no entry or exit, copied word by word into a blitter, and work
@ on the registers blitter_template.s sets up: r1 the picture, r9 the canvas, sl the cap mask,
@ r5 the picture pixel and r8 the canvas pixel. Their C matched only with each of those
@ registers pinned for the whole file and every function naked.
	.text
	.arm

	.balign	4
@ A byte whose sum reaches 64 has that bit taken off and becomes 63: 0x40 -
@ 0x40 / 64 is 0x3f, ORed over what is left of it.
	.global	BattleEffectColorForward
	.type	BattleEffectColorForward, %function
BattleEffectColorForward:
	ldr	r8, [r9, #0]
	ldrb	r5, [r1], #1
	add	r8, r8, r5
	ldrb	r5, [r1], #1
	add	r8, r8, r5, asl #8
	ldrb	r5, [r1], #1
	add	r8, r8, r5, asl #16
	ldrb	r5, [r1], #1
	add	r8, r8, r5, asl #24
	and	r5, r8, sl
	bic	r8, r8, sl
	sub	r5, r5, r5, lsr #6
	orr	r8, r8, r5
	str	r8, [r9], #4

	.balign	4
	.global	BattleEffectColorReverse
	.type	BattleEffectColorReverse, %function
BattleEffectColorReverse:
	ldr	r8, [r9, #0]
	ldrb	r5, [r1], #-1
	add	r8, r8, r5
	ldrb	r5, [r1], #-1
	add	r8, r8, r5, asl #8
	ldrb	r5, [r1], #-1
	add	r8, r8, r5, asl #16
	ldrb	r5, [r1], #-1
	add	r8, r8, r5, asl #24
	and	r5, r8, sl
	bic	r8, r8, sl
	sub	r5, r5, r5, lsr #6
	orr	r8, r8, r5
	str	r8, [r9], #4
