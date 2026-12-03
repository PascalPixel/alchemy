@ The 16.16 fixed-point multiply, resident in IWRAM (`slIWRAMMulFXReturnIp`, `slIWRAMMulFX`).
@ Why slIWRAMMulFXReturnIp and slIWRAMMulFX are assembly:
@ Lines 12 and 20, smull r2, r0, r1, r0: GCC 2.95.2 prints smull into a register pair, rN low and
@ rN+1 high, or for the high word alone with a scratch low word, but each orr (lines 14 and 22)
@ reads the low from r2.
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
