@ IwramEntry emits 8-byte Thumb stubs into IWRAM: ldr r3, bx r3 and the target word.
@ Why __divsi3 to __umodsi3 are assembly:
@ Not shown to be assembly; C still to be written. May prove it: each is a tail jump by bx r3 to a
@ pool address (lines 12-13), and alchemy-gcc's Thumb bx only returns.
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

	IwramEntry __divsi3, syIWRAMSignedDivide
	IwramEntry __udivsi3, syIWRAMUnsignedDivide
	IwramEntry __modsi3, syIWRAMSignedRemainder
	IwramEntry __umodsi3, syIWRAMUnsignedRemainder
