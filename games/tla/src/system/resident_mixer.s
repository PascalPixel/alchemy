@ PC-relative stores patch instruction templates into the mix and block loops and swap the VBlank
@ render loop's dither branch, and addne pc, lr, #8 returns past its caller's next two instructions.
@ Why IwramSoundMixEntry is assembly:
@ Line 66, tst r0, r6: alchemy-gcc has no Thumb tst; old_agbcc's tstsi prints cmp. Other tells: in
@ ARM, umlal r1, r0, r4, r8 (line 202), for which GCC 2.95.2 has no pattern; addne pc, lr, #8 (line
@ 339), as it adds into pc only for -fpic; ldm r0!, {r6, r7, r9, sl} (line 386), as it writes back
@ only lists that start at r0, and register pairs; and in Thumb, adr r5, .L_render_count (line 437).
@ Why IwramSoundRenderVBlank is assembly:
@ Line 521, ldrsb fp, [r5, r3]!: GCC 2.95.2 never writes back an ldrsb by a register. Its Thumb
@ entry is arm_entry's bx pc (stub.inc).
	.include "games/tla/src/system/stub.inc"
	.include "games/common/sdk/sound/sound_info.inc"

	.macro mix_lane acc:req, first=0
	.if \first
	mul	r9, r7, ip
.L_mix_lanes_patch_start:
	.else
	mulne	r9, r7, ip
	.endif
	.4byte	0xfedcba98, 0xfedcba98			@ patched at runtime from .L_mix_templates
	mlane	\acc, fp, r9, \acc
	.4byte	0xfedcba98, 0xfedcba98, 0xfedcba98, 0xfedcba98	@ patched at runtime
	bic	r7, r7, r2, asr #1
	.endm

	.macro block_lane acc:req
	nop
	nop
	mlane	\acc, fp, r6, \acc
	.endm

	.macro synth_pulse_lane acc:req
	cmp	r7, r6
	addcc	\acc, \acc, fp, lsl #6
	subcs	\acc, \acc, fp, lsl #6
	adds	r7, r7, r4, lsl #3
	.endm

	.macro synth_saw_lane acc:req
	adds	r7, r7, r4, lsl #3
	rsb	r9, ip, r7, lsr #24
	lsl	r6, r7, #1
	sub	r9, r9, r6, lsr #27
	adds	r2, r9, r2, asr #1
	mlane	\acc, fp, r2, \acc
	.endm

	.macro synth_triangle_lane acc:req
	adds	r7, r7, r4, lsl #3
	rsbpl	r9, r6, r7, asr #23
	submi	r9, ip, r7, lsr #23
	mla	\acc, fp, r9, \acc
	.endm

	.section .text,"ax",%progbits
	.balign 4
	.thumb
	.global IwramSoundMixEntry
	.thumb_func
