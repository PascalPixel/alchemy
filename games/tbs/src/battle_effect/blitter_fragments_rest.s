@ The pieces btEffectBuildBlitter (battle_effect_blitter.c) builds canvas blitters
@ from that are still assembly, after the first ones in blitter_fragments.c.
@ None of this code runs where it is: the builder copies its words into a
@ heap block, one function per canvas size, mirroring, clip and mode.
@
@ Each pixel fragment combines picture pixels, read through r1, into the
@ canvas, written through r9: Copy writes them, Transparent skips zeros, Max
@ keeps the brighter of the two, Additive adds them a pixel at a time, capped
@ at 63. Forward fragments read the picture left to right and Reverse ones
@ right to left; canvas rows stay in tile order. The 8 variants do eight
@ pixels a pass. For whole cells the additive mode uses the colour fragments
@ (blitter_color_fragments.s), which add four pixels a word at a time:
@ BattleEffectMask puts 0x40 in every byte of sl, and a byte that reaches it
@ becomes 63. BlitterTemplate (blitter_template.s) is the template the builder
@ walks.
@
@ Why BattleEffectAdditiveForward to BattleEffectAdditiveReverse are assembly:
@ Not shown to be assembly; C still to be written. May prove it: each falls into the next, the
@ last into BattleEffectMask.
@ Why BattleEffectMask is assembly:
@ Not shown to be assembly; C still to be written.
.syntax unified
.text
	.arm

.macro additive_pixel step
	ldrb	r5, [r1], #\step
	ldrb	r8, [r9], #1
	add	r5, r5, r8
	cmp	r5, #63
	movcs	r5, #63
	strb	r5, [r9, #-1]
.endm

	.global BattleEffectAdditiveForward
BattleEffectAdditiveForward:
	additive_pixel 1

	.global BattleEffectAdditiveReverse
BattleEffectAdditiveReverse:
	additive_pixel -1

	.global BattleEffectMask
BattleEffectMask:
	mov	sl, #0x40
	orr	sl, sl, sl, lsl #8
	orr	sl, sl, sl, lsl #16
