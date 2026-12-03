@ The IRQ dispatcher, which restores SPSR and the CPU modes, and the halt loop (`slHalt`).
@ Why slIWRAMIRQMain is assembly:
@ Line 27, mrs r0, SPSR: GCC 2.95.2 has no msr or mrs pattern.
@ Why .L_irq_return_thumb is assembly:
@ Line 59, bx pc: alchemy-gcc and old_agbcc never print bx pc in Thumb code. In its ARM part,
@ line 68, msr SPSR_fc, r0: GCC 2.95.2 has no msr or mrs pattern.
@ Why slHalt is assembly:
@ Line 76, svc 0x00030000: GCC 2.95.2 has no swi pattern.
	.syntax unified
	.section .text,"ax",%progbits
	.balign 4
	.arm

@ Test one IRQ bit in r1 and load its handler from IrqHandlers (linked
@ immediately after this object at `.L_irq_handlers`).
	.macro irq_check mask:req, slot:req
	ands	r0, r1, #\mask
	ldrne	ip, .L_irq_handlers + (\slot * 4)
	bne	.L_irq_dispatch
	.endm

	.global slIWRAMIRQMain
slIWRAMIRQMain:
	mov	r3, #0x04000000
	ldr	r2, [r3, #0x200]!
	ldrh	r1, [r3, #8]
	mrs	r0, SPSR
	push	{r0, r1, r2, r3, r4, r5, lr}
	mvns	r0, r1, lsl #31
	strhmi	r0, [r3, #8]
	and	r1, r2, r2, lsr #16
	irq_check 0x0002, 1		@ HBlank
	irq_check 0x0001, 0		@ VBlank
	irq_check 0x0004, 2		@ VCount
	irq_check 0x0040, 6		@ Timer3
	irq_check 0x0080, 7		@ Serial
	irq_check 0x0010, 4		@ Timer1
	irq_check 0x0020, 5		@ Timer2
	irq_check 0x1000, 12		@ Keypad
	ands	r0, r1, #0x2000		@ GamePak
	ldr	ip, .L_irq_handlers + (13 * 4)
.L_irq_dispatch:
	bic	r2, r2, r0
	mov	r1, #0x2000
	orr	r1, r1, #0xc4
	and	r1, r1, r2
	orr	r1, r1, r0, lsl #16
	str	r1, [r3]
	mrs	r3, CPSR
	bic	r3, r3, #0xdf
	orr	r3, r3, #0x1f
	msr	CPSR_fc, r3
	mov	r5, lr
	adr	lr, .L_irq_return_thumb + 1
	bx	ip
	.thumb
.L_irq_return_thumb:
	mov	lr, r5
	bx	pc
	.arm
	mrs	r3, CPSR
	bic	r3, r3, #0xdf
	orr	r3, r3, #0x92
	msr	CPSR_fc, r3
	pop	{r0, r1, r2, r3, r4, r5, lr}
	strh	r2, [r3]
	strh	r1, [r3, #8]
	msr	SPSR_fc, r0
	bx	lr
.L_irq_handlers:			@ IrqHandlers in irq_table.o(.data)

	.section .text.halt,"ax",%progbits
	.arm
	.global slHalt
slHalt:
	svc	0x00030000
	b	slHalt
