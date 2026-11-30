@ Why every ARM kernel here is assembly:
@ each Thumb entry (arm_entry, stub.inc) is a bx pc that switches to the ARM
@ code that follows, a mode switch inside a function; the halfword after bx pc
@ is never run. Each routine's own tells follow.
@ Why ResourceDecodeByteLz is assembly:
@ bcs/bcc consume lsls lr's carry. The decoder dispatch also enters eight-byte
@ code slots through add pc, pc, ip, lsl #3, unlike the compiler's four-byte
@ switch entries. Its return pops the r1 saved at entry into r0.
@ Why syOAMBuildBufferKernel is assembly:
@ bcs consumes the carry of lsls r3, r3, #1; movs r3, r3 copies and tests
@ without a shift; adr r1, .Loam_ptrs / ldm r1, {r2, sl, fp, ip} reads its four
@ addresses with one pc-relative block load; and fp (r11) holds OamUsageWork's
@ address, not a frame pointer.
@ Why syOAMBuildBuffer is assembly:
@ it reads its three DMA words, the channel's address, the kernel and the
@ control, with one pc-relative block load (adr r1, .Loam_dma_params;
@ ldmia r1, {r1, r2, r4}), and calls its stack copy through lr with a lone BL
@ suffix (bl_via sp).
@ Why ColorBufferScaleThreeQuartersKernelCode and ColorBufferHalveKernelCode are assembly:
@ push {r5-sl} saves callee-saved registers without lr.
@ Why ColorBufferDarkenKernelCode is assembly:
@ fp (r11) holds the eighth colour word of each ldm and stmia, not a frame
@ pointer.
@ Why ColorBufferBrightenKernelCode and ColorBufferBrightenPartialKernelCode are assembly:
@ push {r5-r9} saves callee-saved registers without lr.
@ Why ColorBufferScaleNonzeroThreeQuartersKernelCode and
@ ColorBufferHalveNonzeroKernelCode are assembly:
@ push {r5, r6} saves callee-saved registers without lr.
@ Why ColorBufferDarkenPartialKernelCode is assembly:
@ ldm r0!, {r4-r7} and stmia r2!, {r4-r7} write back through a four-register
@ list starting at r4. GCC 2.95.2's block-copy expander fixes that list at
@ r0-r3; its general ldm/stm peepholes never write back.
@ Why the colour buffer loaders (dma_stack_call) are assembly:
@ each reads its three DMA words, the channel's address, the kernel and the
@ control, with one pc-relative block load (adr r4; ldmia r4, {r4, r5, r7}).
@ The first four call their stack copy through lr with a lone BL suffix
@ (bl_via sp); the nonzero and partial ones call _call_via_sp.
@ Why syDecompressHalfwordLZ is assembly:
@ bcc and adc consume lsls r3's carry; the intervening ldrh keeps flags.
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
	arm_entry ResourceDecodeByteLzCode, ResourceDecodeByteLz
	push	{r1, r5, r6, r7, lr}
.Lbyte_flags:
	ldrb	lr, [r0], #1
	lsls	lr, lr, #24
	bne	.Lbyte_mixed
	ands	r2, r0, #3
	ldmeq	r0!, {r4, r5}
	beq	.Lbyte_literals_8
	ldm	r0, {r4, r5, r6}
	lsl	r2, r2, #3
	rsb	r7, r2, #32
	lsr	r4, r4, r2
	orr	r4, r4, r5, lsl r7
	lsr	r5, r5, r2
	orr	r5, r5, r6, lsl r7
	add	r0, r0, #8
.Lbyte_literals_8:
	strb	r4, [r1], #1
	.rept	3
	lsr	r4, r4, #8
	strb	r4, [r1], #1
	.endr
	strb	r5, [r1], #1
	.rept	3
	lsr	r5, r5, #8
	strb	r5, [r1], #1
	.endr
	b	.Lbyte_flags
	.rept	4
	ldrb	r3, [r0], #1
	strb	r3, [r1], #1
	ldrb	r2, [r0], #1
	strb	r2, [r1], #1
	.endr
	b	.Lbyte_flags
.Lbyte_mixed:
	orr	lr, lr, #0x800000
	lsls	lr, lr, #1
	bcs	.Lbyte_match
