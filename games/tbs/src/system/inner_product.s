@ Why assembly: line 7, smlal r12, r0, r2, r3: GCC 2.95.2 has no smlal or umlal pattern.
.syntax unified
	.arm
	.global RelocatedInnerProduct
RelocatedInnerProduct:
	smull	r12, r0, r1, r0
	smlal	r12, r0, r2, r3
	ldmia	sp, {r2, r3}
	smlal	r12, r0, r2, r3
	lsl	r0, r0, #16
	orr	r0, r0, r12, lsr #16
	bx	lr
