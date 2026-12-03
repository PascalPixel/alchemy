@ The canvas fades' colour-ramp kernels, copied to RAM to run (`slColorBuffer*Arm`).
@
@ Why slColorBufferScaleThreeQuartersArm to slColorBufferBrightenPartialArm are assembly:
@ Each writes back a four-register list that starts above r0 (lines 51, 75, 104, 128,
@ 147, 174, 212 and 260): GCC 2.95.2 writes back only lists that start at r0, and register pairs.
.syntax unified
.text
	.arm

@ Saturating channel darken of one packed 4-byte word in place.
.macro canvas_darken_word reg
	add	r8, \reg, ip
	and	r3, r1, r8, lsr #7
	rsb	r3, r3, r3, lsl #7
	and	\reg, r8, r3
.endm

@ Saturating channel brighten of one packed 4-byte word in place.
.macro canvas_brighten_word reg
	add	\reg, \reg, r1
	and	r9, \reg, r8
	bic	\reg, \reg, r9
	sub	r9, r9, r9, lsr #6
	orr	\reg, \reg, r9
.endm

@ Saturating darken of one nonzero word and conditional store at `[r0, #off]`.
.macro canvas_darken_partial_word reg, off
	add	r8, \reg, ip
	and	r3, r1, r8, lsr #7
	rsb	r3, r3, r3, lsl #7
	and	r3, r8, r3
	strne	r3, [r0, #\off]
.endm

@ Saturating brighten of one non-max word and store at `[r0, #off]`.
.macro canvas_brighten_partial_word reg, off
	canvas_brighten_word \reg
	str	\reg, [r0, #\off]
.endm

	.global slColorBufferScaleThreeQuartersArm
slColorBufferScaleThreeQuartersArm:
	push	{r5, r6}
	add	r2, r2, r0
	mov	ip, #0x3f00
	add	ip, ip, #63
	orr	ip, ip, ip, lsl #16
.Lthree_quarters_next:
	ldm	r0, {r3, r4, r5, r6}
	stmia	r1!, {r3, r4, r5, r6}
	adds	r3, r3, r3, lsl #1
	andne	r3, ip, r3, lsr #2
	adds	r4, r4, r4, lsl #1
	andne	r4, ip, r4, lsr #2
	adds	r5, r5, r5, lsl #1
	andne	r5, ip, r5, lsr #2
	adds	r6, r6, r6, lsl #1
	andne	r6, ip, r6, lsr #2
	stmia	r0!, {r3, r4, r5, r6}
	cmp	r0, r2
	bne	.Lthree_quarters_next
	pop	{r5, r6}
	bx	lr

	.global slColorBufferHalveArm
slColorBufferHalveArm:
	push	{r5, r6}
	add	r2, r2, r0
	mov	ip, #0x3f00
	add	ip, ip, #63
	orr	ip, ip, ip, lsl #16
.Lhalve_next:
	ldm	r0, {r3, r4, r5, r6}
	stmia	r1!, {r3, r4, r5, r6}
	and	r3, ip, r3, lsr #1
	and	r4, ip, r4, lsr #1
	and	r5, ip, r5, lsr #1
	and	r6, ip, r6, lsr #1
	stmia	r0!, {r3, r4, r5, r6}
	cmp	r0, r2
	bne	.Lhalve_next
	pop	{r5, r6}
	bx	lr
.L_halve_end:
	.global slColorBufferScaleThreeQuartersCodeSize
	.set slColorBufferScaleThreeQuartersCodeSize, slColorBufferHalveArm - slColorBufferScaleThreeQuartersArm
	.global slColorBufferHalveCodeSize
	.set slColorBufferHalveCodeSize, .L_halve_end - slColorBufferHalveArm

	.global slColorBufferDarkenArm
slColorBufferDarkenArm:
	rsb	ip, r1, #0x80000000
	add	ip, ip, #0x800000
	add	ip, ip, #0x8000
	add	ip, ip, #128
	mov	r1, #0x100
	add	r1, r1, #1
	orr	r1, r1, r1, lsl #16
	push	{r5, r6, r7, r8, lr}
	add	lr, r0, r3
.Ldarken_next:
	ldm	r0, {r4, r5, r6, r7}
	stmia	r2!, {r4, r5, r6, r7}
	canvas_darken_word r4
	canvas_darken_word r5
	canvas_darken_word r6
	canvas_darken_word r7
	stmia	r0!, {r4, r5, r6, r7}
	cmp	r0, lr
	bne	.Ldarken_next
	pop	{r5, r6, r7, r8, ip}
	bx	ip
.L_darken_end:
	.global slColorBufferDarkenCodeSize
	.set slColorBufferDarkenCodeSize, .L_darken_end - slColorBufferDarkenArm

	.global slColorBufferBrightenArm
slColorBufferBrightenArm:
	push	{r5, r6, r7, r8, r9}
	mov	r8, #64
	orr	r8, r8, r8, lsl #8
	orr	r8, r8, r8, lsl #16
	sub	ip, r8, r8, lsr #6
	add	r3, r0, r3
.Lbrighten_next:
	ldm	r0, {r4, r5, r6, r7}
	stmia	r2!, {r4, r5, r6, r7}
	canvas_brighten_word r4
	canvas_brighten_word r5
	canvas_brighten_word r6
	canvas_brighten_word r7
	stmia	r0!, {r4, r5, r6, r7}
	cmp	r0, r3
	bne	.Lbrighten_next
	pop	{r5, r6, r7, r8, r9}
	bx	lr

	.global slColorBufferScaleNonzeroThreeQuartersArm
slColorBufferScaleNonzeroThreeQuartersArm:
	push	{r5, r6}
	add	r2, r2, r0
	mov	ip, #0x3f00
	add	ip, ip, #63
	orr	ip, ip, ip, lsl #16
.Lnonzero_three_quarters_next:
	ldm	r0!, {r3, r4, r5, r6}
	stmia	r1!, {r3, r4, r5, r6}
	adds	r3, r3, r3, lsl #1
	andne	r3, ip, r3, lsr #2
	strne	r3, [r0, #-16]
	adds	r4, r4, r4, lsl #1
	andne	r4, ip, r4, lsr #2
	strne	r4, [r0, #-12]
	adds	r5, r5, r5, lsl #1
	andne	r5, ip, r5, lsr #2
	strne	r5, [r0, #-8]
	adds	r6, r6, r6, lsl #1
	andne	r6, ip, r6, lsr #2
	strne	r6, [r0, #-4]
	cmp	r0, r2
	bne	.Lnonzero_three_quarters_next
	pop	{r5, r6}
	bx	lr

	.global slColorBufferHalveNonzeroArm
slColorBufferHalveNonzeroArm:
	push	{r5, r6}
	add	r2, r2, r0
	mov	ip, #0x3f00
	add	ip, ip, #63
	orr	ip, ip, ip, lsl #16
.Lnonzero_halve_next:
	ldm	r0!, {r3, r4, r5, r6}
	stmia	r1!, {r3, r4, r5, r6}
	cmp	r3, #0
	andne	r3, ip, r3, lsr #1
	strne	r3, [r0, #-16]
	cmp	r4, #0
	andne	r4, ip, r4, lsr #1
	strne	r4, [r0, #-12]
	cmp	r5, #0
	andne	r5, ip, r5, lsr #1
	strne	r5, [r0, #-8]
	cmp	r6, #0
	andne	r6, ip, r6, lsr #1
	strne	r6, [r0, #-4]
	cmp	r0, r2
	bne	.Lnonzero_halve_next
	pop	{r5, r6}
	bx	lr
.L_halve_nonzero_end:
	.global slColorBufferBrightenCodeSize
	.set slColorBufferBrightenCodeSize, slColorBufferScaleNonzeroThreeQuartersArm - slColorBufferBrightenArm
	.global slColorBufferScaleNonzeroThreeQuartersCodeSize
	.set slColorBufferScaleNonzeroThreeQuartersCodeSize, slColorBufferHalveNonzeroArm - slColorBufferScaleNonzeroThreeQuartersArm
	.global slColorBufferHalveNonzeroCodeSize
	.set slColorBufferHalveNonzeroCodeSize, .L_halve_nonzero_end - slColorBufferHalveNonzeroArm

	.global slColorBufferDarkenPartialArm
slColorBufferDarkenPartialArm:
	rsb	ip, r1, #0x80000000
	add	ip, ip, #0x800000
	add	ip, ip, #0x8000
	add	ip, ip, #128
	mov	r1, #0x100
	add	r1, r1, #1
	orr	r1, r1, r1, lsl #16
	push	{r5, r6, r7, r8, lr}
	add	lr, r0, r3
.Ldarken_partial_next:
	ldm	r0!, {r4, r5, r6, r7}
	stmia	r2!, {r4, r5, r6, r7}
	cmp	r4, #0
	bne	.Ldarken_word0
	cmp	r5, #0
	bne	.Ldarken_word1
	cmp	r6, #0
	bne	.Ldarken_word2
	cmp	r7, #0
	bne	.Ldarken_word3
	cmp	r0, lr
	bne	.Ldarken_partial_next
	b	.Ldarken_partial_done
.Ldarken_word0:
	canvas_darken_partial_word r4, -16
	cmp	r5, #0
	beq	.Ldarken_check2
.Ldarken_word1:
	canvas_darken_partial_word r5, -12
.Ldarken_check2:
	cmp	r6, #0
	beq	.Ldarken_check3
.Ldarken_word2:
	canvas_darken_partial_word r6, -8
.Ldarken_check3:
	cmp	r7, #0
	beq	.Ldarken_partial_loop
.Ldarken_word3:
	canvas_darken_partial_word r7, -4
.Ldarken_partial_loop:
	cmp	r0, lr
	bne	.Ldarken_partial_next
.Ldarken_partial_done:
	pop	{r5, r6, r7, r8, ip}
	bx	ip
.L_darken_partial_end:
	.global slColorBufferDarkenPartialCodeSize
	.set slColorBufferDarkenPartialCodeSize, .L_darken_partial_end - slColorBufferDarkenPartialArm

	.global slColorBufferBrightenPartialArm
slColorBufferBrightenPartialArm:
	push	{r5, r6, r7, r8, r9}
	mov	r8, #64
	orr	r8, r8, r8, lsl #8
	orr	r8, r8, r8, lsl #16
	sub	ip, r8, r8, lsr #6
	add	r3, r0, r3
.Lbrighten_partial_next:
	ldm	r0!, {r4, r5, r6, r7}
	stmia	r2!, {r4, r5, r6, r7}
	cmp	r4, ip
	bne	.Lbrighten_word0
	cmp	r5, ip
	bne	.Lbrighten_word1
	cmp	r6, ip
	bne	.Lbrighten_word2
	cmp	r7, ip
	bne	.Lbrighten_word3
	cmp	r0, r3
	bne	.Lbrighten_partial_next
	b	.Lbrighten_partial_done
.Lbrighten_word0:
	canvas_brighten_partial_word r4, -16
	cmp	r5, ip
	beq	.Lbrighten_check2
.Lbrighten_word1:
	canvas_brighten_partial_word r5, -12
.Lbrighten_check2:
	cmp	r6, ip
	beq	.Lbrighten_check3
.Lbrighten_word2:
	canvas_brighten_partial_word r6, -8
.Lbrighten_check3:
	cmp	r7, ip
	beq	.Lbrighten_partial_loop
.Lbrighten_word3:
	canvas_brighten_partial_word r7, -4
.Lbrighten_partial_loop:
	cmp	r0, r3
	bne	.Lbrighten_partial_next
.Lbrighten_partial_done:
	pop	{r5, r6, r7, r8, r9}
	bx	lr
.L_brighten_partial_end:
	.global slColorBufferBrightenPartialCodeSize
	.set slColorBufferBrightenPartialCodeSize, .L_brighten_partial_end - slColorBufferBrightenPartialArm
