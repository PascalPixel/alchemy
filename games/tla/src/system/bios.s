@ Why assembly: each bios_call (lines 19, 20 and 21) runs svc (line 13): alchemy-gcc and
@ old_agbcc have no swi pattern.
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
