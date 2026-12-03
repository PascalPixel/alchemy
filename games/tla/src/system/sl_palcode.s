@ The canvas fades' colour-ramp kernels and their loaders, which copy a kernel to the stack and
@ run it there. The first four loaders call their stack copy through lr with a lone BL suffix
@ (bl_via sp); the nonzero and partial ones call _call_via_sp.
@ Each kernel's Thumb entry is arm_entry's bx pc (stub.inc); its reason below is for its ARM body.
@ Why ColorBufferScaleThreeQuartersKernelCode and ColorBufferHalveKernelCode are assembly:
@ Lines 66 and 88, stmia r1!, {r3, r4, r5, r6, r7, r8, r9, sl}: GCC 2.95.2 writes back only
@ lists that start at r0, and register pairs.
@ Why ColorBufferDarkenKernelCode is assembly:
@ Line 106, ldm r0, {r4, r5, r6, r7, r8, r9, sl, fp}: GCC 2.95.2 never allocates fp (r11) to
@ data.
@ Why ColorBufferBrightenKernelCode is assembly:
@ Line 132, stmia r2!, {r4, r5, r6, r7}: GCC 2.95.2 writes back only lists that start at r0, and
@ register pairs.
@ Why the colour buffer loaders (dma_stack_call) are assembly:
@ Each runs line 37, adr r4, .Ldma_\name: alchemy-gcc and old_agbcc print no Thumb adr.
@ Why ColorBufferScaleNonzeroThreeQuartersKernelCode and ColorBufferHalveNonzeroKernelCode are
@ assembly:
@ Lines 161 and 188, ldm r0!, {r3, r4, r5, r6}: GCC 2.95.2 writes back only lists that start at
@ r0, and register pairs.
@ Why ColorBufferDarkenPartialKernelCode is assembly:
@ Line 219, ldm r0!, {r4, r5, r6, r7}: GCC 2.95.2 writes back only lists that start at r0, and
@ register pairs.
@ Why ColorBufferBrightenPartialKernelCode is assembly:
@ Line 280, ldm r0!, {r4, r5, r6, r7}: GCC 2.95.2 writes back only lists that start at r0, and
@ register pairs.
	.include "games/tla/src/system/stub.inc"

	.equ REG_DMA3, 0x040000d4

	.macro dma_stack_call name:req, kernel:req, size:req, via_sp=0
	.thumb
	.balign 4
	.global \name
	.thumb_func
\name:
	push	{r5, r6, r7, lr}
	adr	r4, .Ldma_\name
	ldmia	r4, {r4, r5, r7}
	sub	sp, #\size
	mov	r6, sp
	stmia	r4!, {r5, r6, r7}
	.if \via_sp
	bl	_call_via_sp
	.else
	bl_via	sp
	.endif
	add	sp, #\size
	pop	{r5, r6, r7, pc}
	.balign 4
.Ldma_\name:
	.4byte	REG_DMA3
	.4byte	\kernel
	.4byte	0x84000000 | (\size / 4)
	.endm

	.section .text,"ax",%progbits
	arm_entry ColorBufferScaleThreeQuartersKernelCode
	push	{r5, r6, r7, r8, r9, sl}
	add	r2, r2, r0
	mov	ip, #0x3f00
	add	ip, ip, #63
	orr	ip, ip, ip, lsl #16
.Lthree_quarters_next:
	.rept	2
	ldm	r0, {r3, r4, r5, r6, r7, r8, r9, sl}
	stmia	r1!, {r3, r4, r5, r6, r7, r8, r9, sl}
	.irp	reg, r3, r4, r5, r6, r7, r8, r9, sl
	adds	\reg, \reg, \reg, lsl #1
	andne	\reg, ip, \reg, lsr #2
	.endr
	stmia	r0!, {r3, r4, r5, r6, r7, r8, r9, sl}
	.endr
	cmp	r0, r2
	bne	.Lthree_quarters_next
	pop	{r5, r6, r7, r8, r9, sl}
	bx	lr
	.set ColorBufferScaleThreeQuartersKernelSize, . - ColorBufferScaleThreeQuartersKernelCode

	arm_entry ColorBufferHalveKernelCode
	push	{r5, r6, r7, r8, r9, sl}
	add	r2, r2, r0
	mov	ip, #0x3f00
	add	ip, ip, #63
	orr	ip, ip, ip, lsl #16