.Lbyte_literal:
	ldrb	r3, [r0], #1
	strb	r3, [r1], #1
	lsls	lr, lr, #1
	bcc	.Lbyte_literal
	beq	.Lbyte_flags
.Lbyte_match:
	ldrb	ip, [r0], #1
	ldrb	r3, [r0], #1
	and	r2, ip, #240
	rsb	r3, r3, r1
	sub	r4, r3, r2, lsl #4
	ands	ip, ip, #15
	beq	.Lbyte_match_long
	rsb	ip, ip, #15
	add	pc, pc, ip, lsl #3
@ The slot pc + 8 skips; never run.
	nop
	.rept	16
	ldrb	r3, [r4], #1
	strb	r3, [r1], #1
	.endr
	lsls	lr, lr, #1
	bcc	.Lbyte_literal
	beq	.Lbyte_flags
	b	.Lbyte_match
.Lbyte_match_long:
	cmp	r4, r1
	beq	.Lbyte_done
	ldrb	r3, [r0], #1
	add	r3, r3, #16
	and	ip, r3, #15
	rsb	ip, ip, #15
	add	pc, pc, ip, lsl #3
@ The slot pc + 8 skips; never run.
	nop
.Lbyte_match_block:
	.rept	16
	ldrb	r2, [r4], #1
	strb	r2, [r1], #1
	.endr
	subs	r3, r3, #16
	bge	.Lbyte_match_block
	lsls	lr, lr, #1
	bcc	.Lbyte_literal
	beq	.Lbyte_flags
	b	.Lbyte_match
.Lbyte_done:
	pop	{r0, r5, r6, r7, ip}
	sub	r0, r1, r0
	bx	ip
	.global ResourceDecodeByteLzCodeSize
	.set ResourceDecodeByteLzCodeSize, . - ResourceDecodeByteLzCode

	arm_entry syOAMBuildBufferKernelCode, syOAMBuildBufferKernel
	push	{r5, r6, r7, r8, r9, sl, fp, lr}
	adr	r1, .Loam_ptrs
	ldm	r1, {r2, sl, fp, ip}
	mov	r1, #128
	mov	r9, r0
	mov	r4, #0x100
