@ Three ARM tail jumps that share one literal pool, placed after the last.
@ Why fdTrigAtanStubArm to fdFixedDivStubArm are assembly:
@ Not shown to be assembly; C still to be written. May prove it: each is a tail jump by bx r4,
@ and all three load from the one pool.
.syntax unified
	.arm
	.global fdTrigAtanStubArm
fdTrigAtanStubArm:
	ldr	r4, .L_Trig_Atan
	bx	r4
	.global fdMathSqrtStubArm
fdMathSqrtStubArm:
	ldr	r4, .L_IwramSqrt
	bx	r4
	.global fdFixedDivStubArm
fdFixedDivStubArm:
	ldr	r4, .L_IwramDivFX
	bx	r4
.L_Trig_Atan:
	.4byte	syAtan
.L_IwramSqrt:
	.4byte	syIWRAMSquart
.L_IwramDivFX:
	.4byte	syIWRAMDivFX
