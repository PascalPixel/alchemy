@ IwramEntry emits 8-byte Thumb stubs into IWRAM: ldr r3, bx r3 and the target word.
@ Why __divsi3 to __umodsi3 are assembly:
@ Line 13, bx r3, after ldr r3 of a pool word: alchemy-gcc and old_agbcc print Thumb bx only in an
@ epilogue, on the return address in lr or a popped register, and jump through a register by mov pc.
.syntax unified
	.thumb

	.macro IwramEntry name, target
	.global \name
	.thumb_func
\name:
	ldr r3, 1f
	bx r3
1:
	.4byte \target
	.endm

	IwramEntry __divsi3, slIWRAMSignedDivide
	IwramEntry __udivsi3, slIWRAMUnsignedDivide
	IwramEntry __modsi3, slIWRAMSignedRemainder
	IwramEntry __umodsi3, slIWRAMUnsignedRemainder
