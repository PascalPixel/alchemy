@ Resident IWRAM sound mixer and word-copy helper (`syIWRAMWordsCopy`).
@
@ The mixer patches its code templates in place through pc-relative stores, and its normalize
@ code stores the clip mask into SoundMixerClipped the same way.
@ Why IwramSoundMixEntry is assembly:
@ Line 96, tst r0, r6: alchemy-gcc's tst is ARM-only; old_agbcc has none. Its other blocks have
@ their own tells: umlal r1, r0, r4, r8 (line 224) and bvc .L_audio_normalize_high (line 454),
@ which GCC 2.95.2 never prints; addne pc, lr, #8 (line 347); ldm r3!, {sl} (line 374); adr
@ r0, .L_audio_render_vblank in Thumb code (line 447); and fp as data (line 502).
@ Why IwramSoundReverbCode is assembly:
@ Line 520, stmia r0!, {r1, r2, r3, r4}: GCC 2.95.2 writes back only lists that start at r0,
@ and register pairs.
@ Why syIWRAMWordsCopy is assembly:
@ Line 590, add pc, pc, ip, lsr #2: GCC 2.95.2 jumps via pc only in casesi's ldrls.
.syntax unified
.text

@ One lane of the 4-sample self-modifying interpolated PCM mix loop.
.macro mix_lane reg, mul_op=mulne, patch_label=
	\mul_op	r9, r7, ip
.ifnb \patch_label
\patch_label:
.endif
	.4byte	0xfedcba98, 0xfedcba98
	mlane	\reg, fp, r9, \reg
	.4byte	0xfedcba98, 0xfedcba98, 0xfedcba98, 0xfedcba98
	bic	r7, r7, r2, asr #1
.endm

@ One lane of the 4-sample self-modifying fixed-rate PCM block mix loop.
.macro block_mix_lane reg, patch_label=
.ifnb \patch_label
\patch_label:
.endif
	nop
	nop
	mlane	\reg, fp, r6, \reg
.endm

@ Saturate one stereo sample register through `.L_audio_normalize_sample`.
.macro normalize_reg reg
	mov	r6, \reg
	bl	.L_audio_normalize_sample
	mov	\reg, r6
.endm

@ One stereo lane of the default normal reverb pass (`IwramSoundReverbCode`).
.macro reverb_lane reg, rot=0
	asrs	r6, \reg, #18
	adds	r6, r6, fp, asr #19
	addmi	r6, r6, #40
	ror	\reg, \reg, #16
	asrs	r7, \reg, #18
	adds	r7, r7, ip, asr #19
	addmi	r7, r7, #40
	adds	\reg, r7, r6, lsl #16
.if \rot
	ror	fp, fp, #\rot
	ror	ip, ip, #\rot
.endif
.endm

@ One sample lane of the synthesized pulse, sawtooth, and triangle waves.
.macro synth_pulse_lane reg
	cmp	r7, r6
	addcc	\reg, \reg, fp, lsl #6
	subcs	\reg, \reg, fp, lsl #6
	adds	r7, r7, r4, lsl #3
.endm

.macro synth_saw_lane reg
	adds	r7, r7, r4, lsl #3
	rsb	r9, ip, r7, lsr #24
	lsl	r6, r7, #1
	sub	r9, r9, r6, lsr #27
	adds	r2, r9, r2, asr #1
	mlane	\reg, fp, r2, \reg
.endm

.macro synth_tri_lane reg
	adds	r7, r7, r4, lsl #3
	rsbpl	r9, r6, r7, asr #23
	submi	r9, ip, r7, lsr #23
	mla	\reg, fp, r9, \reg
.endm

	.thumb
	.balign 4
	.global IwramSoundMixEntry
	.thumb_func
