@ Why assembly: MusicPlayer2000's shared call_r3 helper supplies the bx r3 hook
@ entry. The mixer's VBlank setup transfers into a shared live-stack IWRAM
@ mixer rather than returning through an ordinary call's stack frame.
@ MixerEnter is Camelot's copy of SoundMain's entry
@ (games/common/sdk/sound/umul_high.s) for the VBlank handler: it neither
@ raises the ident nor sets up the mixer's line limit, and it jumps to the
@ game's own IWRAM mixer, IwramSoundMixEntry, instead of SoundMainRAM.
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
	ldr	r3, [r0, #0]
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
	ldr	r3, [r0, #32]
	cmp	r3, #0
	beq.n	.Lskip_mplay
	ldr	r0, [r0, #36]
	bl	.Lcall_via_r3
	ldr	r0, [sp, #24]
.Lskip_mplay:
	ldr	r3, [r0, #40]
	bl	.Lcall_via_r3
	ldr	r0, [sp, #24]
	ldr	r3, [r0, #16]
	str	r3, [sp, #0]
	ldr	r5, .Lpcm_buffer_offset
	adds	r5, r5, r0
	ldrb	r4, [r0, #4]
	subs	r7, r4, #1
	bls.n	.Lbuffer_ready
	ldrb	r1, [r0, #11]
	subs	r1, r1, r7
	adds	r2, r3, #0
	muls	r2, r1
	adds	r5, r5, r2
.Lbuffer_ready:
	str	r5, [sp, #8]
	ldr	r4, [sp, #24]
	ldr	r0, [r4, #20]
	mov	r9, r0
	ldr	r0, [r4, #24]
	mov	ip, r0
	ldrb	r0, [r4, #6]
	adds	r4, #80
	ldr	r3, .Lmix_entry
	bx	r3
.Lmix_entry:
	.4byte	IwramSoundMixEntry
.Lpcm_buffer_offset:
	.4byte	0x00000350
	.4byte	0x04000006		@ unused REG_VCOUNT (leftover from SoundMain)
.Lsound_ident:
	.4byte	ID_NUMBER
.Lsound_info_ptr:
	.4byte	SOUND_INFO_PTR