IwramSoundMixEntry:
	str	r0, [sp, #4]
	ldr	r3, [r4, #SC_SAMPLE]
	ldrb	r6, [r4, #SC_STATE]
	movs	r0, #199
	tst	r0, r6
	beq.n	.L_audio_skip_channel
	lsls	r0, r6, #25
	bcc.n	.L_audio_envelope
	bmi.n	.L_audio_stop_channel
	movs	r6, #3
	adds	r0, r3, #0
	adds	r0, #WAVE_DATA
	str	r0, [r4, #SC_NEXT_SAMPLE]
	ldr	r0, [r3, #WAVE_SIZE]
	str	r0, [r4, #SC_SAMPLES_LEFT]
	movs	r5, #0
	strb	r5, [r4, #SC_LEVEL]
	str	r5, [r4, #SC_SAMPLE_FRACTION]
	ldrb	r2, [r3, #WAVE_STATUS_HI]
	lsrs	r0, r2, #6
	beq.n	.L_audio_attack
	movs	r0, #16
	orrs	r6, r0
	b.n	.L_audio_attack
.L_audio_envelope:
	ldrb	r5, [r4, #SC_LEVEL]
	lsls	r0, r6, #29
	bpl.n	.L_audio_release
	ldrb	r0, [r4, #SC_ECHO_LENGTH]
	subs	r0, #1
	strb	r0, [r4, #SC_ECHO_LENGTH]
	bhi.n	.L_audio_volume
.L_audio_stop_channel:
	movs	r0, #0
	strb	r0, [r4, #SC_STATE]
.L_audio_skip_channel:
	b.n	.L_mix_next_channel
.L_audio_release:
	lsls	r0, r6, #25
	bpl.n	.L_audio_decay
	ldrb	r0, [r4, #SC_RELEASE]
	subs	r0, #255
	subs	r0, #1
	adds	r5, r5, r0
	bmi.n	.L_audio_echo
	ldrb	r0, [r4, #SC_ECHO_LEVEL]
	cmp	r5, r0
	bhi.n	.L_audio_volume
.L_audio_echo:
	ldrb	r5, [r4, #SC_ECHO_LEVEL]
	cmp	r5, #0
	beq.n	.L_audio_stop_channel
	movs	r0, #4
	orrs	r6, r0
	b.n	.L_audio_store_status
.L_audio_decay:
	movs	r2, #3
	ands	r2, r6
	cmp	r2, #2
	bne.n	.L_audio_attack_check
	ldrb	r0, [r4, #SC_DECAY]
	muls	r5, r0
	lsrs	r5, r5, #8
	ldrb	r0, [r4, #SC_SUSTAIN]
	cmp	r5, r0
	bhi.n	.L_audio_volume
	adds	r5, r0, #0
	beq.n	.L_audio_echo
	b.n	.L_audio_next_phase
.L_audio_attack_check:
	cmp	r2, #3
	bne.n	.L_audio_volume
.L_audio_attack:
	ldrb	r0, [r4, #SC_ATTACK]
	adds	r5, r5, r0
	cmp	r5, #255
	bcc.n	.L_audio_store_status
	movs	r5, #255
.L_audio_next_phase:
	subs	r6, #1
.L_audio_store_status:
	strb	r6, [r4, #SC_STATE]
.L_audio_volume:
	strb	r5, [r4, #SC_LEVEL]
	lsrs	r0, r5, #3
	adds	r5, r5, r0
	ldrb	r0, [r4, #SC_OUT_RIGHT]
	muls	r0, r5
	lsrs	r0, r0, #9
	mov	sl, r0
	ldrb	r0, [r4, #SC_OUT_LEFT]
	muls	r0, r5
	lsrs	r0, r0, #9
	mov	fp, r0
	movs	r0, #16
	ands	r0, r6
	beq.n	.L_audio_loop_length
	adds	r3, #WAVE_LOOP_START
	ldmia	r3!, {r0, r1}
	adds	r3, r0, r3
	str	r3, [sp, #12]
	subs	r0, r1, r0
.L_audio_loop_length:
	str	r0, [sp, #16]
	ldr	r5, .L_mix_workspace_ptr
	ldr	r2, [r4, #SC_SAMPLES_LEFT]
	ldr	r3, [r4, #SC_NEXT_SAMPLE]
	ldrb	r0, [r4, #SC_KIND]
	adr	r1, .L_mix_arm
	bx	r1
.L_mix_workspace_ptr:
	.4byte	IwramSoundMixWorkspace
	.4byte	0x00000000

	.arm
.L_mix_arm:
	mov	r8, #0x210
	orrs	fp, sl, fp, lsl #16
	beq	.L_mix_skip_channel
	ldr	r6, .L_active_channels
	add	r6, r6, #1
	str	r6, .L_active_channels
	tst	r0, #8
	bne	.L_mix_block
	push	{r4, r9, ip}
	movs	r2, r2
	orreq	r0, r0, #64
	strbeq	r0, [r4, #SC_KIND]
	add	r4, r4, #SC_SAMPLE_FRACTION
	ldm	r4, {r7, lr}
	mul	r4, ip, lr
	ldrsb	r6, [r3], #1
	ldrsb	ip, [r3]
	ands	r0, r0, #64
	bne	.L_synth_wave
	sub	ip, ip, r6
	lsrs	fp, fp, #1
	adc	fp, fp, #0x8000
	bic	fp, fp, #0xff00
	mov	r1, r7
	umlal	r1, r0, r4, r8
	lsr	r1, r1, #23
	orr	r0, r1, r0, lsl #9
	cmp	r2, r0
	ble	.L_mix_interpolated
	sub	r2, r2, r0
	ldr	sl, .L_stack_floor
	add	sl, sl, r0
	cmp	sl, sp
	add	sl, r3, r0
	adr	r9, .L_saved_mix_state
	stm	r9, {r2, sl, sp}
	cmpcc	r0, #0x400
	bcs	.L_pick_kernel
	bic	r1, r3, #3
	mov	r9, #0x4000000
	add	r9, r9, #212
	add	r0, r0, #7
	lsr	r0, r0, #2
	sub	sp, sp, r0, lsl #2
	and	r3, r3, #3
	add	r3, r3, sp
	orr	lr, r0, #0x84000000
	stm	r9, {r1, sp, lr}
.L_pick_kernel:
	subs	r4, r4, #0x800000
	lslpl	fp, fp, #1
	adr	r0, .L_mix_templates
	addpl	r0, r0, #24
	subspl	r4, r4, #0x800000
	addpl	r0, r0, #24
	addpl	r4, r4, #0x800000
	ldr	r2, .L_template_cache
	cmp	r0, r2
	beq	.L_kernel_ready
	str	r0, .L_template_cache
	ldm	r0, {r0, r1, r2, r8, r9, sl}
	adr	lr, .L_mix_lanes_patch_start
.L_patch_kernel:
	stm	lr, {r0, r1}
	add	lr, lr, #152
	stm	lr, {r0, r1}
	sub	lr, lr, #140
	stm	lr, {r2, r8, r9, sl}
	add	lr, lr, #152
	stm	lr, {r2, r8, r9, sl}
	sub	lr, lr, #128
	adds	r5, r5, #0x40000000
	bcc	.L_patch_kernel
	mov	r8, #0x210
.L_kernel_ready:
	mov	r2, #0xff000000
@ Each 0xfedcba98 run in mix_lane is an instruction slot the patch loop fills.
.L_mix_eight:
	ldm	r5, {r0, r1, sl, lr}
	mix_lane r0, 1
	mix_lane r1
	mix_lane sl
	mix_lane lr
	stmia	r5!, {r0, r1, sl, lr}
	ldm	r5, {r0, r1, sl, lr}
	mix_lane r0
	mix_lane r1
	mix_lane sl
	mix_lane lr
	stmia	r5!, {r0, r1, sl, lr}
	subs	r8, r8, #8
	bgt	.L_mix_eight
	adr	ip, .L_saved_mix_state
	ldm	ip, {r2, r3, sp}
	b	.L_mix_done

@ r2, sl and sp as stm r9, {r2, sl, sp} saved them; ldm ip reloads them.
.L_saved_mix_state:
	.4byte	0, 0, 0
.L_stack_floor:
	.4byte	0x03007900
.L_template_cache:
	.4byte	0

@ Three six-instruction templates copied into the mix_lane slots above.
.L_mix_templates:
	asr	r9, r9, #22
	adds	r9, r9, r6, lsl #1
	adds	r7, r7, r4
	addpl	r6, ip, r6
	ldrsbpl	ip, [r3, #1]!
	subspl	ip, ip, r6

	adds	r9, r6, r9, asr #23
	add	r6, ip, r6
	adds	r7, r7, r4
	ldrsbpl	r6, [r3, #1]!
	ldrsb	ip, [r3, #1]!
	subs	ip, ip, r6

	adds	r9, r6, r9, asr #23
	add	r7, r7, r4
	add	r3, r3, r7, lsr #23
	ldrsb	r6, [r3]
	ldrsb	ip, [r3, #1]!
	subs	ip, ip, r6

.L_mix_interpolated:
	add	r5, r5, r8, lsl #2
.L_interpolate_sample:
	mul	r9, r7, ip
	asr	r9, r9, #22
	adds	r9, r9, r6, lsl #1
	ldrne	r0, [r5, -r8, lsl #2]
	mlane	r0, fp, r9, r0
	strne	r0, [r5, -r8, lsl #2]
	add	r7, r7, r4
	lsrs	r9, r7, #23
	beq	.L_interpolate_next
	subs	r2, r2, r7, lsr #23
	blle	.L_refill_interpolated
	subs	r9, r9, #1
	addeq	r6, ip, r6
	ldrsbne	r6, [r3, r9]!
	ldrsb	ip, [r3, #1]!
	sub	ip, ip, r6
	bic	r7, r7, #0x3f800000
.L_interpolate_next:
	subs	r8, r8, #1
	bgt	.L_interpolate_sample
.L_mix_done:
	sub	r3, r3, #1
	pop	{r4, r9, ip}
	str	r7, [r4, #SC_SAMPLE_FRACTION]
	b	.L_save_channel
.L_refill_interpolated:
	add	r3, sp, #24
	ldm	r3, {r3, r6}
	cmp	r6, #0
	rsbne	r9, r2, #0
	addne	r2, r6, r2
	addne	pc, lr, #8
	pop	{r4, r9, ip}
	b	.L_end_channel
.L_refill_block:
	ldr	r2, [sp, #24]
	movs	r6, r2
	ldrne	r3, [sp, #20]
	bxne	lr
	pop	{r4, r9}
.L_end_channel:
	strb	r6, [r4, #SC_STATE]
	b	.L_mix_skip_channel

@ Sample-unpacking instruction templates copied into the block_lane nop slots.
.L_block_unpack_table:
	lsls	r6, sl, #24
	asrs	r6, r6, #24
	lsls	r6, sl, #16
	asrs	r6, r6, #24
	lsls	r6, sl, #8
	asrs	r6, r6, #24
	asrs	r6, sl, #24
	ldm	r3!, {sl}
	lsls	r6, sl, #24
	asrs	r6, r6, #24
	lsls	r6, sl, #16
	asrs	r6, r6, #24
	lsls	r6, sl, #8
	asrs	r6, r6, #24
	@ Authentic unreachable word at the end of the unpack table.
	pop	{r4, r9, ip}

.L_mix_block:
	push	{r4, r9}
.L_block_loop:
	mov	lr, r2
	cmp	r2, r8
	movgt	lr, r8
	sub	lr, lr, #1
	lsrs	lr, lr, #2
	beq	.L_block_tail
	sub	r8, r8, lr, lsl #2
	sub	r2, r2, lr, lsl #2
	adr	r1, .L_block_patch_start
	adr	r0, .L_block_unpack_table
	lsl	r9, r3, #30
	add	r0, r0, r9, lsr #27
	ldm	r0!, {r6, r7, r9, sl}
	stm	r1, {r6, r7}
	add	r1, r1, #12
	stm	r1, {r9, sl}
	add	r1, r1, #12
	ldm	r0, {r6, r7, r9, sl}
	stm	r1, {r6, r7}
	add	r1, r1, #12
	stm	r1, {r9, sl}
	ldm	r3!, {sl}
.L_block_four:
	ldm	r5, {r0, r1, r7, r9}
.L_block_patch_start:
	block_lane r0
	block_lane r1
	block_lane r7
	block_lane r9
	stmia	r5!, {r0, r1, r7, r9}
	subs	lr, lr, #1
	bne	.L_block_four
	sub	r3, r3, #4
.L_block_tail:
	mov	r1, #4
.L_block_single:
	ldr	r0, [r5]
	ldrsb	r6, [r3], #1
	mla	r0, fp, r6, r0
	str	r0, [r5], #4
	subs	r2, r2, #1
	bleq	.L_refill_block
	subs	r1, r1, #1
	bgt	.L_block_single
	subs	r8, r8, #4
	bgt	.L_block_loop
	pop	{r4, r9}
.L_save_channel:
	str	r2, [r4, #SC_SAMPLES_LEFT]
	str	r3, [r4, #SC_NEXT_SAMPLE]
.L_mix_skip_channel:
	adr	r0, .L_mix_next_channel + 1
	bx	r0

	.thumb
.L_mix_next_channel:
	ldr	r0, [sp, #4]
	subs	r0, #1
	ble.n	.L_channels_done
	adds	r4, #SC_SIZE
	b.n	IwramSoundMixEntry
.L_channels_done:
	pop	{r4, r5, r6}
	adr	r5, .L_render_count
	stmia	r5!, {r4, r6}
	add	sp, #16
	pop	{r0, r1, r2, r3, r5, r6, r7}
	mov	r8, r0
	mov	r9, r1
	mov	sl, r2
	mov	fp, r3
	movs	r0, #0
	pop	{pc}

	.balign 4
.L_active_channels:
	.4byte	0
.L_render_count:
	.4byte	0
.L_render_output:
	.4byte	0
	.4byte	0
.L_render_prev_output:
	.4byte	MixerPcmBuffer
.L_render_reverb_delay:
	.4byte	0x000000b0
.L_render_tail_count:
	.4byte	0
.L_reverb_coef_a:
	.4byte	0xfff80035
.L_reverb_coef_b:
	.4byte	0x0034fff8

	arm_entry IwramSoundRenderVBlank
	push	{r5, r6, r7, r8, r9, sl, fp, lr}
	ldr	r1, .L_active_channels
	tst	r1, #12
	lsl	r1, r1, #4
	str	r1, .L_active_channels
	ldrne	r1, .L_render_bgt_no_dither
	ldreq	r1, .L_render_bgt_dither
	str	r1, .L_render_loop_branch
	ldr	r0, .L_render_workspace_ptr
	ldr	r1, .L_render_count
	ldr	r9, .L_render_reverb_delay
	ldr	r5, .L_render_output
	mov	r8, #0xff000000
	orr	r8, r8, r8, lsr #16
	and	lr, r8, r8, lsl #7
	mov	r3, #0xc60
	ldr	sl, .L_render_prev_output
	str	r5, .L_render_prev_output
	rsb	r2, r9, r1
	movs	r9, r9
	moveq	r2, #0
	moveq	r9, r1
	add	sl, sl, r2, lsl #1
	str	r2, .L_render_tail_count
	ldr	r1, .L_reverb_coef_a
	ldr	r6, .L_reverb_coef_b
	ldm	r0, {r2, r4}
.L_render_pair:
	add	r2, r2, lr, lsr #9
	add	r4, r4, lr, lsr #9
.L_render_check_clip:
	eor	ip, r2, r2, lsl #1
	ands	ip, ip, lr
	eoreq	ip, r4, r4, lsl #1
	andseq	ip, ip, lr
	bne	.L_normalize_pair
.L_render_output_pair:
	and	ip, r2, lr
	add	ip, r2, ip, lsr #9
	sub	r2, ip, lr, lsr #9
	and	ip, r8, ip, ror #15
	and	r7, r8, r2, ror #15
	orr	ip, r7, ip, lsr #8
	and	fp, r4, lr
	add	fp, r4, fp, lsr #9
	sub	r4, fp, lr, lsr #9
	and	fp, r8, fp, ror #15
	and	r7, r8, r4, ror #15
	orr	r7, r7, fp, lsr #8
	ldrsb	r2, [r5]
	mul	r2, r1, r2
	ldrsb	r4, [r5, #2]
	mul	r4, r1, r4
	ldrsb	fp, [r5, r3]!
	mla	r2, r6, fp, r2
	ldrsb	fp, [r5, #2]!
	mla	r4, r6, fp, r4
	strh	r7, [r5], #-2
	strh	ip, [r5], -r3
	bic	r7, r7, #255
	bic	r7, r7, #0xff00
	orr	r7, r7, ip, lsr #16
	str	r7, [r5], #4
	and	r7, r7, r8
	add	r7, r7, r7, lsr #7
	add	r4, r4, r7, asr #19
	rors	r7, r7, #16
	add	r2, r2, r7, asr #19
	ldrsb	fp, [sl], #2
	add	r2, r2, fp, lsl #21
	ldrsb	fp, [sl], #2
	add	r4, r4, fp, lsl #21
	stmia	r0!, {r2, r4}
	subs	r9, r9, #2
.L_render_reload:
	ldmgt	r0, {r2, r4}
.L_render_loop_branch:
	bgt	.L_render_pair
	ldr	r2, .L_render_tail_count
	cmp	r2, #0
	strgt	r9, .L_render_tail_count
	ldrgt	sl, .L_render_prev_output
	movgt	r9, r2
	bgt	.L_render_reload
	pop	{r5, r6, r7, r8, r9, sl, fp, lr}
	bx	lr
.L_render_bgt_no_dither:
	.4byte	0xca000000 | (((.L_render_check_clip - (.L_render_loop_branch + 8)) >> 2) & 0x00ffffff)
.L_render_bgt_dither:
	.4byte	0xca000000 | (((.L_render_pair - (.L_render_loop_branch + 8)) >> 2) & 0x00ffffff)
.L_normalize_sample:
	ror	r7, ip, #16
	adds	r7, r7, r7
	bvc	.L_normalize_high
	orr	ip, ip, #0x4000
	bic	ip, ip, #0x3fc0
	submi	ip, ip, #64
.L_normalize_high:
	adds	r7, ip, ip
	bxvc	lr
	orr	ip, ip, #0x40000000
	bic	ip, ip, #0x3fc00000
	submi	ip, ip, #0x400000
	bx	lr
.L_normalize_pair:
	mov	ip, r2
	bl	.L_normalize_sample
	mov	r2, ip
	mov	ip, r4
	bl	.L_normalize_sample
	mov	r4, ip
	and	lr, r8, r8, lsl #7
	str	lr, .L_mixer_clipped
	b	.L_render_output_pair
	.global SoundMixerClipped
SoundMixerClipped:
.L_mixer_clipped:
	.4byte	0
.L_render_workspace_ptr:
	.4byte	IwramSoundMixWorkspace

.L_synth_wave:
	cmp	ip, #0
	bne	.L_synth_saw
	ldrb	r6, [r3, #2]
	add	r2, r2, r6, lsl #24
	ldrb	r6, [r3, #4]
	adds	r6, r2, r6, lsl #24
	mvnmi	r6, r6
	lsr	sl, r6, #8
	ldrb	r1, [r3, #3]
	ldrb	r0, [r3, #1]
	lsl	r0, r0, #24
	mla	r6, sl, r1, r0
	push	{r2, r3, r9, ip}
.L_synth_pulse_eight:
	ldm	r5, {r0, r1, r2, r3, r9, sl, ip, lr}
	synth_pulse_lane r0
	synth_pulse_lane r1
	synth_pulse_lane r2
	synth_pulse_lane r3
	synth_pulse_lane r9
	synth_pulse_lane sl
	synth_pulse_lane ip
	synth_pulse_lane lr
	stmia	r5!, {r0, r1, r2, r3, r9, sl, ip, lr}
	subs	r8, r8, #8
	bgt	.L_synth_pulse_eight
	pop	{r2, r3, r9, ip}
	b	.L_mix_done
.L_synth_saw:
	subs	ip, ip, #1
	bne	.L_synth_triangle
	mov	r6, #0x300
	lsr	fp, fp, #1
	bic	fp, fp, #0xff00
	mov	ip, #112
.L_synth_saw_four:
	ldm	r5, {r0, r1, sl, lr}
	synth_saw_lane r0
	synth_saw_lane r1
	synth_saw_lane sl
	synth_saw_lane lr
	stmia	r5!, {r0, r1, sl, lr}
	subs	r8, r8, #4
	bgt	.L_synth_saw_four
	b	.L_mix_done
.L_synth_triangle:
	mov	r6, #128
	mov	ip, #0x180
.L_synth_triangle_four:
	ldm	r5, {r0, r1, sl, lr}
	synth_triangle_lane r0
	synth_triangle_lane r1
	synth_triangle_lane sl
	synth_triangle_lane lr
	stmia	r5!, {r0, r1, sl, lr}
	subs	r8, r8, #4
	bgt	.L_synth_triangle_four
	b	.L_mix_done
