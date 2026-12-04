@ MixerEnter is Camelot's copy of SoundMain's entry
@ (games/common/sdk/sound/umul_high.s) for the VBlank handler: it neither
@ raises the ident nor sets up the mixer's line limit, and it jumps to the
@ game's own IWRAM mixer, IwramSoundMixEntry, instead of SoundMainRAM.
@ Why assembly: line 29, push {r0, r1, r2, r3, r4}: alchemy-gcc and old_agbcc push r0-r3 only
@ alone.
	.include "games/common/sdk/sound/sound_info.inc"
.syntax unified
.text
	.thumb
	.global MixerEnter
	.thumb_func
MixerEnter:
	ldr	r0, .Lsound_info_ptr
	ldr	r0, [r0, #0]
	ldr	r2, .Lsound_ident
	ldr	r3, [r0, #SI_IDENT]
	cmp	r2, r3
	beq.n	.Lmixer_run
	bx	lr
.Lcall_via_r3:
	bx	r3
.Lmixer_run:
	push	{r5, r6, r7, lr}
	mov	r1, r8
	mov	r2, r9
	mov	r3, sl
	mov	r4, fp
	push	{r0, r1, r2, r3, r4}
	sub	sp, #24
	ldr	r3, [r0, #SI_MPLAY_MAIN_HEAD]
	cmp	r3, #0
	beq.n	.Lskip_mplay
	ldr	r0, [r0, #SI_MUSIC_PLAYER_HEAD]
	bl	.Lcall_via_r3
	ldr	r0, [sp, #24]
.Lskip_mplay:
	ldr	r3, [r0, #SI_CGB_UPDATE]
	bl	.Lcall_via_r3
	ldr	r0, [sp, #24]
	ldr	r3, [r0, #SI_PCM_SAMPLES_PER_VBLANK]
	str	r3, [sp, #0]
	ldr	r5, .Lpcm_buffer_offset
	adds	r5, r5, r0
	ldrb	r4, [r0, #SI_TRANSFER_COUNTDOWN]
	subs	r7, r4, #1
	bls.n	.Lbuffer_ready
	ldrb	r1, [r0, #SI_TRANSFER_PERIOD]
	subs	r1, r1, r7
	adds	r2, r3, #0
	muls	r2, r1
	adds	r5, r5, r2
.Lbuffer_ready:
	str	r5, [sp, #8]
	ldr	r4, [sp, #24]
	ldr	r0, [r4, #SI_OUTPUT_RATE]
	mov	r9, r0
	ldr	r0, [r4, #SI_RATE_STEP]
	mov	ip, r0
	ldrb	r0, [r4, #SI_PCM_NOTE_COUNT]
	adds	r4, #SI_PCM_NOTES
	ldr	r3, .Lmix_entry
	bx	r3
.Lmix_entry:
	.4byte	IwramSoundMixEntry
.Lpcm_buffer_offset:
	.4byte	SI_BUFFERS
	.4byte	REG_VCOUNT		@ unused REG_VCOUNT (leftover from SoundMain)
.Lsound_ident:
	.4byte	ID_NUMBER
.Lsound_info_ptr:
	.4byte	SOUND_INFO_PTR
