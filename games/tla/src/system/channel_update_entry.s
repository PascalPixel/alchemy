@ SoundDriverEnterVBlankUpdate calls its two VBlank callbacks via bl_via r3 and jumps straight
@ into the IWRAM mixer with a live stack frame.
@ Why SoundDriverVSyncRefresh is assembly:
@ Line 37, bgt, reads the flags of subs r1, #1 (line 35) past a strb: alchemy-gcc and old_agbcc
@ print a cmp or cmn right before each conditional branch.
@ Why SoundDriverEnterVBlankUpdate is assembly:
@ Line 70, adr r1, .L_vblank_params (add r1, pc, #20):
@ alchemy-gcc and old_agbcc print no Thumb adr.
	.include "games/tla/src/system/stub.inc"
	.include "games/common/sdk/sound/sound_info.inc"

	@ r2 holds REG_DMA1SAD, the start of DMA1's block; the count and control
	@ registers of DMA1 and DMA2 are reached as offsets from it.
	.equ REG_DMA1SAD,    0x040000bc
	.equ REG_DMA1CNT,    0x040000c4
	.equ REG_DMA1CNT_H,  0x040000c6
	.equ REG_DMA2CNT,    0x040000d0
	.equ REG_DMA2CNT_H,  0x040000d2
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
	ldr	r3, [r0, #0]
	subs	r3, r3, r2
	cmp	r3, #1
	bhi.n	.L_vsync_done
	ldrb	r1, [r0, #4]
	subs	r1, #1
	strb	r1, [r0, #4]
	bgt.n	.L_vsync_done
	ldrb	r1, [r0, #11]
	strb	r1, [r0, #4]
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
	.4byte	0x84400004

	.global SoundDriverEnterVBlankUpdate
	.thumb_func
SoundDriverEnterVBlankUpdate:
	adr	r1, .L_vblank_params
	ldmia	r1!, {r0, r2, r3}
	mov	r1, sp
	cmp	r1, r0
	bcc.n	.L_vblank_busy
	ldr	r0, [r3, #0]
	ldr	r3, [r0, #0]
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
	ldr	r3, [r0, #32]
	cmp	r3, #0
	beq.n	.L_skip_mplay
	ldr	r0, [r0, #36]
	bl_via	r3
	ldr	r0, [sp, #24]
.L_skip_mplay:
	ldr	r3, [r0, #40]
	bl_via	r3
	ldr	r0, [sp, #24]
	ldr	r3, [r0, #16]
	str	r3, [sp, #0]
	ldr	r5, .L_mixer_pcm_buf
	ldr	r4, .L_vblank_state
	ldrb	r4, [r4, #1]
	subs	r7, r4, #1
	bls.n	.L_buffer_ready
	ldrb	r1, [r0, #11]
	subs	r1, r1, r7
	lsls	r2, r3, #1
	muls	r2, r1
	adds	r5, r5, r2
.L_buffer_ready:
	str	r5, [sp, #8]
	ldr	r4, [sp, #24]
	ldr	r0, [r4, #20]
	mov	r9, r0
	ldr	r0, [r4, #24]
	mov	ip, r0
	ldrb	r0, [r4, #6]
	adds	r4, #80
	ldr	r3, .L_mix_entry
	bx	r3
.L_mix_entry:
	.4byte	IwramSoundMixEntry
.L_mixer_pcm_buf:
	.4byte	MixerPcmBuffer
@ Unread here: 0x350 and REG_VCOUNT's address, as SoundMain's pool loads them.
	.4byte	0x00000350
	.4byte	0x04000006
.L_vblank_state:
	.4byte	SoundVBlankStateWork