.Lhalve_next:
	.rept	2
	ldm	r0, {r3, r4, r5, r6, r7, r8, r9, sl}
	stmia	r1!, {r3, r4, r5, r6, r7, r8, r9, sl}
	.irp	reg, r3, r4, r5, r6, r7, r8, r9, sl
	and	\reg, ip, \reg, lsr #1
	.endr
	stmia	r0!, {r3, r4, r5, r6, r7, r8, r9, sl}
	.endr
	cmp	r0, r2
	bne	.Lhalve_next
	pop	{r5, r6, r7, r8, r9, sl}
	bx	lr
	.set ColorBufferHalveKernelSize, . - ColorBufferHalveKernelCode

	arm_entry ColorBufferDarkenKernelCode
	push	{r5, r6, r7, r8, r9, sl, fp, lr}
	ldr	ip, .Ldarken_mask
	rsb	r1, r1, ip, lsl #7
	add	r3, r0, r3
.Ldarken_next:
	ldm	r0, {r4, r5, r6, r7, r8, r9, sl, fp}
	stmia	r2!, {r4, r5, r6, r7, r8, r9, sl, fp}
	.irp	reg, r4, r5, r6, r7, r8, r9, sl, fp
	add	\reg, \reg, r1
	and	lr, ip, \reg, lsr #7
	rsb	lr, lr, lr, lsl #7
	and	\reg, \reg, lr
	.endr
	stmia	r0!, {r4, r5, r6, r7, r8, r9, sl, fp}
	cmp	r0, r3
	bne	.Ldarken_next
	pop	{r5, r6, r7, r8, r9, sl, fp, lr}
	bx	lr
.Ldarken_mask:
	.4byte	0x01010101
	.set ColorBufferDarkenKernelSize, . - ColorBufferDarkenKernelCode

	arm_entry ColorBufferBrightenKernelCode
	push	{r5, r6, r7, r8, r9}
	mov	r8, #64
	orr	r8, r8, r8, lsl #8
	orr	r8, r8, r8, lsl #16
	sub	ip, r8, r8, lsr #6
	add	r3, r0, r3
.Lbrighten_next:
	ldm	r0, {r4, r5, r6, r7}
	stmia	r2!, {r4, r5, r6, r7}
	.irp	reg, r4, r5, r6, r7
	add	\reg, \reg, r1
	and	r9, \reg, r8
	bic	\reg, \reg, r9
	sub	r9, r9, r9, lsr #6
	orr	\reg, \reg, r9
	.endr
	stmia	r0!, {r4, r5, r6, r7}
	cmp	r0, r3
	bne	.Lbrighten_next
	pop	{r5, r6, r7, r8, r9}
	bx	lr
	.set ColorBufferBrightenKernelSize, . - ColorBufferBrightenKernelCode

