@ The tail of an older copy of MusicPlayer2000's MPlayMain, kept beside the leftover ply_note,
@ which alone refers to it: its 232 bytes are those of the MPlayMain in
@ games/common/sdk/sound/clear_buffer.s, which this game keeps unreferenced, from .L17 up to its
@ final bx r3. It starts in the middle of the body and stops short of its return; its bl and
@ branches keep that function's offsets, and its two backward branches land outside it. It keeps
@ r11 as an ordinary register (mov r4, r11) and restores its callee saves by popping them into
@ low registers, as MPlayMain does. LeftoverSoundDriverStaleCallTarget and
@ LeftoverSoundDriverStaleFreqCall are labels inside it.
@ Why the MPlayMain tail is assembly:
@ Line 68, tst r1, r0: neither alchemy-gcc nor old_agbcc prints Thumb tst. Line 95,
@ tst r0, r3, in LeftoverSoundDriverStaleCallTarget, is another.
@ MusicTrackHandleNoteLeftover's bytes are those of the ply_note in clear_buffer.s, which this
@ game keeps unreferenced, but for its last pool word, left 0, and its six bl keep that function's
@ offsets, so from here they land elsewhere, the first on ply_note_save_free inside ply_note.
@ Why MusicTrackHandleNoteLeftover is assembly:
@ Line 209, tst r0, r2: neither alchemy-gcc nor old_agbcc prints Thumb tst.
@ The next five functions' bytes are those of ply_endtie, clear_modM, ld_r3_tp_adr_i_unchecked,
@ ply_lfos and ply_mod (games/common/sdk/sound/clear_buffer.s).
@ Why MusicTrackClearModulationStateLeftover and MusicTrackReadCommandByteLeftover are assembly:
@ They are the older copies of clear_modM and ld_r3_tp_adr_i_unchecked, MusicPlayer2000's
@ assembly as pret's m4a_1.s has it, and keep r0 to r2 for their callers.
@ Why MusicTrackReleaseKeyLeftover is assembly:
@ Line 466, tst r2, r4: neither alchemy-gcc nor old_agbcc prints Thumb tst.
@ Why MusicTrackSetLfoSpeedFromCommandLeftover and MusicTrackSetModulationFromCommandLeftover
@ are assembly:
@ Each returns with bx ip (lines 526 and 537): alchemy-gcc and old_agbcc bx only to lr or
@ r0-r3.
@ The copy of MidiKeyToFreq these functions call, MidiKeyToFreqWorkCopy, is C
@ (midi_key_to_freq_work_copy.c), linked after them.
	.syntax unified
	.include "games/common/sdk/sound/sound_info.inc"

	.section .text,"ax",%progbits
	.balign 2
	.thumb
	mov	r3, r10
	mov	r4, r11
	subs	r6, #1
	ble.n	.Lleftover_tick_end
	movs	r0, #80
	adds	r5, r5, r0
	lsls	r3, r3, #1
	b.n	. - 294
.Lleftover_tick_end:
	ldr	r0, [r7, #12]
	adds	r0, #1
	str	r0, [r7, #12]
	cmp	r4, #0
	bne.n	.Lleftover_tempo_sub
	movs	r0, #128
	lsls	r0, r0, #24
	str	r0, [r7, #4]
	b.n	.Lleftover_mplay_done
.Lleftover_tempo_sub:
	str	r4, [r7, #4]
	ldrh	r0, [r7, #34]
	subs	r0, #150
	strh	r0, [r7, #34]
	cmp	r0, #150
	bcc.n	.Lleftover_update_init
	b.n	. - 334
.Lleftover_update_init:
	ldrb	r2, [r7, #8]
	ldr	r5, [r7, #44]
.Lleftover_update_track:
	ldrb	r0, [r5, #0]
	movs	r1, #128
	tst	r1, r0
	beq.n	.Lleftover_update_track_next
	movs	r1, #15
	tst	r1, r0
	beq.n	.Lleftover_update_track_next
	mov	r9, r2
	adds	r0, r7, #0
	adds	r1, r5, #0
	bl	slSoundUpdateBGMRamps + 0xc4
	ldr	r4, [r5, #32]
	cmp	r4, #0
	beq.n	.Lleftover_update_track_clear
.Lleftover_update_note:
	ldrb	r1, [r4, #0]
	movs	r0, #199
	tst	r0, r1
	bne.n	.Lleftover_update_note_live
	adds	r0, r4, #0
	bl	ply_note_save_free + 0x84
	b.n	.Lleftover_update_note_next
.Lleftover_update_note_live:
	ldrb	r0, [r4, #1]
LeftoverSoundDriverStaleCallTarget:
	movs	r6, #7
	ands	r6, r0
	ldrb	r3, [r5, #0]
	movs	r0, #3
	tst	r0, r3
	beq.n	.Lleftover_update_pitch
	bl	MusicTrackHandleNoteLeftover + 0x54
	cmp	r6, #0
	beq.n	.Lleftover_update_pitch
	ldrb	r0, [r4, #29]
	movs	r1, #1
	orrs	r0, r1
	strb	r0, [r4, #29]
.Lleftover_update_pitch:
	ldrb	r3, [r5, #0]
	movs	r0, #12
	tst	r0, r3
	beq.n	.Lleftover_update_note_next
	ldrb	r1, [r4, #8]
	movs	r0, #8
	ldrsb	r0, [r5, r0]
	adds	r2, r1, r0
	bpl.n	.Lleftover_update_key_clamped
	movs	r2, #0
.Lleftover_update_key_clamped:
	cmp	r6, #0
	beq.n	.Lleftover_update_pcm_freq
	mov	r0, r8
	ldr	r3, [r0, #48]
	adds	r1, r2, #0
	ldrb	r2, [r5, #9]
	adds	r0, r6, #0
	bl	MusicTrackHandleNoteLeftover
	str	r0, [r4, #32]
	ldrb	r0, [r4, #29]
	movs	r1, #2
	orrs	r0, r1
	strb	r0, [r4, #29]
	b.n	.Lleftover_update_note_next
.Lleftover_update_pcm_freq:
	adds	r1, r2, #0
	ldrb	r2, [r5, #9]
	ldr	r0, [r4, #36]
	.thumb_func
LeftoverSoundDriverStaleFreqCall:
	bl	MidiKeyToFreqWorkCopy + 0x84
	str	r0, [r4, #32]
.Lleftover_update_note_next:
	ldr	r4, [r4, #52]
	cmp	r4, #0
	bne.n	.Lleftover_update_note
.Lleftover_update_track_clear:
	ldrb	r0, [r5, #0]
	movs	r1, #240
	ands	r0, r1
	strb	r0, [r5, #0]
	mov	r2, r9
.Lleftover_update_track_next:
	subs	r2, #1
	ble.n	.Lleftover_mplay_done
	movs	r0, #80
	adds	r5, r5, r0
	bgt.n	.Lleftover_update_track
.Lleftover_mplay_done:
	ldr	r0, [pc, #24]		@ truncated copy: reaches into MusicTrackHandleNoteLeftover
	str	r0, [r7, #52]
	pop	{r0, r1, r2, r3, r4, r5, r6, r7}
	mov	r8, r0
	mov	r9, r1
	mov	r10, r2
	mov	r11, r3
	pop	{r3}

	.thumb_func
MusicTrackHandleNoteLeftover:
	push	{r4, r5, r6, r7, lr}
	mov	r4, r8
	mov	r5, r9
	mov	r6, sl
	mov	r7, fp
	push	{r4, r5, r6, r7}
	sub	sp, #24
	str	r1, [sp, #0]
	adds	r5, r2, #0
	ldr	r1, .L_leftover_sound_info_ptr
	ldr	r1, [r1, #0]
	str	r1, [sp, #4]
	ldr	r1, .L_leftover_clock_table
	adds	r0, r0, r1
	ldrb	r0, [r0, #0]
	strb	r0, [r5, #4]
	ldr	r3, [r5, #64]
	ldrb	r0, [r3, #0]
	cmp	r0, #128
	bcs.n	.Lleftover_note_args_done
	strb	r0, [r5, #5]
	adds	r3, #1
	ldrb	r0, [r3, #0]
	cmp	r0, #128
	bcs.n	.Lleftover_note_store_cursor
	strb	r0, [r5, #6]
	adds	r3, #1
	ldrb	r0, [r3, #0]
	cmp	r0, #128
	bcs.n	.Lleftover_note_store_cursor
	ldrb	r1, [r5, #4]
	adds	r1, r1, r0
	strb	r1, [r5, #4]
	adds	r3, #1
.Lleftover_note_store_cursor:
	str	r3, [r5, #64]
.Lleftover_note_args_done:
	movs	r0, #0
	str	r0, [sp, #20]
	adds	r4, r5, #0
	adds	r4, #36
	ldrb	r2, [r4, #0]
	movs	r0, #192
	tst	r0, r2
	beq.n	.Lleftover_note_plain_voice
	ldrb	r3, [r5, #5]
	movs	r0, #64
	tst	r0, r2
	beq.n	.Lleftover_note_key_index
	ldr	r1, [r5, #44]
	adds	r1, r1, r3
	ldrb	r0, [r1, #0]
	b.n	.Lleftover_note_subvoice
.Lleftover_note_key_index:
	adds	r0, r3, #0
.Lleftover_note_subvoice:
	lsls	r1, r0, #1
	adds	r1, r1, r0
	lsls	r1, r1, #2
	ldr	r0, [r5, #40]
	adds	r1, r1, r0
	mov	r9, r1
	mov	r6, r9
	ldrb	r1, [r6, #0]
	movs	r0, #192
	tst	r0, r1
	beq.n	.Lleftover_note_subvoice_ok
	b.n	.Lleftover_note_done
.Lleftover_note_subvoice_ok:
	movs	r0, #128
	tst	r0, r2
	beq.n	.Lleftover_note_key_known
	ldrb	r1, [r6, #3]
	movs	r0, #128
	tst	r0, r1
	beq.n	.Lleftover_note_voice_key
	subs	r1, #192
	lsls	r1, r1, #1
	str	r1, [sp, #20]
.Lleftover_note_voice_key:
	ldrb	r3, [r6, #1]
	b.n	.Lleftover_note_key_known
.Lleftover_note_plain_voice:
	mov	r9, r4
	ldrb	r3, [r5, #5]
.Lleftover_note_key_known:
	str	r3, [sp, #8]
	ldr	r6, [sp, #0]
	ldrb	r1, [r6, #9]
	ldrb	r0, [r5, #29]
	adds	r0, r0, r1
	cmp	r0, #255
	bls.n	.Lleftover_note_priority_known
	movs	r0, #255
.Lleftover_note_priority_known:
	str	r0, [sp, #16]
	mov	r6, r9
	ldrb	r0, [r6, #0]
	movs	r6, #7
	ands	r6, r0
	str	r6, [sp, #12]
	beq.n	.Lleftover_note_find_pcm
	ldr	r0, [sp, #4]
	ldr	r4, [r0, #28]
	cmp	r4, #0
	bne.n	.Lleftover_note_cgb
	b.n	.Lleftover_note_done
.Lleftover_note_cgb:
	subs	r6, #1
	lsls	r0, r6, #6
	adds	r4, r4, r0
	ldrb	r1, [r4, #0]
	movs	r0, #199
	tst	r0, r1
	beq.n	.Lleftover_note_take
	movs	r0, #64
	tst	r0, r1
	bne.n	.Lleftover_note_take
	ldrb	r1, [r4, #19]
	ldr	r0, [sp, #16]
	cmp	r1, r0
	bcc.n	.Lleftover_note_take
	beq.n	.Lleftover_note_cgb_tie
	b.n	.Lleftover_note_done
.Lleftover_note_cgb_tie:
	ldr	r0, [r4, #44]
	cmp	r0, r5
	bcs.n	.Lleftover_note_take
	b.n	.Lleftover_note_done
.Lleftover_note_find_pcm:
	ldr	r6, [sp, #16]
	adds	r7, r5, #0
	movs	r2, #0
	mov	r8, r2
	ldr	r4, [sp, #4]
	ldrb	r3, [r4, #6]
	adds	r4, #80
.Lleftover_note_scan:
	ldrb	r1, [r4, #0]
	movs	r0, #199
	tst	r0, r1
	beq.n	.Lleftover_note_take
	movs	r0, #64
	tst	r0, r1
	beq.n	.Lleftover_note_scan_active
	cmp	r2, #0
	bne.n	.Lleftover_note_scan_compare
	adds	r2, #1
	ldrb	r6, [r4, #19]
	ldr	r7, [r4, #44]
	b.n	.Lleftover_note_scan_take
.Lleftover_note_scan_active:
	cmp	r2, #0
	bne.n	.Lleftover_note_scan_next
.Lleftover_note_scan_compare:
	ldrb	r0, [r4, #19]
	cmp	r0, r6
	bcs.n	.Lleftover_note_scan_tie
	adds	r6, r0, #0
	ldr	r7, [r4, #44]
	b.n	.Lleftover_note_scan_take
.Lleftover_note_scan_tie:
	bhi.n	.Lleftover_note_scan_next
	ldr	r0, [r4, #44]
	cmp	r0, r7
	bls.n	.Lleftover_note_scan_same
	adds	r7, r0, #0
	b.n	.Lleftover_note_scan_take
.Lleftover_note_scan_same:
	bcc.n	.Lleftover_note_scan_next
.Lleftover_note_scan_take:
	mov	r8, r4
.Lleftover_note_scan_next:
	adds	r4, #64
	subs	r3, #1
	bgt.n	.Lleftover_note_scan
	mov	r4, r8
	cmp	r4, #0
	beq.n	.Lleftover_note_done
.Lleftover_note_take:
	adds	r0, r4, #0
	bl	ply_note_save_free
	movs	r1, #0
	str	r1, [r4, #48]
	ldr	r3, [r5, #32]
	str	r3, [r4, #52]
	cmp	r3, #0
	beq.n	.Lleftover_note_linked
	str	r4, [r3, #48]
.Lleftover_note_linked:
	str	r4, [r5, #32]
	str	r5, [r4, #44]
	ldrb	r0, [r5, #27]
	strb	r0, [r5, #28]
	cmp	r0, r1
	beq.n	.Lleftover_note_output
	adds	r1, r5, #0
	bl	MusicTrackClearModulationStateLeftover
.Lleftover_note_output:
	ldr	r0, [sp, #0]
	adds	r1, r5, #0
	bl	slSoundUpdateBGMRamps + 0x40
	ldr	r0, [r5, #4]
	str	r0, [r4, #16]
	ldr	r0, [sp, #16]
	strb	r0, [r4, #19]
	ldr	r0, [sp, #8]
	strb	r0, [r4, #8]
	ldr	r0, [sp, #20]
	strb	r0, [r4, #20]
	mov	r6, r9
	ldrb	r0, [r6, #0]
	strb	r0, [r4, #1]
	ldr	r7, [r6, #4]
	str	r7, [r4, #36]
	ldr	r0, [r6, #8]
	str	r0, [r4, #4]
	ldrh	r0, [r5, #30]
	strh	r0, [r4, #12]
	bl	LeftoverSoundDriverStaleFreqCall
	ldrb	r1, [r4, #8]
	movs	r0, #8
	ldrsb	r0, [r5, r0]
	adds	r3, r1, r0
	bpl.n	.Lleftover_note_key_clamped
	movs	r3, #0
.Lleftover_note_key_clamped:
	ldr	r6, [sp, #12]
	cmp	r6, #0
	beq.n	.Lleftover_note_pcm_frequency
	mov	r6, r9
	ldrb	r0, [r6, #2]
	strb	r0, [r4, #30]
	ldrb	r1, [r6, #3]
	movs	r0, #128
	tst	r0, r1
	bne.n	.Lleftover_note_sweep_default
	movs	r0, #112
	tst	r0, r1
	bne.n	.Lleftover_note_sweep_store
.Lleftover_note_sweep_default:
	movs	r1, #8
.Lleftover_note_sweep_store:
	strb	r1, [r4, #31]
	ldrb	r2, [r5, #9]
	adds	r1, r3, #0
	ldr	r0, [sp, #12]
	ldr	r3, [sp, #4]
	ldr	r3, [r3, #48]
	bl	LeftoverSoundDriverStaleCallTarget
	b.n	.Lleftover_note_start
.Lleftover_note_pcm_frequency:
	ldrb	r2, [r5, #9]
	adds	r1, r3, #0
	adds	r0, r7, #0
	bl	MidiKeyToFreqWorkCopy
.Lleftover_note_start:
	str	r0, [r4, #32]
	movs	r0, #128
	strb	r0, [r4, #0]
	ldrb	r1, [r5, #0]
	movs	r0, #240
	ands	r0, r1
	strb	r0, [r5, #0]
.Lleftover_note_done:
	add	sp, #24
	pop	{r0, r1, r2, r3, r4, r5, r6, r7}
	mov	r8, r0
	mov	r9, r1
	mov	sl, r2
	mov	fp, r3
	pop	{r0}
	bx	r0
	.2byte	0x0000
.L_leftover_sound_info_ptr:
	.4byte	SOUND_INFO_PTR
.L_leftover_clock_table:
	.4byte	0x00000000

	.thumb_func
MusicTrackReleaseKeyLeftover:
	push	{r4, r5}
	ldr	r2, [r1, #64]
	ldrb	r3, [r2, #0]
	cmp	r3, #128
	bcs.n	.Lleftover_release_same_key
	strb	r3, [r1, #5]
	adds	r2, #1
	str	r2, [r1, #64]
	b.n	.Lleftover_release_key_known
.Lleftover_release_same_key:
	ldrb	r3, [r1, #5]
.Lleftover_release_key_known:
	ldr	r1, [r1, #32]
	cmp	r1, #0
	beq.n	.Lleftover_release_done
	movs	r4, #131
	movs	r5, #64
.Lleftover_release_note:
	ldrb	r2, [r1, #0]
	tst	r2, r4
	beq.n	.Lleftover_release_next
	tst	r2, r5
	bne.n	.Lleftover_release_next
	ldrb	r0, [r1, #17]
	cmp	r0, r3
	bne.n	.Lleftover_release_next
	movs	r0, #64
	orrs	r2, r0
	strb	r2, [r1, #0]
	b.n	.Lleftover_release_done
.Lleftover_release_next:
	ldr	r1, [r1, #52]
	cmp	r1, #0
	bne.n	.Lleftover_release_note
.Lleftover_release_done:
	pop	{r4, r5}
	bx	lr

	.balign 4, 0
	.thumb
	.thumb_func
MusicTrackClearModulationStateLeftover:
	movs	r2, #0
	strb	r2, [r1, #22]
	strb	r2, [r1, #26]
	ldrb	r2, [r1, #24]
	cmp	r2, #0
	bne.n	.Lleftover_modulation_volume
	movs	r2, #12
	b.n	.Lleftover_modulation_flags
.Lleftover_modulation_volume:
	movs	r2, #3
.Lleftover_modulation_flags:
	ldrb	r3, [r1, #0]
	orrs	r3, r2
	strb	r3, [r1, #0]
	bx	lr

	.balign 4, 0
	.thumb
	.thumb_func
MusicTrackReadCommandByteLeftover:
	ldr	r2, [r1, #64]
	adds	r3, r2, #1
	str	r3, [r1, #64]
	ldrb	r3, [r2, #0]
	bx	lr

	.balign 4, 0
	.thumb
	.thumb_func
MusicTrackSetLfoSpeedFromCommandLeftover:
	mov	ip, lr
	bl	MusicTrackReadCommandByteLeftover
	strb	r3, [r1, #25]
	cmp	r3, #0
	bne.n	.Lleftover_lfo_speed_done
	bl	MusicTrackClearModulationStateLeftover
.Lleftover_lfo_speed_done:
	bx	ip
	.2byte	0x0000
	.thumb_func
MusicTrackSetModulationFromCommandLeftover:
	mov	ip, lr
	bl	MusicTrackReadCommandByteLeftover
	strb	r3, [r1, #23]
	cmp	r3, #0
	bne.n	.Lleftover_modulation_done
	bl	MusicTrackClearModulationStateLeftover
.Lleftover_modulation_done:
	bx	ip
@ Zero fill that word-aligns MidiKeyToFreqWorkCopy, linked next; the link's own fill would be a nop.
	.2byte	0x0000
