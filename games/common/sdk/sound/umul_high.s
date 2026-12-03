@ umul3232H32 and SoundMain are MusicPlayer2000's. SoundMain sets up one stack frame, then its
@ bx r3 enters SoundMainRAM, which uses that live frame and returns for it.
@ Why umul3232H32 is assembly:
@ Line 14, add r2, pc, #0: alchemy-gcc and old_agbcc print no Thumb adr. In its ARM part, line 18,
@ add r0, r3, #0: GCC 2.95.2 copies a register with mov (*movsi_insn) and folds an add of 0 away.
@ Why SoundMain is assembly:
@ Line 39, push {r0, r1, r2, r3, r4}: alchemy-gcc and old_agbcc push r0-r3 only alone.
	.include "games/common/sdk/sound/sound_info.inc"
.syntax unified
	.thumb
	.global umul3232H32
	.thumb_func
umul3232H32:
	add	r2, pc, #0
	bx	r2
	.arm
	umull	r2, r3, r0, r1
	add	r0, r3, #0
	bx	lr
	.thumb
	.global SoundMain
	.thumb_func
SoundMain:
	ldr	r0, .Lsound_info
	ldr	r0, [r0, #0]
	ldr	r2, .Lident
	ldr	r3, [r0, #SI_IDENT]
	cmp	r2, r3
	beq.n	.L0
	bx	lr
.L0:
	adds	r3, #1
	str	r3, [r0, #SI_IDENT]
	push	{r4, r5, r6, r7, lr}
	mov	r1, r8
	mov	r2, r9
	mov	r3, sl
	mov	r4, fp
	push	{r0, r1, r2, r3, r4}
	sub	sp, #24
	ldrb	r1, [r0, #SI_LINE_LIMIT]
	cmp	r1, #0
	beq.n	.L1
	ldr	r2, .Lvcount
	ldrb	r2, [r2, #0]
	cmp	r2, #160
	bcs.n	.L2
	adds	r2, #228
.L2:
	adds	r1, r1, r2
.L1:
	str	r1, [sp, #20]
	ldr	r3, [r0, #SI_MPLAY_MAIN_HEAD]
	cmp	r3, #0
	beq.n	.L3
	ldr	r0, [r0, #SI_MUSIC_PLAYER_HEAD]
	bl	MixerCallViaR3Rom
	ldr	r0, [sp, #24]
.L3:
	ldr	r3, [r0, #SI_CGB_UPDATE]
	bl	MixerCallViaR3Rom
	ldr	r0, [sp, #24]
	ldr	r3, [r0, #SI_PCM_SAMPLES_PER_VBLANK]
	mov	r8, r3
	ldr	r5, .Lpcm_offset
	adds	r5, r5, r0
	ldrb	r4, [r0, #SI_TRANSFER_COUNTDOWN]
	subs	r7, r4, #1
	bls.n	.L4
	ldrb	r1, [r0, #SI_TRANSFER_PERIOD]
	subs	r1, r1, r7
	mov	r2, r8
	muls	r2, r1
	adds	r5, r5, r2
.L4:
	str	r5, [sp, #8]
	ldr	r6, .Lpcm_size
	ldr	r3, .Lmixer_ram
	bx	r3
@ Never run: a zero halfword after bx r3 that word-aligns the pool.
	.2byte	0x0000
.Lsound_info:
	.4byte SOUND_INFO_PTR
.Lident:
	.4byte ID_NUMBER
.Lmixer_ram:
	.4byte SoundMainRAM
.Lvcount:
	.4byte 0x04000006
.Lpcm_offset:
	.4byte SI_BUFFERS
.Lpcm_size:
	.4byte SOUND_PCM_BUFFER_SIZE
