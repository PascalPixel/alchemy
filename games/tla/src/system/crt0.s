@ Power-on entry point (`slEntry`), and unused resampler records after it that chain through bare
@ branches with no return.
@ Why slEntry is assembly:
@ Line 15, msr CPSR_fc, r0: GCC 2.95.2 has no msr or mrs pattern.
@ Why the resampler records are assembly:
@ Line 92, ldrsb ip, [sl], #2: GCC 2.95.2 post-increments an ldrsb only by 1.
	.syntax unified
	.include "games/common/sdk/hardware.inc"
	.section .text,"ax",%progbits
	.balign 4
	.arm
	.global slEntry
slEntry:
	mov	r0, #PSR_IRQ_MODE
	msr	CPSR_fc, r0
	ldr	sp, .L_irq_stack
	mov	r0, #PSR_SYS_MODE
	msr	CPSR_fc, r0
	ldr	sp, .L_sys_stack
	ldr	r1, .L_irq_handler_ptr
	add	r0, pc, #0x26c		@ IwramResidentRom (slIWRAMIRQMain in ROM)
	str	r0, [r1]
	ldr	r1, .L_sl_init
	mov	lr, pc
	bx	r1
	b	slEntry
.L_sys_stack:
	.4byte	SP_USR
.L_irq_stack:
	.4byte	SP_IRQ
.L_irq_handler_ptr:
	.4byte	BIOS_IRQ_VECTOR
.L_sl_init:
	.4byte	slInit

.L_resampler_records:
	mov	r2, #0
	mov	r4, #0
	b	.L_resampler_record_1
	.space	64, 0

.L_resampler_record_1:
	asrs	r4, ip, #24
	mulne	r4, r6, r4
	rors	ip, ip, #16
	asrs	r2, ip, #24
	mulne	r2, r6, r2
	asrs	ip, fp, #24
	mlane	r4, r1, ip, r4
	rors	fp, fp, #16
	asrs	ip, fp, #24
	mlane	r2, r1, ip, r2
	b	.L_resampler_record_2
	.space	32, 0

.L_resampler_record_2:
	and	r7, r7, r8
	add	r7, r7, r7, lsr #7
	asrs	r4, ip, #24
	mulne	r4, r6, r4
	add	r4, r4, r7, asr #19
	rors	ip, ip, #16
	asrs	r2, ip, #24
	mulne	r2, r6, r2
	rors	r7, r7, #16
	add	r2, r2, r7, asr #19
	asrs	ip, fp, #24
	mlane	r4, r1, ip, r4
	rors	fp, fp, #16
	asrs	ip, fp, #24
	mlane	r2, r1, ip, r2
	b	.L_resampler_record_3
	.space	12, 0

.L_resampler_record_3:
	.rept	2
	and	r7, r7, r8
	add	r7, r7, r7, lsr #7
	asrs	r4, ip, #24
	mulne	r4, r6, r4
	add	r4, r4, r7, asr #19
	rors	ip, ip, #16
	asrs	r2, ip, #24
	mulne	r2, r6, r2
	rors	r7, r7, #16
	add	r2, r2, r7, asr #19
	asrs	ip, fp, #24
	mlane	r4, r1, ip, r4
	rors	fp, fp, #16
	asrs	ip, fp, #24
	mlane	r2, r1, ip, r2
	ldrsb	ip, [sl], #2
	add	r2, r2, ip, lsl #21
	ldrsb	ip, [sl], #2
	add	r4, r4, ip, lsl #21
	.endr
