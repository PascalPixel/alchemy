@ The head of a copy of m4aSongNumStart (games/common/sdk/sound/sound.c) and an ARM high multiply,
@ which the cartridge keeps after the copies of player_work_copy.c, 0x1a70 bytes before their
@ twins, and the driver's note-on and main loop. Nothing refers to the head or the multiply. The
@ head stops short after the player slot's offset, its two loads reaching 8 bytes further than its
@ twin's.
@ Why m4aSongNumStartWorkCopyHead is assembly:
@ Line 64, lsls r1, r1, #2, its last instruction, falls into umul3232H32WorkCopy: alchemy-gcc and
@ old_agbcc end a function with a return, a noreturn one too.
@ Why umul3232H32WorkCopy is assembly:
@ Line 71, bx pc: alchemy-gcc and old_agbcc never print bx pc in Thumb code. Line 74, umull r3,
@ r0, r1, r0: GCC 2.95.2 keeps umull's high word alone (umulsi3_highpart) only to divide by a
@ constant, never for a product of two variables.
@ Why .Lmidi_clamp_key is assembly:
@ It is SoundDriverMidiKeyToFrequency's, entered by line 90's bge, set before that entry:
@ alchemy-gcc and old_agbcc emit a function's code from its entry on, prologue first.
@ Why SoundDriverMidiKeyToFrequency is assembly:
@ Line 92, adr r4, .L_midi_scale_table: alchemy-gcc and old_agbcc print no Thumb adr. In its
@ ARM part, line 107, umlalne r4, r1, r3, r2: GCC 2.95.2 has no smlal or umlal pattern.
@ Why SoundChannelUnlink is assembly:
@ Line 142, bcc, reads the flags of subs r1, #20 (line 141): alchemy-gcc and old_agbcc print a cmp
@ or cmn right before each conditional branch.
@ SoundDriverCalculateStereoVolume takes its channel and track in r4 and r5, with its two clamps
@ placed before its entry, after clear_modM_note.
@ Why clear_modM_note and SoundDriverCalculateStereoVolume are assembly:
@ Line 164, movs r2, #0, clear_modM_note's first instruction, sits two bytes past a word boundary:
@ alchemy-gcc and old_agbcc align functions to 4. Lines 178-183, the clamps of lines 196 and 204,
@ stand before their function's entry.
@ MusicPlayer2000's note-on, pret's ChnVolSetAsm and ply_note: the stereo volume of a channel
@ from its track's volume and pan, and the song command that starts a note on a free or the
@ weakest channel. ply_note_save_free is a label inside it that the leftover copy in
@ leftover_driver.s branches to.
@ Why ply_note is assembly:
@ Line 254, tst r0, r2: neither alchemy-gcc nor old_agbcc prints Thumb tst. Line 464,
@ bpl.n .Lnote_key_clamped, inside ply_note_save_free, is another: alchemy-gcc and old_agbcc
@ never branch on mi or pl.
@ MusicPlayer2000's MPlayMain, run once a VBlank: runs a player's callback, steps its fade and,
@ as often as its tempo allows, every track's song commands and notes, then updates each
@ channel's volume and pitch. MPlayMainTrackResetCheck and MPlayMainReturn are labels inside it,
@ and the bx r3 after its return is the driver's call through r3.
@ Why MPlayMain is assembly:
@ Line 571, tst r1, r0: neither alchemy-gcc nor old_agbcc prints Thumb tst. Line 689,
@ bpl .Lmplay_lfo_fall, inside MPlayMainTrackResetCheck, is another: alchemy-gcc and old_agbcc
@ never branch on mi or pl.
	.include "games/tla/src/system/stub.inc"
	.include "games/common/sdk/sound/sound_info.inc"

	.section .text,"ax",%progbits
	.balign 4
	.thumb

@ Unused: the head of a second copy of m4aSongNumStart; its two loads reach
@ words past its end, into SoundDriverMidiKeyToFrequency.
	.thumb_func
