@ Why assembly: svc 11 and svc 25 are BIOS software interrupts.
.syntax unified
.text
	.thumb

.macro bios_call name, num, arg=
	.global \name
	.thumb_func
\name:
.ifnb \arg
	movs	r0, #\arg
.endif
	svc	\num
	bx	lr
.endm

	bios_call BiosCpuSet, 11
	bios_call BiosSoundBiasOff, 25, 0
	.2byte	0
	bios_call BiosSoundBiasOn, 25, 1
