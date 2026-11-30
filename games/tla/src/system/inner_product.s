@ Why assembly: line 8, smlal ip, r0, r2, r3: GCC 2.95.2 has no smlal pattern. Its Thumb entry is
@ arm_entry's bx pc (stub.inc).
	.include "games/tla/src/system/stub.inc"

	.section .text,"ax",%progbits
	arm_entry RelocatedInnerProduct
	smull	ip, r0, r1, r0
	smlal	ip, r0, r2, r3
	ldm	sp, {r2, r3}
	smlal	ip, r0, r2, r3
	lsl	r0, r0, #16
	orr	r0, r0, ip, lsr #16
	bx	lr
