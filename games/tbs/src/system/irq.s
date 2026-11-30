@ The IRQ dispatcher, which restores SPSR and the CPU modes.
@ Why syIWRAMIRQMain is assembly:
@ Line 25, mrs r0, SPSR: GCC 2.95.2 has no msr or mrs pattern; its .L_irq_return also has
@ mrs r3, CPSR (line 55).
@ Why IwramIrqModeWord is assembly:
@ Line 60, msr CPSR_fc, r3: GCC 2.95.2 has no msr or mrs pattern.
.syntax unified
.text
	.arm
	.balign 4

@ Test one IRQ bit in r1 and load its handler from IrqHandlers (linked
@ immediately after this object at `.L_irq_handlers`).
.macro irq_check mask, slot
	ands	r0, r1, #\mask
	ldrne	ip, .L_irq_handlers + (\slot * 4)
	bne	.L_irq_dispatch
.endm

	.global syIWRAMIRQMain
syIWRAMIRQMain:
	mov	r3, #0x04000000
	ldr	r2, [r3, #0x200]!
	ldrh	r1, [r3, #8]
	mrs	r0, SPSR
	push	{r0, r1, r2, r3, r4, r5, lr}
	mov	r0, #1
	strh	r0, [r3, #8]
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
	strh	r0, [r3, #2]
	mov	r1, #0x20c0
	bic	r2, r2, r0
	and	r1, r1, r2
	strh	r1, [r3]
	mrs	r3, CPSR
	bic	r3, r3, #0xdf
	orr	r3, r3, #0x1f
	msr	CPSR_fc, r3
	mov	r5, lr
	adr	lr, .L_irq_return
	bx	ip
.L_irq_return:
	mov	lr, r5
	mrs	r3, CPSR
	bic	r3, r3, #0xdf
	.global IwramIrqModeWord
IwramIrqModeWord:
	orr	r3, r3, #0x92
	msr	CPSR_fc, r3
	pop	{r0, r1, r2, r3, r4, r5, lr}
	strh	r2, [r3]
	strh	r1, [r3, #8]
	msr	SPSR_fc, r0
	bx	lr
.L_irq_handlers:			@ IrqHandlers in irq_table.o(.data)
