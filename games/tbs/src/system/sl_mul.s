@ The 16.16 fixed-point multiply, resident in IWRAM (`slIWRAMMulFXReturnIp`, `slIWRAMMulFX`).
@ Why slIWRAMMulFXReturnIp is assembly:
@ Not shown to be assembly; C still to be written. May prove it: it returns through
@ add ip, ip, #1; bx ip.
@ Why slIWRAMMulFX is assembly:
@ Not shown to be assembly; C still to be written. May prove it: the orr reads the low half that
@ smull r2, r0 leaves in r2.
.syntax unified
.text
	.arm

	.global slIWRAMMulFXReturnIp
slIWRAMMulFXReturnIp:
	smull	r2, r0, r1, r0
	lsl	r0, r0, #16
	orr	r0, r0, r2, lsr #16
	add	ip, ip, #1
	bx	ip

	.global slIWRAMMulFX
slIWRAMMulFX:
	smull	r2, r0, r1, r0
	lsl	r0, r0, #16
	orr	r0, r0, r2, lsr #16
	bx	lr
