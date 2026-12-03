@ Integer division, resident in IWRAM (`slIWRAMSignedRemainder` through `slIWRAMUnsignedDivide`).
@ The divide core returns the quotient in r0 and the remainder in r1.
@ Each Thumb entry is the bx pc of arm_entry or arm_entry_fallthrough (stub.inc); the first four
@ reasons below are for the ARM bodies.
@ In ROM, the C library's divides (`__divsi3` to `__umodsi3`) are Thumb stubs into them, each
@ ldr r3, bx r3 and its target word (IwramEntry).
@ Why slIWRAMSignedRemainder is assembly:
@ Line 71, bmi .L_signed_rem_neg, its last instruction, falls into slIWRAMUnsignedRemainder:
@ GCC 2.95.2 ends a function with a return, or bl abort where a noreturn function can return.
@ Why slIWRAMUnsignedRemainder is assembly:
@ Line 72, arm_entry_fallthrough's andeq r4, r0, #120, 14 (stub.inc): as encodes a compiled
@ 0x1e00000 as #30, 12.
@ Why slIWRAMSignedDivide is assembly:
@ Line 80, bmi .L_signed_divide_neg, its last instruction, falls into slIWRAMUnsignedDivide:
@ GCC 2.95.2 ends a function with a return, or bl abort where a noreturn function can return.
@ Why slIWRAMUnsignedDivide is assembly:
@ Line 93, umulls r3, r0, r1, r3: GCC 2.95.2 prints umull, never umulls.
@ Why __divsi3 to __umodsi3 are assembly:
@ Line 136, bx r3, after ldr r3 of a pool word: alchemy-gcc and old_agbcc print Thumb bx only in an
@ epilogue, on the return address in lr or a popped register, and jump through a register by mov pc.
	.include "games/tla/src/system/stub.inc"

	.macro div_nibble shift:req, next:req
	rsbs	r3, r2, r1, lsr #\shift
	bcc	\next
	rsbs	r3, r2, r1, lsr #(\shift + 3)
	orrcs	r0, r0, #(1 << (\shift + 3))
	subcs	r1, r1, r2, lsl #(\shift + 3)
	rsbs	r3, r2, r1, lsr #(\shift + 2)
	orrcs	r0, r0, #(1 << (\shift + 2))
	subcs	r1, r1, r2, lsl #(\shift + 2)
	rsbs	r3, r2, r1, lsr #(\shift + 1)
	orrcs	r0, r0, #(1 << (\shift + 1))
	subcs	r1, r1, r2, lsl #(\shift + 1)
	rsbs	r3, r2, r1, lsr #\shift
	orrcs	r0, r0, #(1 << \shift)
	subcs	r1, r1, r2, lsl #\shift
	.endm

	.section .text,"ax",%progbits
	.arm
.L_signed_divide_neg:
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
.L_signed_rem_neg:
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

	arm_entry slIWRAMSignedRemainder
	orrs	r3, r0, r1
	bmi	.L_signed_rem_neg
	arm_entry_fallthrough slIWRAMUnsignedRemainder
	mov	ip, lr
	bl	slIWRAMUnsignedDivide
	mov	r0, r1
	bx	ip

	arm_entry slIWRAMSignedDivide
	orrs	r3, r0, r1
	bmi	.L_signed_divide_neg
	arm_entry_fallthrough slIWRAMUnsignedDivide
	mov	r2, r1
	mov	r1, r0
	mov	r0, #0
.L_divide_core:
	@ The dual-mode word again, with no Thumb caller: the fall-through above
	@ and the bcc and bl to .L_divide_core all run it as andeq.
	arm_entry_fallthrough
	cmp	r2, #0x4000
	bcs	.L_divide_16
	ldr	r3, .L_reciprocal_table
	ldr	r3, [r3, r2, lsl #2]
	umulls	r3, r0, r1, r3
	mulne	r3, r0, r2
	subne	r1, r1, r3
	bxne	lr
	mov	r0, r1
	mov	r1, #0
	bx	lr
.L_reciprocal_table:
	.4byte	SystemReciprocalTable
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
	rsbs	r3, r2, r1, lsr #3
	orrcs	r0, r0, #8
	subcs	r1, r1, r2, lsl #3
	rsbs	r3, r2, r1, lsr #2
	orrcs	r0, r0, #4
	subcs	r1, r1, r2, lsl #2
	rsbs	r3, r2, r1, lsr #1
	orrcs	r0, r0, #2
	subcs	r1, r1, r2, lsl #1
	rsbs	r3, r2, r1
	orrcs	r0, r0, #1
	subcs	r1, r1, r2
	bx	lr

	.section .text.rom,"ax",%progbits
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
