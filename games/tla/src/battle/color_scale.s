@ The BGR555 palette scaling kernel's Thumb entry and its stack-DMA loader.
@
@ ColorBufferScaleKernelCode(source, destination, scale, count): the Thumb entry of
@ btColorBufferScaleArm (color_scale_kernel.c), the ARM kernel btColorBufferScale
@ copies to the stack with its entry and runs. It scales count BGR555 colours by
@ scale / 256, at most 1.0, masking each channel in place.
@
@ Why ColorBufferScaleKernelCode is assembly:
@ It is arm_entry's bx pc (stub.inc), in front of ARM code compiled from C.
@ Why btColorBufferScale is assembly:
@ Line 30, adr r4, .Ldma_params: alchemy-gcc and old_agbcc print no Thumb adr.
.syntax unified
	.include "games/tla/src/system/stub.inc"

	.equ REG_DMA3, 0x040000d4
	@ The bytes btColorBufferScale copies: the entry's word and btColorBufferScaleArm's 30
	@ instructions. The link checks it (ld_script.ld).
	.equ ColorBufferScaleKernelSize, 124
	.global ColorBufferScaleKernelSize

	.section .text.kernel_entry,"ax",%progbits
	arm_entry ColorBufferScaleKernelCode

	.text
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
