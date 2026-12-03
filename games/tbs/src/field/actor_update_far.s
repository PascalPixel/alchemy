@ Three ARM tail jumps that share one literal pool, placed after the last.
@ Why fdTrigAtanStubArm to fdFixedDivStubArm are assembly:
@ Lines 10, 14 and 18, bx r4, after ldr r4 of a pool word: GCC 2.95.2 jumps through a register by
@ mov pc, and prints bx only after mov lr, pc in a call, or in a return on lr or a popped ip.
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
	.4byte	slAtan
.L_IwramSqrt:
	.4byte	slIWRAMSquart
.L_IwramDivFX:
	.4byte	slIWRAMDivFX
