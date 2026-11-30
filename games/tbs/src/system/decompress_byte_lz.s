@ Relocatable ARM decompressors, OAM builder, and canvas colour-ramp kernels
@ copied into IWRAM (`syDecompressByteLZArm`, `syOAMBuildBufferKernel`,
@ `syColorBuffer*Arm`, `syDecompressHalfwordLZ`).
@
@ Why syDecompressByteLZArm is assembly:
@ bcs/bcc consume lsls lr's carry. The decoder dispatch also enters
@ eight-byte code slots through add pc, pc, ip, lsl #3, unlike the compiler's
@ four-byte switch entries. Its return pops the r1 saved at entry into r0.
@ Why syOAMBuildBufferKernel is assembly:
@ unshifted movs r6, r6/r5/r4/r3 copy and test; ldmdb r2! also loads a
@ four-register list outside the block-copy patterns.
@ Why syColorBufferScaleThreeQuartersArm and syColorBufferHalveArm are assembly:
@ both push callee-saved r5/r6 without lr, and write modified words back with
@ stmia r0!, {r3-r6}, beyond their initial block copy.
@ Why syColorBufferDarkenArm is assembly:
@ stmia r0!, {r4-r7} writes arithmetic-modified words, not a block copy.
@ Why syColorBufferBrightenArm is assembly:
@ push {r5-r9} saves callee-saved registers without lr, and
@ stmia r0!, {r4-r7} writes arithmetic-modified words back.
@ Why syColorBufferScaleNonzeroThreeQuartersArm and syColorBufferHalveNonzeroArm are assembly:
@ both push callee-saved r5/r6 without lr.
@ Why syColorBufferDarkenPartialArm is assembly:
@ ldm r0!, {r4-r7} and stmia r2!, {r4-r7} write back through a four-register
@ list starting at r4. GCC 2.95.2's block-copy expander fixes that list at
@ r0-r3; its general ldm/stm peepholes never write back.
@ Why syColorBufferBrightenPartialArm is assembly:
@ push {r5-r9} saves callee-saved registers without lr.
@ Why syDecompressHalfwordLZ is assembly:
@ bcc and adc consume lsls r3's carry; the intervening ldrh keeps flags.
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

	.global syDecompressByteLZArm
syDecompressByteLZArm:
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
	lsr	r4, r4, #8
	strb	r4, [r1], #1
	lsr	r4, r4, #8
	strb	r4, [r1], #1
	lsr	r4, r4, #8
	strb	r4, [r1], #1
	strb	r5, [r1], #1
	lsr	r5, r5, #8
	strb	r5, [r1], #1
	lsr	r5, r5, #8
	strb	r5, [r1], #1
	lsr	r5, r5, #8
	strb	r5, [r1], #1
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
	.global syDecompressByteLZCodeSize
	.set syDecompressByteLZCodeSize, . - syDecompressByteLZArm

	.global syOAMBuildBufferKernel
syOAMBuildBufferKernel:
	push	{r5, r6, r7, r8, r9, lr}
	ldr	r2, .Loam_depth_lists_end
	mov	ip, #64
	mov	r1, #128
	mov	r9, r0
.Loam_bucket:
	ldmdb	r2!, {r3, r4, r5, r6}
	movs	r6, r6
	blne	.Loam_chain
	movs	r6, r5
	blne	.Loam_chain
	movs	r6, r4
	blne	.Loam_chain
	movs	r6, r3
	blne	.Loam_chain
	subs	ip, ip, #1
	bne	.Loam_bucket
	mov	r2, #192
	orr	r2, r2, #0xc00000
	lsl	r1, r1, #3
	ldr	r4, .Loam_words_fill
	adr	lr, .Loam_affine
	bx	r4
.Loam_chain:
	ldm	r6, {r6, r7, r8}
	stmia	r0!, {r7, r8}
	subs	r1, r1, #1
	beq	.Loam_affine
	cmp	r6, #0
	bxeq	lr
	ldm	r6, {r6, r7, r8}
	stmia	r0!, {r7, r8}
	subs	r1, r1, #1
	beq	.Loam_affine
	cmp	r6, #0
	bxeq	lr
	b	.Loam_chain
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
	pop	{r5, r6, r7, r8, r9, lr}
	bx	lr
.Loam_depth_lists_end:
	.4byte	OamDepthLists + 1024
.Loam_words_fill:
	.4byte	syIWRAMWordsFill
.Loam_matrix_count:
	.4byte	OamMatrixCount
.Loam_matrices:
	.4byte	OamMatrices
	.global syOAMBuildBufferKernelCodeSize
	.set syOAMBuildBufferKernelCodeSize, . - syOAMBuildBufferKernel

	.global syColorBufferScaleThreeQuartersArm
syColorBufferScaleThreeQuartersArm:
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

	.global syColorBufferHalveArm
syColorBufferHalveArm:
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
	.global syColorBufferScaleThreeQuartersCodeSize
	.set syColorBufferScaleThreeQuartersCodeSize, syColorBufferHalveArm - syColorBufferScaleThreeQuartersArm
	.global syColorBufferHalveCodeSize
	.set syColorBufferHalveCodeSize, .L_halve_end - syColorBufferHalveArm

	.global syColorBufferDarkenArm
syColorBufferDarkenArm:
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
	.global syColorBufferDarkenCodeSize
	.set syColorBufferDarkenCodeSize, .L_darken_end - syColorBufferDarkenArm

	.global syColorBufferBrightenArm
syColorBufferBrightenArm:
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

	.global syColorBufferScaleNonzeroThreeQuartersArm
syColorBufferScaleNonzeroThreeQuartersArm:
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

	.global syColorBufferHalveNonzeroArm
syColorBufferHalveNonzeroArm:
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
	.global syColorBufferBrightenCodeSize
	.set syColorBufferBrightenCodeSize, syColorBufferScaleNonzeroThreeQuartersArm - syColorBufferBrightenArm
	.global syColorBufferScaleNonzeroThreeQuartersCodeSize
	.set syColorBufferScaleNonzeroThreeQuartersCodeSize, syColorBufferHalveNonzeroArm - syColorBufferScaleNonzeroThreeQuartersArm
	.global syColorBufferHalveNonzeroCodeSize
	.set syColorBufferHalveNonzeroCodeSize, .L_halve_nonzero_end - syColorBufferHalveNonzeroArm

	.global syColorBufferDarkenPartialArm
syColorBufferDarkenPartialArm:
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
	.global syColorBufferDarkenPartialCodeSize
	.set syColorBufferDarkenPartialCodeSize, .L_darken_partial_end - syColorBufferDarkenPartialArm

	.global syColorBufferBrightenPartialArm
syColorBufferBrightenPartialArm:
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
	.global syColorBufferBrightenPartialCodeSize
	.set syColorBufferBrightenPartialCodeSize, .L_brighten_partial_end - syColorBufferBrightenPartialArm

	.global syDecompressHalfwordLZ
syDecompressHalfwordLZ:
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
