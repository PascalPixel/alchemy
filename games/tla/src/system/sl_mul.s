@ The 16.16 fixed-point multiply, resident in IWRAM (`slIWRAMMulFX`).
@ Its Thumb entry is arm_entry's bx pc (stub.inc); the reason below is for the ARM body.
@ Why slIWRAMMulFX is assembly:
@ Line 10, smull r2, r0, r1, r0: GCC 2.95.2 prints smull into a register pair, rN low and rN+1 high,
@ or for the high word alone with a scratch low word, but the orr (line 12) reads the low from r2.
	.include "games/tla/src/system/stub.inc"

	.section .text,"ax",%progbits
	arm_entry slIWRAMMulFX
	smull	r2, r0, r1, r0
	lsl	r0, r0, #16
	orr	r0, r0, r2, lsr #16
	bx	lr

