@ Power-on entry point (`slEntry`) and ROM reverb code templates copied into
@ IWRAM (`IwramSoundReverbCodes`).
@
@ The final 152-byte reverb code begins with four zeroing moves and a branch over a 132-byte
@ unused suffix; the DMA loader copies all 152 bytes into IwramSoundReverbCode.
@ Why slEntry is assembly:
@ Line 65, msr CPSR_fc, r0: GCC 2.95.2 has no msr or mrs pattern.
@ Why IwramSoundReverbCodes is assembly:
@ Line 90's reverb_mono_lane runs asrs r1, fp, #20 (line 18): GCC 2.95.2 never allocates fp, a
@ fixed register.
.syntax unified
	.include "games/common/sdk/hardware.inc"
.text
	.arm

@ Mono reverb lane (SOUND_REVERB_MONO): sums both channels into one value.
.macro reverb_mono_lane reg, rot=0
	asrs	r1, fp, #20
	bicpl	r1, r1, #31
	adds	r1, r1, ip, asr #20
	addmi	r1, r1, #32
	add	r1, r1, r1, asr #1
	add	\reg, r1, r1, lsl #16
.if \rot
	ror	fp, fp, #\rot
	ror	ip, ip, #\rot
.endif
.endm

@ Crossed reverb lane (SOUND_REVERB_CROSSED): crosses old L/R samples.
.macro reverb_crossed_lane reg, rot=0
	asrs	r7, fp, #19
	adds	r7, r7, ip, asr #20
	addmi	r7, r7, #48
	asrs	r6, ip, #19
	adds	r6, r6, fp, asr #20
	addmi	r6, r6, #48
	adds	\reg, r7, r6, lsl #16
.if \rot
	ror	fp, fp, #\rot
	ror	ip, ip, #\rot
.endif
.endm

@ Feedback reverb lane parameterized by mix/old shifts, rounding bias, and
@ channel feedback registers (normal, long, and the unused trailing variant).
.macro reverb_feedback_lane reg, shift_in, shift_fb, bias, fb1=fp, fb2=ip, rot=0
	asrs	r6, \reg, #\shift_in
	adds	r6, r6, \fb1, asr #\shift_fb
	addmi	r6, r6, #\bias
	ror	\reg, \reg, #16
	asrs	r7, \reg, #\shift_in
	adds	r7, r7, \fb2, asr #\shift_fb
	addmi	r7, r7, #\bias
	adds	\reg, r7, r6, lsl #16
.if \rot
	ror	fp, fp, #\rot
	ror	ip, ip, #\rot
.endif
.endm

	.global slEntry
slEntry:
	mov	r0, #PSR_IRQ_MODE
	msr	CPSR_fc, r0
	ldr	sp, .Lirq_stack
	mov	r0, #PSR_SYS_MODE
	msr	CPSR_fc, r0
	ldr	sp, .Luser_stack
	ldr	r1, .Lirq_vector
	add	r0, pc, #908		@ IwramResidentRom (slIWRAMIRQMain in ROM)
	str	r0, [r1]
	ldr	r1, .Lsl_init
	mov	lr, pc
	bx	r1
	b	slEntry
.Luser_stack:
	.4byte	SP_USR
.Lirq_stack:
	.4byte	SP_IRQ
.Lirq_vector:
	.4byte	BIOS_IRQ_VECTOR
.Lsl_init:
	.4byte	slInit

@ Five 152-byte reverb templates copied to `IwramSoundReverbCode` by
@ `slSoundLoadReverbCode`: mono, crossed, normal, long, and none.
	.global IwramSoundReverbCodes
IwramSoundReverbCodes:
	reverb_mono_lane r4, 16
	reverb_mono_lane r2, 8
	reverb_mono_lane r3, 16
	reverb_mono_lane r1
	b	.Lreverb_crossed
	.rept	7
	nop
	.endr

.Lreverb_crossed:
	reverb_crossed_lane r4, 16
	reverb_crossed_lane r2, 8
	reverb_crossed_lane r3, 16
	reverb_crossed_lane r1
	b	.Lreverb_normal
	.rept	3
	nop
	.endr

.Lreverb_normal:
	reverb_feedback_lane r4, 18, 19, 40, fp, ip, 16
	reverb_feedback_lane r2, 18, 19, 40, fp, ip, 8
	reverb_feedback_lane r3, 18, 19, 40, fp, ip, 16
	reverb_feedback_lane r1, 18, 19, 40, fp, ip

.Lreverb_long:
	reverb_feedback_lane r4, 19, 18, 72, fp, ip, 16
	reverb_feedback_lane r2, 19, 18, 72, fp, ip, 8
	reverb_feedback_lane r3, 19, 18, 72, fp, ip, 16
	reverb_feedback_lane r1, 19, 18, 72, fp, ip

.Lreverb_none:
	mov	r1, #0
	mov	r2, #0
	mov	r3, #0
	mov	r4, #0
	b	.Lreverb_end
@ Unused 132-byte suffix inside the 5th reverb slot (skipped by the branch
@ above; copied with it into IWRAM).
	adds	r7, r7, fp, asr #18
	addmi	r7, r7, #64
	adds	r4, r7, r6, lsl #16
	ror	fp, fp, #16
	ror	ip, ip, #16
	reverb_feedback_lane r2, 19, 18, 64, ip, fp, 8
	reverb_feedback_lane r3, 19, 18, 64, ip, fp, 16
	reverb_feedback_lane r1, 19, 18, 64, ip, fp
.Lreverb_end:
