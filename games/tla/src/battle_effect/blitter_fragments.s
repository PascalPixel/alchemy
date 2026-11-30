@ The pieces btEffectBuildBlitter (battle_effect_blitter.c) builds canvas blitters
@ from.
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
@ Why BattleEffectCopyReverse to BattleEffectAdditiveReverse are assembly:
@ Not shown to be assembly; C still to be written. May prove it: each falls into the next, the
@ last into BattleEffectMask.
@ Why BattleEffectMask is assembly:
@ Not shown to be assembly; C still to be written.
.syntax unified
.text
	.arm

.macro copy_pixel step
	ldrb	r5, [r1], #\step
	strb	r5, [r9], #1
.endm

.macro copy8_pixels step
	.rept	8
	copy_pixel \step
	.endr
.endm

.macro transparent_pixel step
	ldrb	r5, [r1], #\step
	cmp	r5, #0
	strbne	r5, [r9]
	add	r9, r9, #1
.endm

.macro transparent8_pixels step
	.set	.Loffset, 0
	.rept	8
	ldrb	r5, [r1], #\step
	cmp	r5, #0
	strbne	r5, [r9, #.Loffset]
	.set	.Loffset, .Loffset + 1
	.endr
	add	r9, r9, #8
.endm

.macro max_pixel step
	ldrb	r5, [r1], #\step
	ldrb	r8, [r9], #1
	cmp	r5, r8
	strbgt	r5, [r9, #-1]
.endm

.macro max4_pixels step
	ldrb	r5, [r1], #\step
	ldr	r8, [r9], #4
	and	sl, r8, #0xff
	cmp	r5, sl
	strbgt	r5, [r9, #-4]
	ldrb	r5, [r1], #\step
	and	sl, r8, #0xff00
	cmp	r5, sl, lsr #8
	strbgt	r5, [r9, #-3]
	ldrb	r5, [r1], #\step
	and	sl, r8, #0xff0000
	cmp	r5, sl, lsr #16
	strbgt	r5, [r9, #-2]
	ldrb	r5, [r1], #\step
	cmp	r5, r8, lsr #24
	strbgt	r5, [r9, #-1]
.endm

.macro additive_pixel step
	ldrb	r5, [r1], #\step
	ldrb	r8, [r9], #1
	add	r5, r5, r8
	cmp	r5, #63
	movcs	r5, #63
	strb	r5, [r9, #-1]
.endm

	.global BattleEffectCopyReverse
BattleEffectCopyReverse:
	copy_pixel -1

	.global BattleEffectCopyForward
BattleEffectCopyForward:
	copy_pixel 1

	.global BattleEffectCopy8Forward
BattleEffectCopy8Forward:
	copy8_pixels 1

	.global BattleEffectCopy8Reverse
BattleEffectCopy8Reverse:
	copy8_pixels -1

	.global BattleEffectTransparentForward
BattleEffectTransparentForward:
	transparent_pixel 1

	.global BattleEffectTransparentReverse
BattleEffectTransparentReverse:
	transparent_pixel -1

	.global BattleEffectTransparent8Forward
BattleEffectTransparent8Forward:
	transparent8_pixels 1

	.global BattleEffectTransparent8Reverse
BattleEffectTransparent8Reverse:
	transparent8_pixels -1

	.global BattleEffectMaxForward
BattleEffectMaxForward:
	max_pixel 1

	.global BattleEffectMaxReverse
BattleEffectMaxReverse:
	max_pixel -1

	.global BattleEffectMax4Forward
BattleEffectMax4Forward:
	max4_pixels 1

	.global BattleEffectMax4Reverse
BattleEffectMax4Reverse:
	max4_pixels -1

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
