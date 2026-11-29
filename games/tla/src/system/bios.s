@ Why assembly: svc 11 and svc 25 are BIOS software interrupts.
	.syntax unified

	.macro bios_call name:req, number:req, arg=
	.balign 4, 0
	.global \name
	.thumb_func
\name:
	.ifnb \arg
	movs	r0, #\arg
	.endif
	svc	\number
	bx	lr
	.endm

	.section .text,"ax",%progbits
	.thumb
	bios_call BiosCpuSet, 11
	bios_call BiosSoundBiasOff, 25, 0
	bios_call BiosSoundBiasOn, 25, 1
	.balign 4, 0
