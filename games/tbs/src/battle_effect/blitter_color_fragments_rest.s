@ The colour fragment btEffectBuildBlitter (battle_effect_blitter.c) builds canvas
@ blitters from that is still assembly, after BattleEffectColorForward in
@ blitter_color_fragments.c: it adds picture pixels (r1) to the canvas (r9) with
@ sl as the cap mask, reading the picture right to left.
@
@ Why BattleEffectColorReverse is assembly:
@ Not shown to be assembly; C still to be written.
.syntax unified
.text
	.arm

	.global BattleEffectColorReverse
BattleEffectColorReverse:
	ldr	r8, [r9]
	ldrb	r5, [r1], #-1
	add	r8, r8, r5
	ldrb	r5, [r1], #-1
	add	r8, r8, r5, lsl #8
	ldrb	r5, [r1], #-1
	add	r8, r8, r5, lsl #16
	ldrb	r5, [r1], #-1
	add	r8, r8, r5, lsl #24
	and	r5, r8, sl
	bic	r8, r8, sl
	sub	r5, r5, r5, lsr #6
	orr	r8, r8, r5
	str	r8, [r9], #4
