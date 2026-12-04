@ The BGR555 palette scaling kernel's Thumb entry and its stack-DMA loader.
@
@ ColorBufferScaleKernelCode(source, destination, scale, count): the Thumb entry of
@ btColorBufferScaleArm (color_scale_kernel.s), the ARM kernel btColorBufferScale
@ copies to the stack with its entry and runs. It scales count BGR555 colours by
@ scale / 256, at most 1.0, masking each channel in place.
@
@ Why ColorBufferScaleKernelCode is assembly:
@ It is arm_entry's bx pc (stub.inc), in front of ARM code compiled from C.
@ Why btColorBufferScale is assembly:
@ dma_stack_call runs adr r4, .Ldma_btColorBufferScale (stub.inc): alchemy-gcc
@ and old_agbcc print no Thumb adr.
.syntax unified
	.include "games/tla/src/system/stub.inc"

	@ The bytes btColorBufferScale copies: the entry's word and btColorBufferScaleArm's 30
	@ instructions. The link checks it (ld_script.ld).
	.equ ColorBufferScaleKernelSize, 124
	.global ColorBufferScaleKernelSize

	.section .text.kernel_entry,"ax",%progbits
	arm_entry ColorBufferScaleKernelCode

	.text
	dma_stack_call btColorBufferScale, ColorBufferScaleKernelCode, ColorBufferScaleKernelSize