IwramSoundMixEntry:
	str	r0, [sp, #4]
	ldr	r3, [r4, #36]
	ldrb	r6, [r4, #0]
	movs	r0, #199
	tst	r0, r6
	beq.n	.L_audio_skip_channel
	lsls	r0, r6, #25
	bcc.n	.L_audio_envelope
	bmi.n	.L_audio_stop_channel
	movs	r6, #3
	adds	r0, r3, #0
	adds	r0, #16
	str	r0, [r4, #40]
	ldr	r0, [r3, #12]
	str	r0, [r4, #24]
	movs	r5, #0
	strb	r5, [r4, #9]
	str	r5, [r4, #28]
	ldrb	r2, [r3, #3]
	lsrs	r0, r2, #6
	beq.n	.L_audio_attack
	movs	r0, #16
	orrs	r6, r0
	b.n	.L_audio_attack
.L_audio_envelope:
	ldrb	r5, [r4, #9]
	lsls	r0, r6, #29
	bpl.n	.L_audio_release
	ldrb	r0, [r4, #13]
	subs	r0, #1
	strb	r0, [r4, #13]
	bhi.n	.L_audio_volume
.L_audio_stop_channel:
	movs	r0, #0
	strb	r0, [r4, #0]
.L_audio_skip_channel:
	b.n	.L_audio_mix_next_channel
.L_audio_release:
	lsls	r0, r6, #25
	bpl.n	.L_audio_decay
	ldrb	r0, [r4, #7]
	muls	r5, r0
	lsrs	r5, r5, #8
	ldrb	r0, [r4, #12]
	cmp	r5, r0
	bhi.n	.L_audio_volume
.L_audio_echo:
	ldrb	r5, [r4, #12]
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
	ldrb	r0, [r4, #5]
	muls	r5, r0
	lsrs	r5, r5, #8
	ldrb	r0, [r4, #6]
	cmp	r5, r0
	bhi.n	.L_audio_volume
	adds	r5, r0, #0
	beq.n	.L_audio_echo
	b.n	.L_audio_next_phase
.L_audio_attack_check:
	cmp	r2, #3
	bne.n	.L_audio_volume
.L_audio_attack:
	ldrb	r0, [r4, #4]
	adds	r5, r5, r0
	cmp	r5, #255
	bcc.n	.L_audio_store_status
	movs	r5, #255
.L_audio_next_phase:
	subs	r6, #1
.L_audio_store_status:
	strb	r6, [r4, #0]
.L_audio_volume:
	strb	r5, [r4, #9]
	ldrb	r0, [r4, #2]
	muls	r0, r5
	lsrs	r0, r0, #9
	mov	sl, r0
	ldrb	r0, [r4, #3]
	muls	r0, r5
	lsrs	r0, r0, #9
	mov	fp, r0
	movs	r0, #16
	ands	r0, r6
	beq.n	.L_audio_loop_length
	adds	r3, #8
	ldmia	r3!, {r0, r1}
	adds	r3, r0, r3
	str	r3, [sp, #12]
	subs	r0, r1, r0
.L_audio_loop_length:
	str	r0, [sp, #16]
	ldr	r5, .L_audio_workspace_pointer
	ldr	r2, [r4, #24]
	ldr	r3, [r4, #40]
	ldrb	r0, [r4, #1]
	lsrs	r1, r0, #4
	adr	r1, .L_audio_mix_arm
	bx	r1
	.2byte	0x0000
.L_audio_workspace_pointer:
	.4byte	.L_audio_mix_workspace

	.arm
.L_audio_mix_arm:
	mov	r8, #352
	orr	fp, sl, fp, lsl #16
	bcs	.L_audio_mix_block
	push	{r4, r9, ip}
	movs	r2, r2
	orreq	r0, r0, #64
	strbeq	r0, [r4, #1]
	add	r4, r4, #28
	ldm	r4, {r7, lr}
	mul	r4, ip, lr
	ldrsb	r6, [r3], #1
	ldrsb	ip, [r3]
	ands	r0, r0, #64
	bne	.L_audio_synth_wave
	sub	ip, ip, r6
	lsrs	fp, fp, #1
	adc	fp, fp, #32768
	bic	fp, fp, #65280
	mov	r1, r7
	umlal	r1, r0, r4, r8
	lsr	r1, r1, #23
	orr	r0, r1, r0, lsl #9
	cmp	r2, r0
	ble	.L_audio_mix_interpolated
	sub	r2, r2, r0
	ldr	sl, .L_audio_stack_floor
	add	sl, sl, r0
	cmp	sl, sp
	add	sl, r3, r0
	adr	r9, .L_audio_saved_state
	stm	r9, {r2, sl, sp}
	cmpcc	r0, #1024
	bcs	.L_audio_pick_kernel
	bic	r1, r3, #3
	mov	r9, #67108864
	add	r9, r9, #212
	add	r0, r0, #7
	lsr	r0, r0, #2
	sub	sp, sp, r0, lsl #2
	and	r3, r3, #3
	add	r3, r3, sp
	orr	lr, r0, #-2080374784
	stm	r9, {r1, sp, lr}
.L_audio_pick_kernel:
	subs	r4, r4, #8388608
	lslpl	fp, fp, #1
	adr	r0, .L_audio_kernel_templates
	addpl	r0, r0, #24
	subspl	r4, r4, #8388608
	addpl	r0, r0, #24
	addpl	r4, r4, #8388608
	ldr	r2, .L_audio_template_cache
	cmp	r0, r2
	beq	.L_audio_kernel_ready
	str	r0, .L_audio_template_cache
	stmfd	sp!, {r6}
	ldm	r0, {r0, r1, r2, r6, r9, sl}
	adr	lr, .L_audio_mix_patch_start
.L_audio_patch_kernel:
	stmia	lr!, {r0, r1}
	add	lr, lr, #4
	stm	lr, {r2, r6, r9, sl}
	add	lr, lr, #24
	adds	r5, r5, #1073741824
	bcc	.L_audio_patch_kernel
	ldmfd	sp!, {r6}
.L_audio_kernel_ready:
	mov	r2, #-16777216
.L_audio_mix_four:
	ldm	r5, {r0, r1, sl, lr}
	mix_lane r0, mul, .L_audio_mix_patch_start
	mix_lane r1
	mix_lane sl
	mix_lane lr
	stmia	r5!, {r0, r1, sl, lr}
	subs	r8, r8, #4
	bgt	.L_audio_mix_four
	adr	ip, .L_audio_saved_state
	ldm	ip, {r2, r3, sp}
	b	.L_audio_mix_done
.L_audio_stack_floor:
	.4byte	0x03007900
.L_audio_template_cache:
	.4byte	0x00000000

@ Three 6-word resampling kernel templates copied into `.L_audio_mix_four`.
.L_audio_kernel_templates:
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
	lsr	ip, r7, #23
	ldrsb	r6, [r3, ip]!
	ldrsb	ip, [r3, #1]!
	subs	ip, ip, r6

.L_audio_mix_interpolated:
	add	r5, r5, r8, lsl #2
.L_audio_interpolate_sample:
	mul	r9, r7, ip
	asr	r9, r9, #22
	adds	r9, r9, r6, lsl #1
	ldrne	r0, [r5, -r8, lsl #2]
	mlane	r0, fp, r9, r0
	strne	r0, [r5, -r8, lsl #2]
	add	r7, r7, r4
	lsrs	r9, r7, #23
	beq	.L_audio_interpolate_next
	subs	r2, r2, r7, lsr #23
	blle	.L_audio_refill_source
	subs	r9, r9, #1
	addeq	r6, ip, r6
	ldrsbne	r6, [r3, r9]!
	ldrsb	ip, [r3, #1]!
	sub	ip, ip, r6
	bic	r7, r7, #1065353216
.L_audio_interpolate_next:
	subs	r8, r8, #1
	bgt	.L_audio_interpolate_sample
.L_audio_mix_done:
	sub	r3, r3, #1
	pop	{r4, r9, ip}
	str	r7, [r4, #28]
	b	.L_audio_save_channel
.L_audio_refill_source:
	add	r3, sp, #24
	ldm	r3, {r3, r6}
	cmp	r6, #0
	rsbne	r9, r2, #0
	addne	r2, r6, r2
	addne	pc, lr, #8
	pop	{r4, r9, ip}
	b	.L_audio_end_channel

@ Saved {samplesLeft, nextSample, sp} across the fast DMA-staged mix loop.
.L_audio_saved_state:
	.space	12, 0

.L_audio_channel_end:
	ldr	r2, [sp, #24]
	movs	r6, r2
	ldrne	r3, [sp, #20]
	movne	pc, lr
	pop	{r4, r9}
.L_audio_end_channel:
	strb	r6, [r4]
	b	.L_audio_to_thumb

@ Byte-extraction snippets patched into `.L_audio_block_four` by source align.
.L_audio_extract_align0:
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

.L_audio_mix_block:
	push	{r4, r9}
.L_audio_block:
	mov	lr, r2
	cmp	r2, r8
	movgt	lr, r8
	sub	lr, lr, #1
	lsrs	lr, lr, #2
	beq	.L_audio_block_tail
	sub	r8, r8, lr, lsl #2
	sub	r2, r2, lr, lsl #2
	adr	r1, .L_audio_block_patch_start
	adr	r0, .L_audio_extract_align0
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
.L_audio_block_four:
	ldm	r5, {r0, r1, r7, r9}
	block_mix_lane r0, .L_audio_block_patch_start
	block_mix_lane r1
	block_mix_lane r7
	block_mix_lane r9
	stmia	r5!, {r0, r1, r7, r9}
	subs	lr, lr, #1
	bne	.L_audio_block_four
	sub	r3, r3, #4
.L_audio_block_tail:
	mov	r1, #4
.L_audio_block_single:
	ldr	r0, [r5]
	ldrsb	r6, [r3], #1
	mla	r0, fp, r6, r0
	str	r0, [r5], #4
	subs	r2, r2, #1
	bleq	.L_audio_channel_end
	subs	r1, r1, #1
	bgt	.L_audio_block_single
	subs	r8, r8, #4
	bgt	.L_audio_block
	pop	{r4, r9}
.L_audio_save_channel:
	str	r2, [r4, #24]
	str	r3, [r4, #40]
.L_audio_to_thumb:
	adr	r0, .L_audio_mix_next_channel + 1
	bx	r0

	.thumb
.L_audio_mix_next_channel:
	ldr	r0, [sp, #4]
	subs	r0, #1
	ble.n	.L_audio_channels_done
	adds	r4, #64
	b.n	IwramSoundMixEntry
.L_audio_channels_done:
	ldr	r5, [sp, #8]
	adr	r0, .L_audio_render_vblank
	bx	r0

	.arm
.L_audio_normalize_sample:
	ror	r7, r6, #16
	adds	r7, r7, r7
	bvc	.L_audio_normalize_high
	orr	r6, r6, #16384
	bic	r6, r6, #16320
	submi	r6, r6, #64
.L_audio_normalize_high:
	adds	r7, r6, r6
	bxvc	lr
	orr	r6, r6, #1073741824
	bic	r6, r6, #1069547520
	submi	r6, r6, #4194304
	bx	lr
.L_audio_normalize_channels:
	normalize_reg r1
	normalize_reg r2
	normalize_reg r3
	normalize_reg r4
	mov	lr, #-2147483648
	orr	lr, lr, lr, lsr #16
	str	lr, .L_sound_mixer_clipped
	b	.L_audio_render_output
@ The clip mask `.L_audio_normalize_channels` stores two instructions ahead.
	.global SoundMixerClipped
.L_sound_mixer_clipped:
SoundMixerClipped:
	.4byte	0x00000000

.L_audio_render_vblank:
	adr	r0, .L_audio_mix_workspace
	mov	r9, #352
	mov	r8, #-16777216
	orr	r8, r8, r8, lsr #16
	mov	sl, #-2147483648
	orr	lr, sl, sl, lsr #16
.L_audio_render_four:
	ldm	r0, {r1, r2, r3, r4}
	eor	r6, r1, r1, lsl #1
	ands	r6, r6, lr
	eoreq	r6, r2, r2, lsl #1
	andseq	r6, r6, lr
	eoreq	r6, r3, r3, lsl #1
	andseq	r6, r6, lr
	eoreq	r6, r4, r4, lsl #1
	andseq	r6, r6, lr
	bne	.L_audio_normalize_channels
.L_audio_render_output:
	and	r6, r8, r1, ror #15
	and	r7, r8, r2, ror #15
	orr	r6, r7, r6, lsr #8
	and	fp, r8, r3, ror #15
	and	r7, r8, r4, ror #15
	orr	r7, r7, fp, lsr #8
	bic	fp, r6, sl, asr #15
	orr	fp, fp, r7, lsl #16
	and	r7, r7, sl, asr #15
	orr	r7, r7, r6, lsr #16
	ldr	ip, [r5, #1584]
	str	fp, [r5, #1584]
	ldr	fp, [r5]
	str	r7, [r5], #4
@ Reverb pass overwritten at runtime by `sySoundLoadReverbCode`.
	.global IwramSoundReverbCode
IwramSoundReverbCode:
	reverb_lane r4, 16
	reverb_lane r2, 8
	reverb_lane r3, 16
	reverb_lane r1
	stmia	r0!, {r1, r2, r3, r4}
	subs	r9, r9, #4
	bgt	.L_audio_render_four
	add	sp, sp, #28
	pop	{r8, r9, sl, fp}
	pop	{r5, r6, r7, lr}
	bx	lr

.L_audio_synth_wave:
	cmp	ip, #0
	bne	.L_audio_synth_saw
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
.L_audio_synth_pulse_four:
	ldm	r5, {r0, r1, sl, lr}
	synth_pulse_lane r0
	synth_pulse_lane r1
	synth_pulse_lane sl
	synth_pulse_lane lr
	stmia	r5!, {r0, r1, sl, lr}
	subs	r8, r8, #4
	bgt	.L_audio_synth_pulse_four
	b	.L_audio_mix_done
.L_audio_synth_saw:
	subs	ip, ip, #1
	bne	.L_audio_synth_tri
	mov	r6, #768
	lsr	fp, fp, #1
	bic	fp, fp, #65280
	mov	ip, #112
.L_audio_synth_saw_four:
	ldm	r5, {r0, r1, sl, lr}
	synth_saw_lane r0
	synth_saw_lane r1
	synth_saw_lane sl
	synth_saw_lane lr
	stmia	r5!, {r0, r1, sl, lr}
	subs	r8, r8, #4
	bgt	.L_audio_synth_saw_four
	b	.L_audio_mix_done
.L_audio_synth_tri:
	mov	r6, #128
	mov	ip, #384
.L_audio_synth_tri_four:
	ldm	r5, {r0, r1, sl, lr}
	synth_tri_lane r0
	synth_tri_lane r1
	synth_tri_lane sl
	synth_tri_lane lr
	stmia	r5!, {r0, r1, sl, lr}
	subs	r8, r8, #4
	bgt	.L_audio_synth_tri_four
	b	.L_audio_mix_done

.L_audio_mix_workspace:
	.space	1424, 0

	.global syIWRAMWordsCopy
syIWRAMWordsCopy:
	push	{r5, r6, r7, r8, r9}
	ands	ip, r2, #224
	rsb	ip, ip, #240
	add	pc, pc, ip, lsr #2
.L_audio_copy_block:
	.rept	8
	ldm	r1!, {r3, r4, r5, r6, r7, r8, r9, ip}
	stmia	r0!, {r3, r4, r5, r6, r7, r8, r9, ip}
	.endr
	subs	r2, r2, #256
	bpl	.L_audio_copy_block
	ands	r2, r2, #28
	beq	.L_audio_copy_done
.L_audio_copy_word:
	ldm	r1!, {r3}
	stmia	r0!, {r3}
	subs	r2, r2, #4
	bgt	.L_audio_copy_word
.L_audio_copy_done:
	pop	{r5, r6, r7, r8, r9}
	bx	lr
