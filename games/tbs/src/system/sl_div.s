@ Integer division, resident in IWRAM (`slIWRAMSignedDivide` through `slIWRAMUnsignedDivide`).
@ The divide core returns the quotient in r0 and the remainder in r1.
@ In ROM, the C library's divides (`__divsi3` to `__umodsi3`) are Thumb stubs into them, each
@ ldr r3, bx r3 and its target word (IwramEntry).
@ Why slIWRAMSignedDivide is assembly:
@ Not shown to be assembly; C still to be written. May prove it: it calls into .L_divide_core,
@ branches by bcc on the carry of lsrs and returns by bx ip.
@ Why slIWRAMSignedRemainder is assembly:
@ Not shown to be assembly; C still to be written. May prove it: it calls into .L_divide_core and
@ reads its r1 result.
@ Why slIWRAMUnsignedRemainder is assembly:
@ Not shown to be assembly; C still to be written. May prove it: it reads the divide's r1 result
@ and returns by bx ip.
@ Why slIWRAMUnsignedDivide is assembly:
@ Not shown to be assembly; C still to be written. May prove it: its callers enter .L_divide_core
@ partway through it.
@ Why __divsi3 to __umodsi3 are assembly:
@ Line 114, bx r3, after ldr r3 of a pool word: alchemy-gcc and old_agbcc print Thumb bx only in an
@ epilogue, on the return address in lr or a popped register, and jump through a register by mov pc.
.syntax unified
.text
	.arm

.macro div_step shift
	rsbs	r3, r2, r1, lsr #\shift
	orrcs	r0, r0, #(1 << \shift)
	subcs	r1, r1, r2, lsl #\shift
.endm

.macro div_nibble shift, skip_label
	rsbs	r3, r2, r1, lsr #\shift
	bcc	\skip_label
	div_step (\shift + 3)
	div_step (\shift + 2)
	div_step (\shift + 1)
	div_step \shift
.endm

	.global slIWRAMSignedDivide
slIWRAMSignedDivide:
	eor	ip, r0, r1
	movs	r2, r1
	rsbmi	r2, r2, #0
	movs	r1, r0
	rsbmi	r1, r1, #0
	lsrs	r0, ip, #32
	bcc	.L_divide_core
	mov	ip, lr
	bl	.L_divide_core
	rsb	r0, r0, #0
	bx	ip

	.global slIWRAMSignedRemainder
slIWRAMSignedRemainder:
	stmfd	sp!, {lr}
	eor	ip, r0, r1
	movs	r2, r1
	rsbmi	r2, r2, #0
	movs	r1, r0
	rsbmi	r1, r1, #0
	mov	r0, #0
	bl	.L_divide_core
	mov	r0, r1
	movs	ip, ip
	rsbmi	r0, r0, #0
	ldmfd	sp!, {lr}
	bx	lr

	.global slIWRAMUnsignedRemainder
slIWRAMUnsignedRemainder:
	mov	ip, lr
	bl	slIWRAMUnsignedDivide
	mov	r0, r1
	bx	ip

	.global slIWRAMUnsignedDivide
slIWRAMUnsignedDivide:
	mov	r2, r1
	mov	r1, r0
	mov	r0, #0
.L_divide_core:
	div_nibble 28, .L_divide_24
.L_divide_24:
	div_nibble 24, .L_divide_20
.L_divide_20:
	div_nibble 20, .L_divide_16
.L_divide_16:
	div_nibble 16, .L_divide_12
.L_divide_12:
	div_nibble 12, .L_divide_8
.L_divide_8:
	div_nibble 8, .L_divide_4
.L_divide_4:
	div_nibble 4, .L_divide_low
.L_divide_low:
	rsbs	r3, r2, r1
	bxcc	lr
	div_step 3
	div_step 2
	div_step 1
	rsbs	r3, r2, r1
	orrcs	r0, r0, #1
	subcs	r1, r1, r2
	bx	lr

.section .text.rom,"ax",%progbits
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
