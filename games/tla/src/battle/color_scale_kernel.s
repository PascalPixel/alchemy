@ The BGR555 palette scaling kernel, in ARM code: btColorBufferScale
@ (color_scale.s) copies it to the stack and runs it there, entered in Thumb
@ through ColorBufferScaleKernelCode.
@
@ Why assembly:
@ It keeps the three channel masks in r6 to r8 and ands each with a shifted product (and r1, r8,
@ r1, lsr #8). GCC 2.95.2 folds such masks into the and as constants, so its C matched only with
@ five of its values pinned to registers by name.
	.text
	.arm
	.balign	4

@ Scales count BGR555 colours from source into destination by scale / 256, at
@ most 1.0, masking each channel in place.
	.global	btColorBufferScaleArm
	.type	btColorBufferScaleArm, %function
btColorBufferScaleArm:
	stmfd	sp!, {r5, r6, r7, r8, lr}
	mov	r5, r0
	mov	r0, r1
	mov	lr, r2, asr #8
	cmp	lr, #256
	movge	lr, #256
	mov	r6, #992
	mov	r7, #31744
	mov	r8, #31
	cmp	r3, #0
	ble	.Lscale_done
	mov	r4, r3
.Lscale_color:
	ldrh	r3, [r5], #2
	and	r1, r3, r8
	mul	r1, lr, r1
	and	r2, r3, r6
	mul	r2, lr, r2
	and	ip, r3, r7
	mul	r3, lr, ip
	subs	r4, r4, #1
	and	r1, r8, r1, lsr #8
	and	r2, r6, r2, lsr #8
	and	ip, r7, r3, lsr #8
	orr	r3, r1, r2
	orr	r3, r3, ip
	strh	r3, [r0], #2
	bne	.Lscale_color
.Lscale_done:
	mov	r0, #0
	ldmfd	sp!, {r5, r6, r7, r8, lr}
	bx	lr
