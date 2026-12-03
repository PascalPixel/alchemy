@ The OAM build's kernel, copied to RAM to run (`slOAMBuildBufferKernel`): it walks the
@ depth lists front to back into the OAM buffer and writes the affine matrices.
@
@ Why slOAMBuildBufferKernel is assembly:
@ Line 19, ldmdb r2!, {r3, r4, r5, r6}: GCC 2.95.2 writes back only lists that start at r0,
@ and register pairs.
.syntax unified
.text
	.arm

	.global slOAMBuildBufferKernel
slOAMBuildBufferKernel:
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
	.4byte	slIWRAMWordsFill
.Loam_matrix_count:
	.4byte	OamMatrixCount
.Loam_matrices:
	.4byte	OamMatrices
	.global slOAMBuildBufferKernelCodeSize
	.set slOAMBuildBufferKernelCodeSize, . - slOAMBuildBufferKernel
