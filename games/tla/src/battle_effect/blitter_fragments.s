@ The pieces btEffectBuildBlitter (battle_effect_blitter.c) builds canvas
@ blitters from. None of this code runs where it is: the builder copies its
@ words into a heap block, one function per canvas size, mirroring, clip and
@ mode, after the template's entry code (blitter_template.s) has set up the
@ picture and canvas pointers. So each fragment is a function with no entry or
@ exit of its own, working on the blitter's registers.
@
@ Each pixel fragment combines picture pixels into the canvas: Copy writes
@ them, Transparent skips zeros, Max keeps the brighter of the two, Additive
@ adds them a pixel at a time, capped at the brightest canvas level. Forward
@ fragments read the picture left to right and Reverse ones right to left;
@ canvas rows stay in tile order. The 8 variants do eight pixels a pass. For
@ whole cells the additive mode uses the colour fragments
@ (blitter_color_fragments.s), which add four pixels a word at a time, capped
@ with the mask BattleEffectMask loads.
@
@ Why assembly:
@ They are fragments with no entry or exit, copied word by word into a blitter, and work
@ on the registers blitter_template.s sets up: r1 the picture, r9 the canvas, sl the cap mask,
@ r5 the picture pixel and r8 the canvas pixel. Their C matched only with each of those
@ registers pinned for the whole file and every function naked.
	.text
	.arm

	.balign	4
	.global	BattleEffectCopyReverse
	.type	BattleEffectCopyReverse, %function
BattleEffectCopyReverse:
	ldrb	r5, [r1], #-1
	strb	r5, [r9], #1

	.balign	4
	.global	BattleEffectCopyForward
	.type	BattleEffectCopyForward, %function
BattleEffectCopyForward:
	ldrb	r5, [r1], #1
	strb	r5, [r9], #1

	.balign	4
	.global	BattleEffectCopy8Forward
	.type	BattleEffectCopy8Forward, %function
BattleEffectCopy8Forward:
	ldrb	r5, [r1], #1
	strb	r5, [r9], #1
	ldrb	r5, [r1], #1
	strb	r5, [r9], #1
	ldrb	r5, [r1], #1
	strb	r5, [r9], #1
	ldrb	r5, [r1], #1
	strb	r5, [r9], #1
	ldrb	r5, [r1], #1
	strb	r5, [r9], #1
	ldrb	r5, [r1], #1
	strb	r5, [r9], #1
	ldrb	r5, [r1], #1
	strb	r5, [r9], #1
	ldrb	r5, [r1], #1
	strb	r5, [r9], #1

	.balign	4
	.global	BattleEffectCopy8Reverse
	.type	BattleEffectCopy8Reverse, %function
BattleEffectCopy8Reverse:
	ldrb	r5, [r1], #-1
	strb	r5, [r9], #1
	ldrb	r5, [r1], #-1
	strb	r5, [r9], #1
	ldrb	r5, [r1], #-1
	strb	r5, [r9], #1
	ldrb	r5, [r1], #-1
	strb	r5, [r9], #1
	ldrb	r5, [r1], #-1
	strb	r5, [r9], #1
	ldrb	r5, [r1], #-1
	strb	r5, [r9], #1
	ldrb	r5, [r1], #-1
	strb	r5, [r9], #1
	ldrb	r5, [r1], #-1
	strb	r5, [r9], #1

	.balign	4
	.global	BattleEffectTransparentForward
	.type	BattleEffectTransparentForward, %function