.Loam_bucket:
	ldmdb	r2!, {r3}
	movs	r3, r3
	blne	.Loam_chain
	subs	r4, r4, #32
	bgt	.Loam_bucket
	rsb	r2, r1, #128
	ldrb	r4, [sl]
	cmp	r2, r4, lsl #2
	lslle	r2, r4, #2
	ldrh	r4, [fp, #2]
	cmp	r4, r2, lsl #1
	lslle	r4, r2, #1
	rsb	r3, r1, #128
	subs	r3, r4, r3, lsl #1
	orr	r4, r4, r2, lsl #17
	str	r4, [fp]
	ble	.Loam_affine
	lsl	r1, r3, #2
	mov	r2, #192
	orr	r2, r2, #0xc00000
	ldr	r4, .Loam_words_fill
	adr	lr, .Loam_affine
	bx	r4
.Loam_chain:
	add	r5, ip, r4, lsl #2
.Loam_mask_bit:
	lsls	r3, r3, #1
	sub	r5, r5, #4
	bcs	.Loam_load_node
	bxeq	lr
	lsls	r3, r3, #1
	sub	r5, r5, #4
	bcs	.Loam_load_node
	bne	.Loam_mask_bit
	bxeq	lr
.Loam_load_node:
	ldrcs	r6, [r5]
.Loam_emit_pair:
	ldm	r6, {r6, r7, r8}
	stmia	r0!, {r7, r8}
	subs	r1, r1, #1
	beq	.Loam_full
	cmp	r6, #0
	beq	.Loam_mask_bit
	ldm	r6, {r6, r7, r8}
	stmia	r0!, {r7, r8}
	subs	r1, r1, #1
	beq	.Loam_full
	cmp	r6, #0
	beq	.Loam_mask_bit
	b	.Loam_emit_pair
.Loam_full:
	mov	r1, #0x100
	orr	r1, r1, #0x1000000
	str	r1, [fp]
.Loam_affine:
	add	r0, r9, #6
	ldr	r2, .Loam_matrix_count
	ldrb	r4, [r2]
	ldr	r1, .Loam_matrices
	cmp	r4, #0
	beq	.Loam_done
.Loam_affine_next:
	ldm	r1!, {r2, r3}
	strh	r2, [r0], #32
	lsr	r2, r2, #16
	strh	r2, [r0, #-24]
	strh	r3, [r0, #-16]
	lsr	r3, r3, #16
	strh	r3, [r0, #-8]
	subs	r4, r4, #1
	bne	.Loam_affine_next
.Loam_done:
	pop	{r5, r6, r7, r8, r9, sl, fp, lr}
	bx	lr
.Loam_ptrs:
	.4byte	OamDepthMasks + 32
.Loam_matrix_count:
	.4byte	OamMatrixCount
	.4byte	OamUsageWork
	.4byte	OamDepthLists
.Loam_matrices:
	.4byte	OamMatrices
.Loam_words_fill:
	.4byte	syIWRAMWordsFill
	.set syOAMBuildBufferKernelCodeSize, . - syOAMBuildBufferKernelCode

@ The kernel's loader: copies the ARM kernel by DMA into a buffer on the stack
@ and calls it there via bl_via sp, as the palette kernels' loaders do.
	.thumb
	.global syOAMBuildBuffer
	.thumb_func
syOAMBuildBuffer:
	push	{lr}
	adr	r1, .Loam_dma_params
	ldmia	r1, {r1, r2, r4}
	sub	sp, #syOAMBuildBufferKernelCodeSize
	mov	r3, sp
	stmia	r1!, {r2, r3, r4}
	bl_via	sp
	add	sp, #syOAMBuildBufferKernelCodeSize
	pop	{pc}
	.balign 4
.Loam_dma_params:
	.4byte	REG_DMA3
	.4byte	syOAMBuildBufferKernelCode
	.4byte	0x84000000 | (syOAMBuildBufferKernelCodeSize / 4)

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
	dma_stack_call syColorBufferScaleThreeQuarters, ColorBufferScaleThreeQuartersKernelCode, ColorBufferScaleThreeQuartersKernelSize
	dma_stack_call syColorBufferHalve, ColorBufferHalveKernelCode, ColorBufferHalveKernelSize
	dma_stack_call syColorBufferBrighten, ColorBufferBrightenKernelCode, ColorBufferBrightenKernelSize
	dma_stack_call syColorBufferDarken, ColorBufferDarkenKernelCode, ColorBufferDarkenKernelSize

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

	dma_stack_call syColorBufferScaleNonzeroThreeQuarters, ColorBufferScaleNonzeroThreeQuartersKernelCode, ColorBufferScaleNonzeroThreeQuartersKernelSize, 1
	dma_stack_call syColorBufferHalveNonzero, ColorBufferHalveNonzeroKernelCode, ColorBufferHalveNonzeroKernelSize, 1
	dma_stack_call ColorBufferBrightenPartial, ColorBufferBrightenPartialKernelCode, ColorBufferBrightenPartialKernelSize, 1
	dma_stack_call ColorBufferDarkenPartial, ColorBufferDarkenPartialKernelCode, ColorBufferDarkenPartialKernelSize, 1

	arm_entry syDecompressHalfwordLZ, ResourceDecodeHalfwordLz
	mov	r3, #0x80000000
	b	.Lhalfword_next_flag
.Lhalfword_literal:
	strh	r2, [r1], #2
.Lhalfword_next_flag:
	lsls	r3, r3, #1
.Lhalfword_read:
	ldrh	r2, [r0], #2
	bcc	.Lhalfword_literal
	bne	.Lhalfword_match
	adc	r3, r2, r2
	lsls	r3, r3, #16
	b	.Lhalfword_read
.Lhalfword_match:
	cmp	r2, #0
	bxeq	lr
	sub	ip, r1, r2, lsr #5
	sub	ip, ip, r2, lsr #5
	and	r2, r2, #31
	add	r2, r2, #2
.Lhalfword_copy:
	ldrh	r4, [ip], #2
	strh	r4, [r1], #2
	subs	r2, r2, #1
	bne	.Lhalfword_copy
	b	.Lhalfword_next_flag
	.global syDecompressHalfwordsCodeSize
	.set syDecompressHalfwordsCodeSize, . - syDecompressHalfwordLZ
