@ SoundDriverEnterVBlankUpdate calls its two VBlank callbacks via bl_via r3 and jumps straight
@ into the IWRAM mixer with a live stack frame.
@ Why SoundDriverVSyncRefresh is assembly:
@ Line 30, bgt, reads the flags of subs r1, #1 (line 28) past a strb: alchemy-gcc and old_agbcc
@ print a cmp or cmn right before each conditional branch.
@ Why SoundDriverEnterVBlankUpdate is assembly:
@ Line 63, adr r1, .L_vblank_params (add r1, pc, #20):
@ alchemy-gcc and old_agbcc print no Thumb adr.
	.include "games/tla/src/system/stub.inc"
	.include "games/common/sdk/sound/sound_info.inc"

	.equ STACK_FLOOR,    0x03007900

	.section .text,"ax",%progbits
	.balign 4
	.thumb
	.global SoundDriverVSyncRefresh
	.thumb_func
SoundDriverVSyncRefresh:
	ldr	r0, .L_sound_info_ptr
	ldr	r0, [r0, #0]
	ldr	r2, .L_sound_ident
	ldr	r3, [r0, #SI_IDENT]
	subs	r3, r3, r2
	cmp	r3, #1
	bhi.n	.L_vsync_done
	ldrb	r1, [r0, #SI_TRANSFER_COUNTDOWN]
	subs	r1, #1
	strb	r1, [r0, #SI_TRANSFER_COUNTDOWN]
	bgt.n	.L_vsync_done
	ldrb	r1, [r0, #SI_TRANSFER_PERIOD]
	strb	r1, [r0, #SI_TRANSFER_COUNTDOWN]
	ldr	r2, .L_dma1_sad
	ldr	r1, [r2, #REG_DMA1CNT - REG_DMA1SAD]
	ldr	r0, .L_dma_stop_ctrl
	lsls	r1, r1, #7
	bcc.n	.L_check_dma2
	str	r0, [r2, #REG_DMA1CNT - REG_DMA1SAD]
.L_check_dma2:
	ldr	r1, [r2, #REG_DMA2CNT - REG_DMA1SAD]
	lsls	r1, r1, #7
	bcc.n	.L_restart_dmas
	str	r0, [r2, #REG_DMA2CNT - REG_DMA1SAD]
.L_restart_dmas:
	movs	r1, #4
	lsls	r1, r1, #8
	strh	r1, [r2, #REG_DMA1CNT_H - REG_DMA1SAD]
	strh	r1, [r2, #REG_DMA2CNT_H - REG_DMA1SAD]
	movs	r1, #182
	lsls	r1, r1, #8
	strh	r1, [r2, #REG_DMA1CNT_H - REG_DMA1SAD]
	strh	r1, [r2, #REG_DMA2CNT_H - REG_DMA1SAD]
.L_vsync_done:
	bx	lr
.L_dma1_sad:
	.4byte	REG_DMA1SAD
.L_dma_stop_ctrl:
	.4byte	DMA_SOUND_STOP

	.global SoundDriverEnterVBlankUpdate
	.thumb_func
SoundDriverEnterVBlankUpdate:
	adr	r1, .L_vblank_params
	ldmia	r1!, {r0, r2, r3}
	mov	r1, sp
	cmp	r1, r0
	bcc.n	.L_vblank_busy
	ldr	r0, [r3, #0]
	ldr	r3, [r0, #SI_IDENT]
	cmp	r2, r3
	beq.n	.L_vblank_run
.L_vblank_busy:
	movs	r0, #1
	bx	lr
	.balign 4, 0
.L_vblank_params:
	.4byte	STACK_FLOOR
.L_sound_ident:
	.4byte	ID_NUMBER
.L_sound_info_ptr:
	.4byte	SOUND_INFO_PTR
.L_vblank_run:
	push	{r5, r6, r7, lr}
	mov	r1, r8
	mov	r2, r9
	mov	r3, sl
	mov	r4, fp
	push	{r0, r1, r2, r3, r4}
	sub	sp, #24
	ldr	r3, [r0, #SI_MPLAY_MAIN_HEAD]
	cmp	r3, #0
	beq.n	.L_skip_mplay
	ldr	r0, [r0, #SI_MUSIC_PLAYER_HEAD]
	bl_via	r3
	ldr	r0, [sp, #24]
.L_skip_mplay:
	ldr	r3, [r0, #SI_CGB_UPDATE]
	bl_via	r3
	ldr	r0, [sp, #24]
	ldr	r3, [r0, #SI_PCM_SAMPLES_PER_VBLANK]
	str	r3, [sp, #0]
	ldr	r5, .L_mixer_pcm_buf
	ldr	r4, .L_vblank_state
	ldrb	r4, [r4, #1]
	subs	r7, r4, #1
	bls.n	.L_buffer_ready
	ldrb	r1, [r0, #SI_TRANSFER_PERIOD]
	subs	r1, r1, r7
	lsls	r2, r3, #1
	muls	r2, r1
	adds	r5, r5, r2
.L_buffer_ready:
	str	r5, [sp, #8]
	ldr	r4, [sp, #24]
	ldr	r0, [r4, #SI_OUTPUT_RATE]
	mov	r9, r0
	ldr	r0, [r4, #SI_RATE_STEP]
	mov	ip, r0
	ldrb	r0, [r4, #SI_PCM_NOTE_COUNT]
	adds	r4, #SI_PCM_NOTES
	ldr	r3, .L_mix_entry
	bx	r3
.L_mix_entry:
	.4byte	IwramSoundMixEntry
.L_mixer_pcm_buf:
	.4byte	MixerPcmBuffer
@ Unread here: SI_BUFFERS and REG_VCOUNT, as SoundMain's pool loads them.
	.4byte	SI_BUFFERS
	.4byte	REG_VCOUNT
.L_vblank_state:
	.4byte	SoundVBlankStateWork