@ The loaders of the four backup kernels above: each copies its ARM kernel by
@ DMA into a buffer on the stack and calls it there via bl_via sp.
	dma_stack_call slColorBufferScaleThreeQuarters, ColorBufferScaleThreeQuartersKernelCode, ColorBufferScaleThreeQuartersKernelSize
	dma_stack_call slColorBufferHalve, ColorBufferHalveKernelCode, ColorBufferHalveKernelSize
	dma_stack_call slColorBufferBrighten, ColorBufferBrightenKernelCode, ColorBufferBrightenKernelSize
	dma_stack_call slColorBufferDarken, ColorBufferDarkenKernelCode, ColorBufferDarkenKernelSize

	arm_entry ColorBufferScaleNonzeroThreeQuartersKernelCode, ColorBufferScaleNonzeroThreeQuartersKernel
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
	.set ColorBufferScaleNonzeroThreeQuartersKernelSize, . - ColorBufferScaleNonzeroThreeQuartersKernelCode

	arm_entry ColorBufferHalveNonzeroKernelCode, ColorBufferHalveNonzeroKernel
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
	.set ColorBufferHalveNonzeroKernelSize, . - ColorBufferHalveNonzeroKernelCode

	arm_entry ColorBufferDarkenPartialKernelCode, ColorBufferDarkenPartialKernel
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
	add	r8, r4, ip
	and	r3, r1, r8, lsr #7
	rsb	r3, r3, r3, lsl #7
	and	r3, r8, r3
	strne	r3, [r0, #-16]
	cmp	r5, #0
	beq	.Ldarken_check2
.Ldarken_word1:
	add	r8, r5, ip
	and	r3, r1, r8, lsr #7
	rsb	r3, r3, r3, lsl #7
	and	r3, r8, r3
	strne	r3, [r0, #-12]
.Ldarken_check2:
	cmp	r6, #0
	beq	.Ldarken_check3
.Ldarken_word2:
	add	r8, r6, ip
	and	r3, r1, r8, lsr #7
	rsb	r3, r3, r3, lsl #7
	and	r3, r8, r3
	strne	r3, [r0, #-8]
.Ldarken_check3:
	cmp	r7, #0
	beq	.Ldarken_partial_loop
.Ldarken_word3:
	add	r8, r7, ip
	and	r3, r1, r8, lsr #7
	rsb	r3, r3, r3, lsl #7
	and	r3, r8, r3
	strne	r3, [r0, #-4]
.Ldarken_partial_loop:
	cmp	r0, lr
	bne	.Ldarken_partial_next
.Ldarken_partial_done:
	pop	{r5, r6, r7, r8, ip}
	bx	ip
	.set ColorBufferDarkenPartialKernelSize, . - ColorBufferDarkenPartialKernelCode

	arm_entry ColorBufferBrightenPartialKernelCode, ColorBufferBrightenPartialKernel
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
	add	r4, r4, r1
	and	r9, r4, r8
	bic	r4, r4, r9
	sub	r9, r9, r9, lsr #6
	orr	r4, r4, r9
	str	r4, [r0, #-16]
	cmp	r5, ip
	beq	.Lbrighten_check2
.Lbrighten_word1:
	add	r5, r5, r1
	and	r9, r5, r8
	bic	r5, r5, r9
	sub	r9, r9, r9, lsr #6
	orr	r5, r5, r9
	str	r5, [r0, #-12]
.Lbrighten_check2:
	cmp	r6, ip
	beq	.Lbrighten_check3
.Lbrighten_word2:
	add	r6, r6, r1
	and	r9, r6, r8
	bic	r6, r6, r9
	sub	r9, r9, r9, lsr #6
	orr	r6, r6, r9
	str	r6, [r0, #-8]
.Lbrighten_check3:
	cmp	r7, ip
	beq	.Lbrighten_partial_loop
.Lbrighten_word3:
	add	r7, r7, r1
	and	r9, r7, r8
	bic	r7, r7, r9
	sub	r9, r9, r9, lsr #6
	orr	r7, r7, r9
	str	r7, [r0, #-4]
.Lbrighten_partial_loop:
	cmp	r0, r3
	bne	.Lbrighten_partial_next
.Lbrighten_partial_done:
	pop	{r5, r6, r7, r8, r9}
	bx	lr
	.set ColorBufferBrightenPartialKernelSize, . - ColorBufferBrightenPartialKernelCode

	dma_stack_call slColorBufferScaleNonzeroThreeQuarters, ColorBufferScaleNonzeroThreeQuartersKernelCode, ColorBufferScaleNonzeroThreeQuartersKernelSize, 1
	dma_stack_call slColorBufferHalveNonzero, ColorBufferHalveNonzeroKernelCode, ColorBufferHalveNonzeroKernelSize, 1
	dma_stack_call slColorBufferBrightenPartial, ColorBufferBrightenPartialKernelCode, ColorBufferBrightenPartialKernelSize, 1
	dma_stack_call slColorBufferDarkenPartial, ColorBufferDarkenPartialKernelCode, ColorBufferDarkenPartialKernelSize, 1
