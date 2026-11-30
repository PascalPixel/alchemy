@ Why btParticleAdvanceWithGravity3D is assembly:
@ Line 22, ldmia r0!, {r2, r3, r4, r5, r6, r7}: alchemy-gcc and old_agbcc move at most 3
@ registers.
@ Why btParticleAdvanceWithGravity2D is assembly:
@ Line 40, ldmia r0!, {r2, r3, r4, r5, r6}: alchemy-gcc and old_agbcc move at most 3 registers.
.syntax unified
	.thumb

.macro damp_axis reg
	muls	\reg, r1
	bge.n	.Ldamp_shift\@
	adds	\reg, #63
.Ldamp_shift\@:
	asrs	\reg, \reg, #6
.endm

	.global btParticleAdvanceWithGravity3D
	.thumb_func
btParticleAdvanceWithGravity3D:
	push	{r5, r6, r7, lr}
	mov	lr, r2
	ldmia	r0!, {r2, r3, r4, r5, r6, r7}
	subs	r0, #24
	adds	r2, r2, r5
	adds	r3, r3, r6
	adds	r4, r4, r7
	stmia	r0!, {r2, r3, r4}
	add	r6, lr
	damp_axis r5
	damp_axis r6
	damp_axis r7
	stmia	r0!, {r5, r6, r7}
	pop	{r5, r6, r7, pc}

	.global btParticleAdvanceWithGravity2D
	.thumb_func
btParticleAdvanceWithGravity2D:
	push	{r5, r6, lr}
	mov	lr, r2
	ldmia	r0!, {r2, r3, r4, r5, r6}
	subs	r0, #20
	adds	r2, r2, r5
	adds	r3, r3, r6
	stmia	r0!, {r2, r3}
	adds	r0, #4
	add	r6, lr
	damp_axis r5
	damp_axis r6
	stmia	r0!, {r5, r6}
	pop	{r5, r6, pc}
