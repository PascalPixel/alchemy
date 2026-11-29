@ BGR555 palette scaling kernel and its stack-DMA loader.
@
@ ColorBufferScaleKernelCode(source, destination, scale, count): the ARM kernel
@ btColorBufferScale copies to the stack and runs. It scales count BGR555
@ colours by scale / 256, at most 1.0, masking each channel in place.
@
@ Why assembly:
@ ColorBufferScaleKernelCode enters via a Thumb bx pc + 0x0200 veneer switching
@ to ARM, and btColorBufferScale loads its three DMA words with a pc-relative
@ ldmia and calls the stack copy via a lone Thumb BL suffix (bl_via sp), as the
@ colour backup kernels in system/decompress_byte_lz.s do.
.syntax unified
	.include "games/tla/src/system/stub.inc"

	.equ REG_DMA3, 0x040000d4

	arm_entry ColorBufferScaleKernelCode
	push	{r5, r6, r7, r8, lr}
	mov	r5, r0
	mov	r0, r1
	asr	lr, r2, #8
	cmp	lr, #0x100
	movge	lr, #0x100
	mov	r6, #0x3e0
	mov	r7, #0x7c00
	mov	r8, #31
	cmp	r3, #0
	ble	.Lscale_done
	mov	r4, r3
.Lscale_loop:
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
	bne	.Lscale_loop
.Lscale_done:
	mov	r0, #0
	pop	{r5, r6, r7, r8, lr}
	bx	lr
	.set ColorBufferScaleKernelSize, . - ColorBufferScaleKernelCode

	.thumb
	.global btColorBufferScale
	.thumb_func
btColorBufferScale:
	push	{r5, r6, r7, lr}
	adr	r4, .Ldma_params
	ldmia	r4, {r4, r5, r7}
	sub	sp, #ColorBufferScaleKernelSize
	mov	r6, sp
	stmia	r4!, {r5, r6, r7}
	bl_via	sp
	add	sp, #ColorBufferScaleKernelSize
	pop	{r5, r6, r7, pc}
	.balign 4
.Ldma_params:
	.4byte	REG_DMA3
	.4byte	ColorBufferScaleKernelCode
	.4byte	0x84000000 | (ColorBufferScaleKernelSize / 4)