BattleEffectTransparentForward:
	ldrb	r5, [r1], #1
	cmp	r5, #0
	strneb	r5, [r9, #0]
	add	r9, r9, #1

	.balign	4
	.global	BattleEffectTransparentReverse
	.type	BattleEffectTransparentReverse, %function
BattleEffectTransparentReverse:
	ldrb	r5, [r1], #-1
	cmp	r5, #0
	strneb	r5, [r9, #0]
	add	r9, r9, #1

	.balign	4
	.global	BattleEffectTransparent8Forward
	.type	BattleEffectTransparent8Forward, %function
BattleEffectTransparent8Forward:
	ldrb	r5, [r1], #1
	cmp	r5, #0
	strneb	r5, [r9, #0]
	ldrb	r5, [r1], #1
	cmp	r5, #0
	strneb	r5, [r9, #1]
	ldrb	r5, [r1], #1
	cmp	r5, #0
	strneb	r5, [r9, #2]
	ldrb	r5, [r1], #1
	cmp	r5, #0
	strneb	r5, [r9, #3]
	ldrb	r5, [r1], #1
	cmp	r5, #0
	strneb	r5, [r9, #4]
	ldrb	r5, [r1], #1
	cmp	r5, #0
	strneb	r5, [r9, #5]
	ldrb	r5, [r1], #1
	cmp	r5, #0
	strneb	r5, [r9, #6]
	ldrb	r5, [r1], #1
	cmp	r5, #0
	strneb	r5, [r9, #7]
	add	r9, r9, #8

	.balign	4
	.global	BattleEffectTransparent8Reverse
	.type	BattleEffectTransparent8Reverse, %function
BattleEffectTransparent8Reverse:
	ldrb	r5, [r1], #-1
	cmp	r5, #0
	strneb	r5, [r9, #0]
	ldrb	r5, [r1], #-1
	cmp	r5, #0
	strneb	r5, [r9, #1]
	ldrb	r5, [r1], #-1
	cmp	r5, #0
	strneb	r5, [r9, #2]
	ldrb	r5, [r1], #-1
	cmp	r5, #0
	strneb	r5, [r9, #3]
	ldrb	r5, [r1], #-1
	cmp	r5, #0
	strneb	r5, [r9, #4]
	ldrb	r5, [r1], #-1
	cmp	r5, #0
	strneb	r5, [r9, #5]
	ldrb	r5, [r1], #-1
	cmp	r5, #0
	strneb	r5, [r9, #6]
	ldrb	r5, [r1], #-1
	cmp	r5, #0
	strneb	r5, [r9, #7]
	add	r9, r9, #8

	.balign	4
	.global	BattleEffectMaxForward
	.type	BattleEffectMaxForward, %function
BattleEffectMaxForward:
	ldrb	r5, [r1], #1
	ldrb	r8, [r9], #1
	cmp	r5, r8
	strgtb	r5, [r9, #-1]

	.balign	4
	.global	BattleEffectMaxReverse
	.type	BattleEffectMaxReverse, %function
BattleEffectMaxReverse:
	ldrb	r5, [r1], #-1
	ldrb	r8, [r9], #1
	cmp	r5, r8
	strgtb	r5, [r9, #-1]

	.balign	4
@ Max over the four pixels of one canvas word, read once: each canvas byte is
@ taken into cap.
	.global	BattleEffectMax4Forward
	.type	BattleEffectMax4Forward, %function
BattleEffectMax4Forward:
	ldrb	r5, [r1], #1
	ldr	r8, [r9], #4
	and	sl, r8, #255
	cmp	r5, sl
	strgtb	r5, [r9, #-4]
	ldrb	r5, [r1], #1
	and	sl, r8, #65280
	cmp	r5, sl, lsr #8
	strgtb	r5, [r9, #-3]
	ldrb	r5, [r1], #1
	and	sl, r8, #16711680
	cmp	r5, sl, lsr #16
	strgtb	r5, [r9, #-2]
	ldrb	r5, [r1], #1
	cmp	r5, r8, lsr #24
	strgtb	r5, [r9, #-1]

	.balign	4
	.global	BattleEffectMax4Reverse
	.type	BattleEffectMax4Reverse, %function
BattleEffectMax4Reverse:
	ldrb	r5, [r1], #-1
	ldr	r8, [r9], #4
	and	sl, r8, #255
	cmp	r5, sl
	strgtb	r5, [r9, #-4]
	ldrb	r5, [r1], #-1
	and	sl, r8, #65280
	cmp	r5, sl, lsr #8
	strgtb	r5, [r9, #-3]
	ldrb	r5, [r1], #-1
	and	sl, r8, #16711680
	cmp	r5, sl, lsr #16
	strgtb	r5, [r9, #-2]
	ldrb	r5, [r1], #-1
	cmp	r5, r8, lsr #24
	strgtb	r5, [r9, #-1]

	.balign	4
	.global	BattleEffectAdditiveForward
	.type	BattleEffectAdditiveForward, %function
BattleEffectAdditiveForward:
	ldrb	r5, [r1], #1
	ldrb	r8, [r9], #1
	add	r5, r5, r8
	cmp	r5, #63
	movcs	r5, #63
	strb	r5, [r9, #-1]

	.balign	4
	.global	BattleEffectAdditiveReverse
	.type	BattleEffectAdditiveReverse, %function
BattleEffectAdditiveReverse:
	ldrb	r5, [r1], #-1
	ldrb	r8, [r9], #1
	add	r5, r5, r8
	cmp	r5, #63
	movcs	r5, #63
	strb	r5, [r9, #-1]

	.balign	4
@ Loads the cap mask the colour fragments use: CANVAS_LEVEL_BRIGHTEST + 1 in
@ every byte.
	.global	BattleEffectMask
	.type	BattleEffectMask, %function
BattleEffectMask:
	mov	sl, #64
	orr	sl, sl, sl, asl #8
	orr	sl, sl, sl, asl #16