m4aSongNumStartWorkCopyHead:
	push	{lr}
	lsls	r0, r0, #16
	ldr	r2, [pc, #36]		@ truncated copy: reaches into SoundDriverMidiKeyToFrequency
	ldr	r1, [pc, #40]
	lsrs	r0, r0, #13
	adds	r0, r0, r1
	ldrh	r3, [r0, #4]
	lsls	r1, r3, #1
	adds	r1, r1, r3
	lsls	r1, r1, #2

@ Unused: the high word of a 32 by 32 multiply, as umul3232H32
@ (games/common/sdk/sound/umul_high.s) gives it in another form: a Thumb
@ entry that switches to ARM. The head before it runs into it.
	.thumb_func
umul3232H32WorkCopy:
	bx	pc
	nop
	.arm
	umull	r3, r0, r1, r0
	bx	lr

	.balign 4
	.thumb
.Lmidi_clamp_key:
	movs	r1, #178
	movs	r2, #255
	b.n	.Lmidi_lookup
@ Never run: a zero halfword after b.n that word-aligns the next function.
	.2byte	0x0000
	.thumb_func
SoundDriverMidiKeyToFrequency:
	ldr	r0, [r0, #WAVE_FREQ]
	mov	ip, r4
	cmp	r1, #179
	bge.n	.Lmidi_clamp_key
.Lmidi_lookup:
	adr	r4, .L_midi_scale_table
	ldrb	r4, [r1, r4]
	lsls	r1, r4, #28
	lsrs	r1, r1, #25
	adr	r3, .L_midi_freq_table
	adds	r1, r1, r3
	ldmia	r1, {r1, r3}
	lsrs	r4, r4, #4
	lsrs	r1, r4
	lsrs	r3, r4
	movs	r4, #0
	lsls	r2, r2, #24
	bx	pc
	nop
	.arm
	umlalne	r4, r1, r3, r2
	umull	r4, r0, r1, r0
	mov	r4, ip
	bx	lr

	.balign 4
.L_midi_freq_table:
	.4byte	0x80000000, 0x079c7c97, 0x879c7c97, 0x08105987
	.4byte	0x8facd61e, 0x088b1a34, 0x9837f052, 0x090d277a
	.4byte	0xa14517cc, 0x0996f07c, 0xaadc0848, 0x0a28eaec
	.4byte	0xb504f334, 0x0ac39387, 0xbfc886bb, 0x0b676e6f
	.4byte	0xcb2ff52a, 0x0c1507a1, 0xd744fccb, 0x0cccf36f
	.4byte	0xe411f03a, 0x0d8fceff, 0xf1a1bf39, 0x0e5e40c7
.L_midi_scale_table:
	.byte	0xe0, 0xe1, 0xe2, 0xe3, 0xe4, 0xe5, 0xe6, 0xe7, 0xe8, 0xe9, 0xea, 0xeb
	.byte	0xd0, 0xd1, 0xd2, 0xd3, 0xd4, 0xd5, 0xd6, 0xd7, 0xd8, 0xd9, 0xda, 0xdb
	.byte	0xc0, 0xc1, 0xc2, 0xc3, 0xc4, 0xc5, 0xc6, 0xc7, 0xc8, 0xc9, 0xca, 0xcb
	.byte	0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7, 0xb8, 0xb9, 0xba, 0xbb
	.byte	0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa, 0xab
	.byte	0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0x9b
	.byte	0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x8b
	.byte	0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7a, 0x7b
	.byte	0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6b
	.byte	0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b
	.byte	0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x4b
	.byte	0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b
	.byte	0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b
	.byte	0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b
	.byte	0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b

	.thumb
	.thumb_func
SoundChannelUnlink:
	ldr	r1, [r0, #SC_TRACK]
	subs	r1, #20
	bcc.n	.Lunlink_done
	adds	r0, #SC_PREVIOUS
	ldmia	r0!, {r2, r3}
	cmp	r3, #0
	beq.n	.Lunlink_check_prev
	str	r2, [r3, #SC_PREVIOUS]
.Lunlink_check_prev:
	cmp	r2, #0
	bne.n	.Lunlink_store_next
	adds	r2, r1, #0
.Lunlink_store_next:
	str	r3, [r2, #SC_NEXT]
	movs	r1, #0
	subs	r0, #56
	str	r1, [r0, #SC_TRACK]
	bx	lr
.Lunlink_done:
	bx	lr
@ ply_note's own copy of clear_modM (games/common/sdk/sound/clear_buffer.s),
@ its compare placed first.
	.thumb_func
clear_modM_note:
	movs	r2, #0
	strb	r2, [r1, #MPT_MOD_AMOUNT]
	strb	r2, [r1, #MPT_LFO_PHASE]
	ldrb	r3, [r1, #MPT_MOD_TARGET]
	movs	r2, #3
	cmp	r3, #0
	bne.n	.Lclear_mod_note_flags
	movs	r2, #12
.Lclear_mod_note_flags:
	ldrb	r3, [r1, #MPT_FLAGS]
	orrs	r3, r2
	strb	r3, [r1, #MPT_FLAGS]
	bx	lr

.Lstereo_clamp_right:
	movs	r0, #255
	b.n	.Lstereo_store_right
.Lstereo_clamp_left:
	movs	r0, #255
	b.n	.Lstereo_store_left
	.thumb_func
SoundDriverCalculateStereoVolume:
	ldrb	r1, [r4, #SC_VELOCITY]
	movs	r0, #SC_RHYTHM_PAN
	ldrsb	r2, [r4, r0]
	muls	r2, r1
	lsls	r1, r1, #7
	ldrb	r0, [r5, #MPT_OUT_VOLUME_A]
	adds	r3, r1, r2
	muls	r0, r3
	asrs	r0, r0, #14
	cmp	r0, #255
	bgt.n	.Lstereo_clamp_right
.Lstereo_store_right:
	strb	r0, [r4, #SC_OUT_RIGHT]
	ldrb	r0, [r5, #MPT_OUT_VOLUME_B]
	subs	r3, r1, r2
	muls	r0, r3
	asrs	r0, r0, #14
	cmp	r0, #255
	bgt.n	.Lstereo_clamp_left
.Lstereo_store_left:
	strb	r0, [r4, #SC_OUT_LEFT]
	bx	lr
	.global ply_note
	.thumb_func
ply_note:
	push	{r4, r5, r6, r7, lr}
	mov	r4, r8
	mov	r5, r9
	mov	r6, sl
	mov	r7, fp
	push	{r4, r5, r6, r7}
	sub	sp, #24
	str	r1, [sp, #0]
	adds	r5, r2, #0
	ldr	r1, .L_ply_note_sound_info_ptr
	ldr	r1, [r1, #0]
	str	r1, [sp, #4]
	ldr	r1, .L_ply_note_clock_table
	adds	r0, r0, r1
	ldrb	r0, [r0, #0]
	strb	r0, [r5, #MPT_GATE]
	ldr	r3, [r5, #MPT_CURSOR]
	ldrb	r0, [r3, #0]
	cmp	r0, #128
	bcs.n	.Lnote_args_done
	strb	r0, [r5, #MPT_KEY]
	adds	r3, #1
	ldrb	r0, [r3, #0]
	cmp	r0, #128
	bcs.n	.Lnote_store_cursor
	strb	r0, [r5, #MPT_VELOCITY]
	adds	r3, #1
	ldrb	r0, [r3, #0]
	cmp	r0, #128
	bcs.n	.Lnote_store_cursor
	ldrb	r1, [r5, #MPT_GATE]
	adds	r1, r1, r0
	strb	r1, [r5, #MPT_GATE]
	adds	r3, #1
.Lnote_store_cursor:
	str	r3, [r5, #MPT_CURSOR]
.Lnote_args_done:
	movs	r0, #0
	str	r0, [sp, #20]
	adds	r4, r5, #0
	adds	r4, #MPT_VOICE
	ldrb	r2, [r4, #TONE_KIND]
	movs	r0, #192
	tst	r0, r2
	beq.n	.Lnote_plain_voice
	ldrb	r3, [r5, #MPT_KEY]
	movs	r0, #64
	tst	r0, r2
	beq.n	.Lnote_key_index
	ldr	r1, [r5, #MPT_VOICE_ATTACK]
	adds	r1, r1, r3
	ldrb	r0, [r1, #0]
	b.n	.Lnote_subvoice
.Lnote_key_index:
	adds	r0, r3, #0
.Lnote_subvoice:
	movs	r1, #12
	muls	r1, r0
	ldr	r0, [r5, #MPT_VOICE_TARGET]
	adds	r1, r1, r0
	mov	r9, r1
	mov	r6, r9
	ldrb	r1, [r6, #TONE_KIND]
	movs	r0, #192
	tst	r0, r1
	beq.n	.Lnote_subvoice_ok
	b.n	.Lnote_done
.Lnote_subvoice_ok:
	movs	r0, #128
	tst	r0, r2
	beq.n	.Lnote_key_known
	ldrb	r1, [r6, #TONE_PAN_OR_SWEEP]
	movs	r0, #128
	tst	r0, r1
	beq.n	.Lnote_voice_key
	subs	r1, #192
	lsls	r1, r1, #1
	str	r1, [sp, #20]
.Lnote_voice_key:
	ldrb	r3, [r6, #TONE_BASE_KEY]
	b.n	.Lnote_key_known
.Lnote_plain_voice:
	mov	r9, r4
	ldrb	r3, [r5, #MPT_KEY]
.Lnote_key_known:
	str	r3, [sp, #8]
	ldr	r6, [sp, #0]
	ldrb	r1, [r6, #MP_PRIORITY]
	ldrb	r0, [r5, #MPT_PRIORITY]
	adds	r0, r0, r1
	cmp	r0, #255
	bls.n	.Lnote_priority_known
	movs	r0, #255
.Lnote_priority_known:
	str	r0, [sp, #16]
	mov	r6, r9
	ldrb	r0, [r6, #TONE_KIND]
	movs	r6, #7
	ands	r6, r0
	str	r6, [sp, #12]
	beq.n	.Lnote_find_pcm
	ldr	r0, [sp, #4]
	ldr	r4, [r0, #SI_CGB_NOTES]
	cmp	r4, #0
	bne.n	.Lnote_cgb
	b.n	.Lnote_done
.Lnote_cgb:
	subs	r6, #1
	lsls	r0, r6, #6
	adds	r4, r4, r0
	ldrb	r1, [r4, #SC_STATE]
	movs	r0, #199
	tst	r0, r1
	beq.n	.Lnote_take
	movs	r0, #64
	tst	r0, r1
	bne.n	.Lnote_take
	ldrb	r1, [r4, #SC_PRIORITY]
	ldr	r0, [sp, #16]
	cmp	r1, r0
	bcc.n	.Lnote_take
	beq.n	.Lnote_cgb_tie
	b.n	.Lnote_done
.Lnote_cgb_tie:
	ldr	r0, [r4, #SC_TRACK]
	cmp	r0, r5
	bcs.n	.Lnote_take
	b.n	.Lnote_done
.Lnote_find_pcm:
	ldr	r4, [sp, #4]
	movs	r3, #10
	adds	r4, #SI_PCM_NOTES
	movs	r7, #199
	movs	r2, #0
	movs	r6, #0
	movs	r0, #3
.Lnote_scan_free:
	ldrb	r1, [r4, #SC_STATE]
	tst	r1, r7
	bne.n	.Lnote_scan_next
	subs	r0, #1
	beq.n	.Lnote_take
	.global ply_note_save_free
	.thumb_func
ply_note_save_free:
	adds	r6, r4, #0
.Lnote_scan_next:
	lsrs	r1, r1, #7
	adcs	r2, r2
	adds	r4, #SC_SIZE
	subs	r3, #1
	bgt.n	.Lnote_scan_free
	cmp	r6, #0
	beq.n	.Lnote_steal_init
	cmp	r2, #0
	bne.n	.Lnote_scan_stopped_init
	adds	r4, r6, #0
	b.n	.Lnote_take
.Lnote_scan_stopped_init:
	mov	r8, r6
	ldr	r6, [sp, #16]
	adds	r7, r5, #0
	b.n	.Lnote_scan_stopped_next
.Lnote_scan_stopped_check:
	ldr	r0, [r4, #SC_TRACK]
	cmp	r0, r7
	beq.n	.Lnote_take
.Lnote_scan_stopped_next:
	subs	r4, #SC_SIZE
	lsrs	r2, r2, #1
	bcs.n	.Lnote_scan_stopped_check
	bne.n	.Lnote_scan_stopped_next
	mov	r4, r8
	b.n	.Lnote_take
.Lnote_steal_init:
	lsls	r6, r7, #4
	cmp	r2, #0
	bne.n	.Lnote_steal_next
	mov	r8, r2
	ldr	r6, [sp, #16]
	adds	r7, r5, #0
	movs	r2, #1
	lsls	r2, r2, #10
	subs	r2, #1
	b.n	.Lnote_steal_next
.Lnote_steal_compare:
	ldrb	r0, [r4, #SC_PRIORITY]
	cmp	r0, r6
	bne.n	.Lnote_steal_lower
	ldr	r0, [r4, #SC_TRACK]
	cmp	r0, r7
	bcc.n	.Lnote_steal_next
	adds	r7, r0, #0
	mov	r8, r4
	b.n	.Lnote_steal_next
.Lnote_steal_lower:
	bhi.n	.Lnote_steal_next
	ldr	r7, [r4, #SC_TRACK]
	adds	r6, r0, #0
	mov	r8, r4
.Lnote_steal_next:
	subs	r4, #SC_SIZE
	lsrs	r2, r2, #1
	bcs.n	.Lnote_steal_compare
	bne.n	.Lnote_steal_next
	mov	r4, r8
	cmp	r4, #0
	beq.n	.Lnote_done
.Lnote_take:
	adds	r0, r4, #0
	bl	SoundChannelUnlink
	movs	r1, #0
	str	r1, [r4, #SC_PREVIOUS]
	ldr	r3, [r5, #MPT_NOTES]
	str	r3, [r4, #SC_NEXT]
	cmp	r3, #0
	beq.n	.Lnote_linked
	str	r4, [r3, #SC_PREVIOUS]
.Lnote_linked:
	str	r4, [r5, #MPT_NOTES]
	str	r5, [r4, #SC_TRACK]
	ldrb	r0, [r5, #MPT_LFO_DELAY]
	strb	r0, [r5, #MPT_LFO_DELAY_COUNTER]
	cmp	r0, r1
	beq.n	.Lnote_output
	adds	r1, r5, #0
	bl	clear_modM_note
.Lnote_output:
	ldr	r0, [sp, #0]
	adds	r1, r5, #0
	bl	TrkVolPitSet
	ldr	r0, [r5, #MPT_GATE]
	str	r0, [r4, #SC_GATE]
	ldr	r0, [sp, #16]
	strb	r0, [r4, #SC_PRIORITY]
	ldr	r0, [sp, #8]
	strb	r0, [r4, #SC_KEY]
	ldr	r0, [sp, #20]
	strb	r0, [r4, #SC_RHYTHM_PAN]
	mov	r6, r9
	ldrb	r0, [r6, #TONE_KIND]
	strb	r0, [r4, #SC_KIND]
	ldr	r7, [r6, #TONE_TARGET]
	str	r7, [r4, #SC_SAMPLE]
	ldr	r0, [r6, #TONE_ATTACK]
	str	r0, [r4, #SC_ATTACK]
	ldrh	r0, [r5, #MPT_ECHO_LEVEL]
	strh	r0, [r4, #SC_ECHO_LEVEL]
	bl	SoundDriverCalculateStereoVolume
	ldrb	r1, [r4, #SC_KEY]
	movs	r0, #MPT_PITCH_HI
	ldrsb	r0, [r5, r0]
	adds	r3, r1, r0
	bpl.n	.Lnote_key_clamped
	movs	r3, #0
.Lnote_key_clamped:
	ldr	r6, [sp, #12]
	cmp	r6, #0
	beq.n	.Lnote_pcm_frequency
	mov	r6, r9
	ldrb	r0, [r6, #TONE_LENGTH]
	strb	r0, [r4, #SC_LENGTH]
	ldrb	r1, [r6, #TONE_PAN_OR_SWEEP]
	movs	r0, #128
	tst	r0, r1
	bne.n	.Lnote_sweep_default
	movs	r0, #112
	tst	r0, r1
	bne.n	.Lnote_sweep_store
.Lnote_sweep_default:
	movs	r1, #8
.Lnote_sweep_store:
	strb	r1, [r4, #SC_SWEEP]
	ldrb	r2, [r5, #MPT_PITCH_LO]
	adds	r1, r3, #0
	ldr	r0, [sp, #12]
	ldr	r3, [sp, #4]
	ldr	r3, [r3, #SI_CGB_FREQUENCY]
	bl_via	r3
	b.n	.Lnote_start
.Lnote_pcm_frequency:
	ldrb	r2, [r5, #MPT_PITCH_LO]
	adds	r1, r3, #0
	adds	r0, r7, #0
	bl	SoundDriverMidiKeyToFrequency
.Lnote_start:
	str	r0, [r4, #SC_FREQUENCY]
	movs	r0, #128
	strb	r0, [r4, #SC_STATE]
	ldrb	r1, [r5, #MPT_FLAGS]
	movs	r0, #240
	ands	r0, r1
	strb	r0, [r5, #MPT_FLAGS]
.Lnote_done:
	add	sp, #24
	pop	{r0, r1, r2, r3, r4, r5, r6, r7}
	mov	r8, r0
	mov	r9, r1
	mov	sl, r2
	mov	fp, r3
	pop	{pc}
	.balign 4, 0
.L_ply_note_sound_info_ptr:
	.4byte	SOUND_INFO_PTR
.L_ply_note_clock_table:
	.4byte	ClockTable

	.global MPlayMain
	.thumb_func
MPlayMain:
	ldr	r2, .L_mplay_ident
	ldr	r3, [r0, #MP_IDENT]
	cmp	r2, r3
	beq	.Lmplay_ident_ok
	bx	lr
.Lmplay_ident_ok:
	adds	r3, #1
	str	r3, [r0, #MP_IDENT]
	push	{r0, lr}
	ldr	r3, [r0, #MP_MAIN_NEXT]
	cmp	r3, #0
	beq	.Lmplay_after_chain
	ldr	r0, [r0, #MP_PLAYER_NEXT]
	bl_via	r3
.Lmplay_after_chain:
	pop	{r0}
	push	{r4, r5, r6, r7}
	mov	r4, r8
	mov	r5, r9
	mov	r6, r10
	mov	r7, r11
	push	{r4, r5, r6, r7}
	adds	r7, r0, #0
	ldr	r0, [r7, #MP_STATUS]
	cmp	r0, #0
	bge	.Lmplay_fade
	b	.Lmplay_done
.Lmplay_fade:
	ldr	r0, .L_mplay_sound_info_ptr
	ldr	r0, [r0]
	mov	r8, r0
	adds	r0, r7, #0
	bl	FadeOutBody
	ldr	r0, [r7, #MP_STATUS]
	cmp	r0, #0
	bge	.Lmplay_tempo_add
	b	.Lmplay_done
.Lmplay_tempo_add:
	ldrh	r0, [r7, #MP_TEMPO_COUNT]
	ldrh	r1, [r7, #MP_TEMPO_STEP]
	adds	r0, r0, r1
	b	.Lmplay_tempo_check
.Lmplay_tick:
	ldrb	r6, [r7, #MP_TRACK_COUNT]
	ldr	r5, [r7, #MP_TRACKS]
	movs	r3, #1
	movs	r4, #0
.Lmplay_track:
	ldrb	r0, [r5, #MPT_FLAGS]
	movs	r1, #128
	tst	r1, r0
	bne	.Lmplay_track_active
	b	.Lmplay_track_next
.Lmplay_track_active:
	mov	r10, r3
	orrs	r4, r3
	mov	r11, r4
	ldr	r4, [r5, #MPT_NOTES]
	cmp	r4, #0
	beq	.Lmplay_track_start_check
.Lmplay_gate_note:
	ldrb	r1, [r4, #SC_STATE]
	movs	r0, #199
	tst	r0, r1
	beq	.Lmplay_gate_unlink
	ldrb	r0, [r4, #SC_GATE]
	subs	r0, #1
	bcc	.Lmplay_gate_next
	strb	r0, [r4, #SC_GATE]
	bne	.Lmplay_gate_next
	movs	r0, #64
	orrs	r1, r0
	strb	r1, [r4, #SC_STATE]
	b	.Lmplay_gate_next
.Lmplay_gate_unlink:
	adds	r0, r4, #0
	bl	SoundChannelUnlink
.Lmplay_gate_next:
	ldr	r4, [r4, #SC_NEXT]
	cmp	r4, #0
	bne	.Lmplay_gate_note
.Lmplay_track_start_check:
	ldrb	r3, [r5, #MPT_FLAGS]
	lsrs	r0, r3, #7
	.thumb_func
MPlayMainTrackResetCheck:
	bcc	.Lmplay_wait_load
	adds	r0, r5, #0
	bl	SoundMainBTM
	movs	r0, #128
	strb	r0, [r5, #MPT_FLAGS]
	movs	r0, #2
	strb	r0, [r5, #MPT_BEND_RANGE]
	movs	r0, #64
	strb	r0, [r5, #MPT_VOLUME_SCALE]
	movs	r0, #22
	strb	r0, [r5, #MPT_LFO_SPEED]
	movs	r0, #1
	adds	r1, r5, #6
	strb	r0, [r1, #MPT_VOICE - 6]
	b	.Lmplay_wait_load
.Lmplay_repeat_cmd:
	ldrb	r1, [r5, #MPT_LAST_COMMAND]
	b	.Lmplay_cmd_dispatch
.Lmplay_cmd_fetch:
	ldr	r2, [r5, #MPT_CURSOR]
	ldrb	r1, [r2]
	cmp	r1, #128
	bcc	.Lmplay_repeat_cmd
	adds	r2, #1
	str	r2, [r5, #MPT_CURSOR]
	cmp	r1, #189
	bcc	.Lmplay_cmd_jump
	strb	r1, [r5, #MPT_LAST_COMMAND]
.Lmplay_cmd_dispatch:
	cmp	r1, #207
	bcc	.Lmplay_cmd_jump
	adds	r0, r1, #0
	subs	r0, #207
	adds	r1, r7, #0
	adds	r2, r5, #0
	bl	ply_note
	b	.Lmplay_wait_load
.Lmplay_cmd_wait:
	ldr	r0, .Lmplay_wait_table
	ldrb	r0, [r1, r0]
	strb	r0, [r5, #MPT_WAIT]
	b	.Lmplay_wait_step
.Lmplay_wait_table:
	.4byte ClockTable + 49
.Lmplay_cmd_jump:
	subs	r1, #177
	bcc	.Lmplay_cmd_wait
	strb	r1, [r7, #MP_LAST_COMMAND]
	mov	r3, r8
	ldr	r3, [r3, #SI_COMMANDS]
	lsls	r1, r1, #2
	ldr	r3, [r3, r1]
	adds	r0, r7, #0
	adds	r1, r5, #0
	bl_via	r3
	ldrb	r0, [r5, #MPT_FLAGS]
	cmp	r0, #0
	beq	.Lmplay_track_restore
.Lmplay_wait_load:
	ldrb	r0, [r5, #MPT_WAIT]
.Lmplay_wait_step:
	subs	r0, #1
	bcc	.Lmplay_cmd_fetch
	strb	r0, [r5, #MPT_WAIT]
	ldrb	r0, [r5, #MPT_MOD_DEPTH]
	cmp	r0, #0
	beq	.Lmplay_track_restore
	ldrb	r0, [r5, #MPT_LFO_DELAY_COUNTER]
	subs	r0, #1
	bcc	.Lmplay_lfo_step
	strb	r0, [r5, #MPT_LFO_DELAY_COUNTER]
	b	.Lmplay_track_restore
.Lmplay_lfo_step:
	ldrb	r1, [r5, #MPT_LFO_SPEED]
	cmp	r1, #0
	beq	.Lmplay_track_restore
	ldrb	r0, [r5, #MPT_LFO_PHASE]
	adds	r0, r0, r1
	strb	r0, [r5, #MPT_LFO_PHASE]
	adds	r1, r0, #0
	subs	r0, #64
	lsls	r0, r0, #24
	bpl	.Lmplay_lfo_fall
	lsls	r2, r1, #24
	asrs	r2, r2, #24
	b	.Lmplay_lfo_scale
.Lmplay_lfo_fall:
	movs	r0, #128
	subs	r2, r0, r1
.Lmplay_lfo_scale:
	ldrb	r0, [r5, #MPT_MOD_DEPTH]
	muls	r0, r2
	asrs	r2, r0, #6
	ldrb	r0, [r5, #MPT_MOD_AMOUNT]
	eors	r0, r2
	lsls	r0, r0, #24
	beq	.Lmplay_track_restore
	strb	r2, [r5, #MPT_MOD_AMOUNT]
	ldrb	r0, [r5, #MPT_FLAGS]
	ldrb	r1, [r5, #MPT_MOD_TARGET]
	cmp	r1, #0
	bne	.Lmplay_lfo_vol_flag
	movs	r1, #12
	b	.Lmplay_lfo_apply_flag
.Lmplay_lfo_vol_flag:
	movs	r1, #3
.Lmplay_lfo_apply_flag:
	orrs	r0, r1
	strb	r0, [r5, #MPT_FLAGS]
.Lmplay_track_restore:
	mov	r3, r10
	mov	r4, r11
.Lmplay_track_next:
	subs	r6, #1
	ble	.Lmplay_tick_end
	adds	r5, #MPT_SIZE
	lsls	r3, r3, #1
	b	.Lmplay_track
.Lmplay_tick_end:
	ldr	r0, [r7, #MP_CLOCK]
	adds	r0, #1
	str	r0, [r7, #MP_CLOCK]
	cmp	r4, #0
	bne	.Lmplay_tempo_sub
	movs	r0, #128
	lsls	r0, r0, #24
	str	r0, [r7, #MP_STATUS]
	b	.Lmplay_done
.Lmplay_tempo_sub:
	str	r4, [r7, #MP_STATUS]
	ldrh	r0, [r7, #MP_TEMPO_COUNT]
	subs	r0, #150
.Lmplay_tempo_check:
	strh	r0, [r7, #MP_TEMPO_COUNT]
	cmp	r0, #150
	bcc	.Lmplay_update_init
	b	.Lmplay_tick
.Lmplay_update_init:
	ldrb	r2, [r7, #MP_TRACK_COUNT]
	ldr	r5, [r7, #MP_TRACKS]
.Lmplay_update_track:
	ldrb	r0, [r5, #MPT_FLAGS]
	lsls	r1, r0, #24
	bpl	.Lmplay_update_track_next
	lsls	r1, r0, #28
	beq	.Lmplay_update_track_next
	mov	r9, r2
	adds	r0, r7, #0
	adds	r1, r5, #0
	bl	TrkVolPitSet
	ldr	r4, [r5, #MPT_NOTES]
	cmp	r4, #0
	beq	.Lmplay_update_track_clear
.Lmplay_update_note:
	ldrb	r1, [r4, #SC_STATE]
	movs	r0, #199
	tst	r0, r1
	bne	.Lmplay_update_note_live
	adds	r0, r4, #0
	bl	SoundChannelUnlink
	b	.Lmplay_update_note_next
.Lmplay_update_note_live:
	ldrb	r0, [r4, #SC_KIND]
	movs	r6, #7
	ands	r6, r0
	ldrb	r3, [r5, #MPT_FLAGS]
	movs	r0, #3
	tst	r0, r3
	beq	.Lmplay_update_pitch
	bl	SoundDriverCalculateStereoVolume
	cmp	r6, #0
	beq	.Lmplay_update_pitch
	ldrb	r0, [r4, #SC_MODIFIED]
	movs	r1, #1
	orrs	r0, r1
	strb	r0, [r4, #SC_MODIFIED]
.Lmplay_update_pitch:
	ldrb	r3, [r5, #MPT_FLAGS]
	movs	r0, #12
	tst	r0, r3
	beq	.Lmplay_update_note_next
	ldrb	r1, [r4, #SC_KEY]
	movs	r0, #MPT_PITCH_HI
	ldrsb	r0, [r5, r0]
	adds	r2, r1, r0
	bpl	.Lmplay_update_key_clamped
	movs	r2, #0
.Lmplay_update_key_clamped:
	cmp	r6, #0
	beq	.Lmplay_update_pcm_freq
	mov	r0, r8
	ldr	r3, [r0, #SI_CGB_FREQUENCY]
	adds	r1, r2, #0
	ldrb	r2, [r5, #MPT_PITCH_LO]
	adds	r0, r6, #0
	bl_via	r3
	str	r0, [r4, #SC_FREQUENCY]
	ldrb	r0, [r4, #SC_MODIFIED]
	movs	r1, #2
	orrs	r0, r1
	strb	r0, [r4, #SC_MODIFIED]
	b	.Lmplay_update_note_next
.Lmplay_update_pcm_freq:
	adds	r1, r2, #0
	ldrb	r2, [r5, #MPT_PITCH_LO]
	ldr	r0, [r4, #SC_SAMPLE]
	bl	SoundDriverMidiKeyToFrequency
	str	r0, [r4, #SC_FREQUENCY]
.Lmplay_update_note_next:
	ldr	r4, [r4, #SC_NEXT]
	cmp	r4, #0
	bne	.Lmplay_update_note
.Lmplay_update_track_clear:
	ldrb	r0, [r5, #MPT_FLAGS]
	movs	r1, #240
	ands	r0, r1
	strb	r0, [r5, #MPT_FLAGS]
	mov	r2, r9
.Lmplay_update_track_next:
	adds	r5, #MPT_SIZE
	subs	r2, #1
	bgt	.Lmplay_update_track
.Lmplay_done:
	ldr	r0, .L_mplay_ident
	str	r0, [r7, #MP_IDENT]
	pop	{r0, r1, r2, r3, r4, r5, r6, r7}
	mov	r8, r0
	mov	r9, r1
	mov	r10, r2
	mov	r11, r3
	.thumb_func
MPlayMainReturn:
	pop	{pc}
	bx	r3
.L_mplay_sound_info_ptr:
	.4byte	SOUND_INFO_PTR
.L_mplay_ident:
	.4byte	ID_NUMBER

@ Where the start-up copies of player_work_copy.c land with their twins' call offsets, 0x1a70
@ bytes before the twins' callees: within or at the head of the routines above.
	.global SoundInitWorkCopy
	.thumb_set SoundInitWorkCopy, ply_note_save_free + 0x28
	.global MPlayExtenderWorkCopy
	.thumb_set MPlayExtenderWorkCopy, SoundDriverCalculateStereoVolume + 0xe
	.global m4aSoundModeWorkCopy
	.thumb_set m4aSoundModeWorkCopy, MPlayMainTrackResetCheck
	.global MPlayOpenWorkCopy
	.thumb_set MPlayOpenWorkCopy, MPlayMainReturn
