@ Damped 3D and 2D motion with gravity, shared by field/advance_with_gravity.s
@ (fdAdvanceWithGravity3D / fdAdvanceWithGravity2D) and
@ battle_effect/advance_with_gravity.s (btParticleAdvanceWithGravity3D /
@ btParticleAdvanceWithGravity2D). Both banks link an identical copy.
@
@ Why assembly:
@ In the 3D routine, ldmia r0!, {r2, r3, r4, r5, r6, r7} (line 27) and in the 2D
@ routine, ldmia r0!, {r2, r3, r4, r5, r6} (line 45): alchemy-gcc and old_agbcc
@ move at most 3 registers.

.macro damp_axis reg
	muls	\reg, r1
	bge.n	.Ldamp_shift\@
	adds	\reg, #63
.Ldamp_shift\@:
	asrs	\reg, \reg, #6
.endm

.macro advance_with_gravity name3d:req, name2d:req
	.thumb

	.global \name3d
	.thumb_func
\name3d:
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

	.global \name2d
	.thumb_func
\name2d:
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
.endm
