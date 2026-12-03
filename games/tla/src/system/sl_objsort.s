@ The OAM build: its kernel, copied to RAM to run, walks the depth lists front to back into the
@ OAM buffer and writes the affine matrices.
@ The kernel's Thumb entry is arm_entry's bx pc (stub.inc); its reason below is for its ARM body.
@ Why slOAMBuildBufferKernelCode is assembly:
@ Line 86, strh r2, [r0], #32: GCC 2.95.2 post-increments a strh only by 2.
@ Why slOAMBuildBuffer is assembly:
@ Line 116, adr r1, .Loam_dma_params (add r1, pc, #16):
@ alchemy-gcc and old_agbcc print no Thumb adr.
	.include "games/tla/src/system/stub.inc"

	.equ REG_DMA3, 0x040000d4

	.section .text,"ax",%progbits
	arm_entry slOAMBuildBufferKernelCode, slOAMBuildBufferKernel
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
	.4byte	slIWRAMWordsFill
	.set slOAMBuildBufferKernelCodeSize, . - slOAMBuildBufferKernelCode

@ The kernel's loader: copies the ARM kernel by DMA into a buffer on the stack
@ and calls it there via bl_via sp, as the palette kernels' loaders do.
	.thumb
	.global slOAMBuildBuffer
	.thumb_func
slOAMBuildBuffer:
	push	{lr}
	adr	r1, .Loam_dma_params
	ldmia	r1, {r1, r2, r4}
	sub	sp, #slOAMBuildBufferKernelCodeSize
	mov	r3, sp
	stmia	r1!, {r2, r3, r4}
	bl_via	sp
	add	sp, #slOAMBuildBufferKernelCodeSize
	pop	{pc}
	.balign 4
.Loam_dma_params:
	.4byte	REG_DMA3
	.4byte	slOAMBuildBufferKernelCode
	.4byte	0x84000000 | (slOAMBuildBufferKernelCodeSize / 4)
