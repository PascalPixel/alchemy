@ MPlayMain and ply_note here are weak names. The Broken Seal's driver runs
@ them from here. The Lost Age links its own pair from its mplay_main.s,
@ which take the names, and keeps these bytes in the cartridge unreferenced.
@ The functions are MusicPlayer2000's, checked against pret's public m4a_1.s, and the names are
@ pret's; pret leaves ld_r3_tp_adr_i's second entry, ld_r3_tp_adr_i_r2 (ply_port enters it with
@ the address already in r2), unnamed. ChnVolSetAsm reads the channel in r4 and the track in r5
@ without an argument move or save.
@ RealClearChain, ply_pend, clear_modM and ld_r3_tp_adr_i_unchecked sit where pret's m4a_1.s has
@ them, after SoundMainBTM, ply_patt and ply_endtie.
@ Why SoundMainBTM is assembly:
@ Line 84, stmia r0!, {r1, r2, r3, r4}: alchemy-gcc and old_agbcc move at most 3 registers.
@ Why RealClearChain is assembly:
@ It is MusicPlayer2000's assembly, as pret's m4a_1.s has it; its C matches too, but only with
@ a local carrying the NULL the note's track takes.
@ Why ply_fine is assembly:
@ Line 130, tst r0, r1: neither alchemy-gcc nor old_agbcc prints Thumb tst.
@ Why MPlayJumpTableCopy is assembly:
@ Line 161, bx ip: alchemy-gcc and old_agbcc bx only to lr or r0-r3.
@ Why ldrb_r3_r2 is assembly:
@ Line 167, ldrb r3, [r2, #0], its last instruction, falls into chk_adr_r2: alchemy-gcc and
@ old_agbcc end a function with a return, a noreturn one too.
@ Why chk_adr_r2 is assembly:
@ Line 171, push {r0}: alchemy-gcc and old_agbcc push r0 only with r1-r3, to spill a variadic
@ function's arguments.
@ Why ld_r3_tp_adr_i is assembly:
@ Line 191, ldr r2, [r1, #MPT_CURSOR], its last instruction, falls into ld_r3_tp_adr_i_r2: alchemy-gcc
@ and old_agbcc end a function with a return, a noreturn one too.
@ Why ld_r3_tp_adr_i_r2 is assembly:
@ Line 198, b.n chk_adr_r2, jumps to another function: alchemy-gcc and old_agbcc print b only to
@ a label of the function itself, and have no Thumb sibling call.
@ Why ply_goto is assembly:
@ It is MusicPlayer2000's assembly, as pret's m4a_1.s has it, and ply_patt and ply_rept branch
@ into it, ply_rept into the middle of its body.
@ Why ply_patt is assembly:
@ Line 235, b.n ply_goto, jumps to another function: alchemy-gcc and old_agbcc print b only to a
@ label of the function itself, and have no Thumb sibling call.
@ Why ply_pend is assembly:
@ It is MusicPlayer2000's assembly, as pret's m4a_1.s has it: it hands r0 and r1 back as it
@ found them, and its C matched only with every value pinned to a register.
@ Why ply_rept is assembly:
@ Line 268, b.n .Lgoto_jump, jumps into ply_goto's body: alchemy-gcc and old_agbcc print b only
@ to a label of the function itself.
@ Why ply_prio to ply_port are assembly:
@ Each returns with bx ip (lines 293, 307, 319, 344, 357, 371, 384, 396, 405,
@ 422, 435 and 448): alchemy-gcc and old_agbcc bx only to lr or r0-r3.
@ Why m4aSoundVSync is assembly:
@ Line 464, bgt, reads the flags of subs r1, #1 (line 462) past a strb: alchemy-gcc and old_agbcc
@ print a cmp or cmn right before each conditional branch.
@ Why MPlayMain is assembly:
@ Line 548, tst r1, r0: neither alchemy-gcc nor old_agbcc prints Thumb tst.
@ Why call_r3 is assembly:
@ Line 828, bx r3, its only instruction: alchemy-gcc and old_agbcc bx r3 only to return, after
@ popping the return address into it.
@ Why TrackStop is assembly:
@ Line 843, tst r0, r1: neither alchemy-gcc nor old_agbcc prints Thumb tst.
@ Why ChnVolSetAsm is assembly:
@ It takes the channel in r4 and the track in r5, outside the calling convention, as pret's
@ m4a_1.s has it.
@ Why ply_note is assembly:
@ Line 952, tst r0, r2: neither alchemy-gcc nor old_agbcc prints Thumb tst.
@ Why ply_endtie is assembly:
@ Line 1209, tst r2, r4: neither alchemy-gcc nor old_agbcc prints Thumb tst.
@ Why clear_modM is assembly:
@ It is MusicPlayer2000's assembly, as pret's m4a_1.s has it: ply_lfos and ply_mod call it
@ and keep using r0, r1 and ip after it, and its C matched only with every value pinned to a
@ register.
@ Why ld_r3_tp_adr_i_unchecked is assembly:
@ It gives the byte back in r3, outside the calling convention, and keeps r0 to r2 for its
@ caller, as pret's m4a_1.s has it.
@ Why ply_lfos and ply_mod are assembly:
@ Each returns with bx ip (lines 1271 and 1284): alchemy-gcc and old_agbcc bx only to lr or
@ r0-r3.
	.include "games/common/sdk/sound/sound_info.inc"
.syntax unified
	.thumb
	.global SoundMainBTM
	.thumb_func
SoundMainBTM:
	mov	ip, r4
	movs	r1, #0
	movs	r2, #0
	movs	r3, #0
	movs	r4, #0
	stmia	r0!, {r1, r2, r3, r4}
	stmia	r0!, {r1, r2, r3, r4}
	stmia	r0!, {r1, r2, r3, r4}
	stmia	r0!, {r1, r2, r3, r4}
	mov	r4, ip
	bx	lr
	.2byte	0x0000

	.balign 4, 0
	.thumb
	.global RealClearChain
	.thumb_func
RealClearChain:
	ldr	r3, [r0, #SC_TRACK]
	cmp	r3, #0
	beq.n	.Lunchain_done
	ldr	r1, [r0, #SC_NEXT]
	ldr	r2, [r0, #SC_PREVIOUS]
	cmp	r2, #0
	beq.n	.Lunchain_first
	str	r1, [r2, #SC_NEXT]
	b.n	.Lunchain_next
.Lunchain_first:
	str	r1, [r3, #MPT_NOTES]
.Lunchain_next:
	cmp	r1, #0
	beq.n	.Lunchain_clear
	str	r2, [r1, #SC_PREVIOUS]
.Lunchain_clear:
	movs	r1, #0
	str	r1, [r0, #SC_TRACK]
.Lunchain_done:
	bx	lr
	.balign 4, 0
	.thumb
	.global ply_fine
	.thumb_func
ply_fine:
	push	{r4, r5, lr}
	adds	r5, r1, #0
	ldr	r4, [r5, #MPT_NOTES]
	cmp	r4, #0
	beq.n	.Lfinish_done
.Lfinish_note:
	ldrb	r1, [r4, #SC_STATE]
	movs	r0, #199
	tst	r0, r1
	beq.n	.Lfinish_detach
	movs	r0, #64
	orrs	r1, r0
	strb	r1, [r4, #SC_STATE]
.Lfinish_detach:
	adds	r0, r4, #0
	bl	RealClearChain
	ldr	r4, [r4, #SC_NEXT]
	cmp	r4, #0
	bne.n	.Lfinish_note
.Lfinish_done:
	movs	r0, #0
	strb	r0, [r5, #MPT_FLAGS]
	pop	{r4, r5}
	pop	{r0}
	bx	r0
	.2byte	0x0000
	.global MPlayJumpTableCopy
	.thumb_func
MPlayJumpTableCopy:
	mov	ip, lr
	movs	r1, #36
	ldr	r2, .Lcommand_table_source
.Lload_entry:
	ldr	r3, [r2, #0]
	bl	chk_adr_r2
	stmia	r0!, {r3}
	adds	r2, #4
	subs	r1, #1
	bgt.n	.Lload_entry
	bx	ip
	.2byte 0

	.global ldrb_r3_r2
	.thumb_func
ldrb_r3_r2:
	ldrb	r3, [r2, #0]
	.global chk_adr_r2
	.thumb_func
chk_adr_r2:
	push	{r0}
	lsrs	r0, r2, #25
	bne.n	.Lcheck_return
	ldr	r0, .Lcommand_table_source
	cmp	r2, r0
	bcc.n	.Lcheck_clear
	lsrs	r0, r2, #14
	beq.n	.Lcheck_return
.Lcheck_clear:
	movs	r3, #0
.Lcheck_return:
	pop	{r0}
	bx	lr
	.align 2
.Lcommand_table_source:
	.4byte MPlayJumpTableTemplate

	.global ld_r3_tp_adr_i
	.thumb_func
ld_r3_tp_adr_i:
	ldr	r2, [r1, #MPT_CURSOR]
	.global ld_r3_tp_adr_i_r2
	.thumb_func
ld_r3_tp_adr_i_r2:
	adds	r3, r2, #1
	str	r3, [r1, #MPT_CURSOR]
	ldrb	r3, [r2, #0]
	b.n	chk_adr_r2
	.2byte 0

.global ply_goto
	.thumb_func
ply_goto:
	push	{lr}
.Lgoto_jump:
	ldr	r2, [r1, #MPT_CURSOR]
	ldrb	r0, [r2, #3]
	lsls	r0, r0, #8
	ldrb	r3, [r2, #2]
	orrs	r0, r3
	lsls	r0, r0, #8
	ldrb	r3, [r2, #1]
	orrs	r0, r3
	lsls	r0, r0, #8
	bl	ldrb_r3_r2
	orrs	r0, r3
	str	r0, [r1, #MPT_CURSOR]
	pop	{r0}
	bx	r0

.global ply_patt
	.thumb_func
ply_patt:
	ldrb	r2, [r1, #MPT_PATTERN_DEPTH]
	cmp	r2, #3
	bcs.n	.Lpattern_full
	lsls	r2, r2, #2
	adds	r3, r1, r2
	ldr	r2, [r1, #MPT_CURSOR]
	adds	r2, #4
	str	r2, [r3, #MPT_PATTERN_RETURNS]
	ldrb	r2, [r1, #MPT_PATTERN_DEPTH]
	adds	r2, #1
	strb	r2, [r1, #MPT_PATTERN_DEPTH]
	b.n	ply_goto
.Lpattern_full:
	b.n	ply_fine
	.2byte 0

	.balign 4, 0
	.thumb
	.global ply_pend
	.thumb_func
ply_pend:
	ldrb	r2, [r1, #MPT_PATTERN_DEPTH]
	cmp	r2, #0
	beq.n	.Lpattern_end_done
	subs	r2, #1
	strb	r2, [r1, #MPT_PATTERN_DEPTH]
	lsls	r2, r2, #2
	adds	r3, r1, r2
	ldr	r2, [r3, #MPT_PATTERN_RETURNS]
	str	r2, [r1, #MPT_CURSOR]
.Lpattern_end_done:
	bx	lr
	.balign 4, 0
	.thumb
	.global ply_rept
	.thumb_func
ply_rept:
	push	{lr}
	ldr	r2, [r1, #MPT_CURSOR]
	ldrb	r3, [r2, #0]
	cmp	r3, #0
	bne.n	.Lrepeat_count
	adds	r2, #1
	str	r2, [r1, #MPT_CURSOR]
	b.n	.Lgoto_jump
.Lrepeat_count:
	ldrb	r3, [r1, #MPT_REPEAT_COUNT]
	adds	r3, #1
	strb	r3, [r1, #MPT_REPEAT_COUNT]
	mov	ip, r3
	bl	ld_r3_tp_adr_i
	cmp	ip, r3
	bcs.n	.Lrepeat_done
	b.n	.Lgoto_jump
.Lrepeat_done:
	movs	r3, #0
	strb	r3, [r1, #MPT_REPEAT_COUNT]
	adds	r2, #5
	str	r2, [r1, #MPT_CURSOR]
	pop	{r0}
	bx	r0
	.2byte 0

.global ply_prio
	.thumb_func
ply_prio:
	mov	ip, lr
	bl	ld_r3_tp_adr_i
	strb	r3, [r1, #MPT_PRIORITY]
	bx	ip

	.balign 4, 0
.global ply_tempo
	.thumb_func
ply_tempo:
	mov	ip, lr
	bl	ld_r3_tp_adr_i
	lsls	r3, r3, #1
	strh	r3, [r0, #MP_TEMPO]
	ldrh	r2, [r0, #MP_TEMPO_SCALE]
	muls	r3, r2
	lsrs	r3, r3, #8
	strh	r3, [r0, #MP_TEMPO_STEP]
	bx	ip

.global ply_keysh
	.thumb_func
ply_keysh:
	mov	ip, lr
	bl	ld_r3_tp_adr_i
	strb	r3, [r1, #MPT_KEY_OFFSET_A]
	ldrb	r3, [r1, #MPT_FLAGS]
	movs	r2, #12
	orrs	r3, r2
	strb	r3, [r1, #MPT_FLAGS]
	bx	ip

	.balign 4, 0
.global ply_voice
	.thumb_func
ply_voice:
	mov	ip, lr
	ldr	r2, [r1, #MPT_CURSOR]
	ldrb	r3, [r2, #0]
	adds	r2, #1
	str	r2, [r1, #MPT_CURSOR]
	lsls	r2, r3, #1
	adds	r2, r2, r3
	lsls	r2, r2, #2
	ldr	r3, [r0, #MP_VOICES]
	adds	r2, r2, r3
	ldr	r3, [r2, #TONE_KIND]
	bl	chk_adr_r2
	str	r3, [r1, #MPT_VOICE]
	ldr	r3, [r2, #TONE_TARGET]
	bl	chk_adr_r2
	str	r3, [r1, #MPT_VOICE_TARGET]
	ldr	r3, [r2, #TONE_ATTACK]
	bl	chk_adr_r2
	str	r3, [r1, #MPT_VOICE_ATTACK]
	bx	ip

	.balign 4, 0
.global ply_vol
	.thumb_func
ply_vol:
	mov	ip, lr
	bl	ld_r3_tp_adr_i
	strb	r3, [r1, #MPT_VOLUME]
	ldrb	r3, [r1, #MPT_FLAGS]
	movs	r2, #3
	orrs	r3, r2
	strb	r3, [r1, #MPT_FLAGS]
	bx	ip

	.balign 4, 0
.global ply_pan
	.thumb_func
ply_pan:
	mov	ip, lr
	bl	ld_r3_tp_adr_i
	subs	r3, #64
	strb	r3, [r1, #MPT_PAN]
	ldrb	r3, [r1, #MPT_FLAGS]
	movs	r2, #3
	orrs	r3, r2
	strb	r3, [r1, #MPT_FLAGS]
	bx	ip

.global ply_bend
	.thumb_func
ply_bend:
	mov	ip, lr
	bl	ld_r3_tp_adr_i
	subs	r3, #64
	strb	r3, [r1, #MPT_BEND]
	ldrb	r3, [r1, #MPT_FLAGS]
	movs	r2, #12
	orrs	r3, r2
	strb	r3, [r1, #MPT_FLAGS]
	bx	ip

.global ply_bendr
	.thumb_func
ply_bendr:
	mov	ip, lr
	bl	ld_r3_tp_adr_i
	strb	r3, [r1, #MPT_BEND_RANGE]
	ldrb	r3, [r1, #MPT_FLAGS]
	movs	r2, #12
	orrs	r3, r2
	strb	r3, [r1, #MPT_FLAGS]
	bx	ip

	.balign 4, 0
.global ply_lfodl
	.thumb_func
ply_lfodl:
	mov	ip, lr
	bl	ld_r3_tp_adr_i
	strb	r3, [r1, #MPT_LFO_DELAY]
	bx	ip

	.balign 4, 0
.global ply_modt
	.thumb_func
ply_modt:
	mov	ip, lr
	bl	ld_r3_tp_adr_i
	ldrb	r0, [r1, #MPT_MOD_TARGET]
	cmp	r0, r3
	beq.n	.Ltarget_same
	strb	r3, [r1, #MPT_MOD_TARGET]
	ldrb	r3, [r1, #MPT_FLAGS]
	movs	r2, #15
	orrs	r3, r2
	strb	r3, [r1, #MPT_FLAGS]
.Ltarget_same:
	bx	ip

.global ply_tune
	.thumb_func
ply_tune:
	mov	ip, lr
	bl	ld_r3_tp_adr_i
	subs	r3, #64
	strb	r3, [r1, #MPT_TUNE]
	ldrb	r3, [r1, #MPT_FLAGS]
	movs	r2, #12
	orrs	r3, r2
	strb	r3, [r1, #MPT_FLAGS]
	bx	ip

.global ply_port
	.thumb_func
ply_port:
	mov	ip, lr
	ldr	r2, [r1, #MPT_CURSOR]
	ldrb	r3, [r2, #0]
	adds	r2, #1
	ldr	r0, .Lport_io_base
	adds	r0, r0, r3
	bl	ld_r3_tp_adr_i_r2
	strb	r3, [r0, #0]
	bx	ip
.Lport_io_base:
	.4byte REG_NR10
	.global m4aSoundVSync
	.thumb_func
m4aSoundVSync:
	ldr r0, .Lmplay_sound_info
	ldr r0, [r0, #0]
	ldr r2, .Lmplay_ident
	ldr r3, [r0, #SI_IDENT]
	subs r3, r3, r2
	cmp r3, #1
	bhi .Ltimer_done
	ldrb r1, [r0, #SI_TRANSFER_COUNTDOWN]
	subs r1, #1
	strb r1, [r0, #SI_TRANSFER_COUNTDOWN]
	bgt .Ltimer_done
	ldrb r1, [r0, #SI_TRANSFER_PERIOD]
	strb r1, [r0, #SI_TRANSFER_COUNTDOWN]
	ldr r2, .Lvsync_dma_base
	ldr r1, [r2, #REG_DMA1CNT - REG_DMA1SAD]
	lsls r1, r1, #7
	bcc .Ltimer_second
	ldr r1, .Lvsync_dma_stop
	str r1, [r2, #REG_DMA1CNT - REG_DMA1SAD]
.Ltimer_second:
	ldr r1, [r2, #REG_DMA2CNT - REG_DMA1SAD]
	lsls r1, r1, #7
	bcc .Ltimer_restart
	ldr r1, .Lvsync_dma_stop
	str r1, [r2, #REG_DMA2CNT - REG_DMA1SAD]
.Ltimer_restart:
	movs r1, #4
	lsls r1, r1, #8
	strh r1, [r2, #REG_DMA1CNT_H - REG_DMA1SAD]
	strh r1, [r2, #REG_DMA2CNT_H - REG_DMA1SAD]
	movs r1, #182
	lsls r1, r1, #8
	strh r1, [r2, #REG_DMA1CNT_H - REG_DMA1SAD]
	strh r1, [r2, #REG_DMA2CNT_H - REG_DMA1SAD]
.Ltimer_done:
	bx lr
	.balign 4, 0
.Lvsync_dma_base:
	.4byte REG_DMA1SAD
.Lvsync_dma_stop:
	.4byte DMA_SOUND_STOP
	.weak MPlayMain
	.thumb_func
MPlayMain:
	ldr	r2, .Lmplay_ident
	ldr	r3, [r0, #MP_IDENT]
	cmp	r2, r3
	beq.n	.Lident_matches
	bx	lr
.Lident_matches:
	adds	r3, #1
	str	r3, [r0, #MP_IDENT]
	push	{r0, lr}
	ldr	r3, [r0, #MP_MAIN_NEXT]
	cmp	r3, #0
	beq.n	.L0
	ldr	r0, [r0, #MP_PLAYER_NEXT]
	bl	.L1
.L0:
	pop	{r0}
	push	{r4, r5, r6, r7}
	mov	r4, r8
	mov	r5, r9
	mov	r6, sl
	mov	r7, fp
	push	{r4, r5, r6, r7}
	adds	r7, r0, #0
	ldr	r0, [r7, #MP_STATUS]
	cmp	r0, #0
	bge.n	.L2
	b.n	.L3
.L2:
	ldr	r0, .Lmplay_sound_info
	ldr	r0, [r0, #0]
	mov	r8, r0
	adds	r0, r7, #0
	bl	FadeOutBody
	ldr	r0, [r7, #MP_STATUS]
	cmp	r0, #0
	bge.n	.L4
	b.n	.L3
.L4:
	ldrh	r0, [r7, #MP_TEMPO_COUNT]
	ldrh	r1, [r7, #MP_TEMPO_STEP]
	adds	r0, r0, r1
	b.n	.L5
.L28:
	ldrb	r6, [r7, #MP_TRACK_COUNT]
	ldr	r5, [r7, #MP_TRACKS]
	movs	r3, #1
	movs	r4, #0
.L25:
	ldrb	r0, [r5, #MPT_FLAGS]
	movs	r1, #128
	tst	r1, r0
	bne.n	.L6
	b.n	.L7
.L6:
	mov	sl, r3
	orrs	r4, r3
	mov	fp, r4
	ldr	r4, [r5, #MPT_NOTES]
	cmp	r4, #0
	beq.n	.L8
.L11:
	ldrb	r1, [r4, #SC_STATE]
	movs	r0, #199
	tst	r0, r1
	beq.n	.L9
	ldrb	r0, [r4, #SC_GATE]
	cmp	r0, #0
	beq.n	.L10
	subs	r0, #1
	strb	r0, [r4, #SC_GATE]
	bne.n	.L10
	movs	r0, #64
	orrs	r1, r0
	strb	r1, [r4, #SC_STATE]
	b.n	.L10
.L9:
	adds	r0, r4, #0
	bl	ClearChain
.L10:
	ldr	r4, [r4, #SC_NEXT]
	cmp	r4, #0
	bne.n	.L11
.L8:
	ldrb	r3, [r5, #MPT_FLAGS]
	movs	r0, #64
	tst	r0, r3
	beq.n	.L12
	adds	r0, r5, #0
	bl	Clear64byte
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
	b.n	.L12
.L18:
	ldr	r2, [r5, #MPT_CURSOR]
	ldrb	r1, [r2, #0]
	cmp	r1, #128
	bcs.n	.L13
	ldrb	r1, [r5, #MPT_LAST_COMMAND]
	b.n	.L14
.L13:
	adds	r2, #1
	str	r2, [r5, #MPT_CURSOR]
	cmp	r1, #189
	bcc.n	.L14
	strb	r1, [r5, #MPT_LAST_COMMAND]
.L14:
	cmp	r1, #207
	bcc.n	.L15
	mov	r0, r8
	ldr	r3, [r0, #SI_NOTE_ON]
	adds	r0, r1, #0
	subs	r0, #207
	adds	r1, r7, #0
	adds	r2, r5, #0
	bl	.L1
	b.n	.L12
.L15:
	cmp	r1, #176
	bls.n	.L16
	adds	r0, r1, #0
	subs	r0, #177
	strb	r0, [r7, #MP_LAST_COMMAND]
	mov	r3, r8
	ldr	r3, [r3, #SI_COMMANDS]
	lsls	r0, r0, #2
	ldr	r3, [r3, r0]
	adds	r0, r7, #0
	adds	r1, r5, #0
	bl	.L1
	ldrb	r0, [r5, #MPT_FLAGS]
	cmp	r0, #0
	beq.n	.L17
	b.n	.L12
.L16:
	ldr	r0, .Lmplay_clock_table
	subs	r1, #128
	adds	r1, r1, r0
	ldrb	r0, [r1, #0]
	strb	r0, [r5, #MPT_WAIT]
.L12:
	ldrb	r0, [r5, #MPT_WAIT]
	cmp	r0, #0
	beq.n	.L18
	subs	r0, #1
	strb	r0, [r5, #MPT_WAIT]
	ldrb	r1, [r5, #MPT_LFO_SPEED]
	cmp	r1, #0
	beq.n	.L17
	ldrb	r0, [r5, #MPT_MOD_DEPTH]
	cmp	r0, #0
	beq.n	.L17
	ldrb	r0, [r5, #MPT_LFO_DELAY_COUNTER]
	cmp	r0, #0
	beq.n	.L19
	subs	r0, #1
	strb	r0, [r5, #MPT_LFO_DELAY_COUNTER]
	b.n	.L17
.L19:
	ldrb	r0, [r5, #MPT_LFO_PHASE]
	adds	r0, r0, r1
	strb	r0, [r5, #MPT_LFO_PHASE]
	adds	r1, r0, #0
	subs	r0, #64
	lsls	r0, r0, #24
	bpl.n	.L20
	lsls	r2, r1, #24
	asrs	r2, r2, #24
	b.n	.L21
.L20:
	movs	r0, #128
	subs	r2, r0, r1
.L21:
	ldrb	r0, [r5, #MPT_MOD_DEPTH]
	muls	r0, r2
	asrs	r2, r0, #6
	ldrb	r0, [r5, #MPT_MOD_AMOUNT]
	eors	r0, r2
	lsls	r0, r0, #24
	beq.n	.L17
	strb	r2, [r5, #MPT_MOD_AMOUNT]
	ldrb	r0, [r5, #MPT_FLAGS]
	ldrb	r1, [r5, #MPT_MOD_TARGET]
	cmp	r1, #0
	bne.n	.L22
	movs	r1, #12
	b.n	.L23
.L22:
	movs	r1, #3
.L23:
	orrs	r0, r1
	strb	r0, [r5, #MPT_FLAGS]
.L17:
	mov	r3, sl
	mov	r4, fp
.L7:
	subs	r6, #1
	ble.n	.L24
	movs	r0, #MPT_SIZE
	adds	r5, r5, r0
	lsls	r3, r3, #1
	b.n	.L25
.L24:
	ldr	r0, [r7, #MP_CLOCK]
	adds	r0, #1
	str	r0, [r7, #MP_CLOCK]
	cmp	r4, #0
	bne.n	.L26
	movs	r0, #128
	lsls	r0, r0, #24
	str	r0, [r7, #MP_STATUS]
	b.n	.L3
.L26:
	str	r4, [r7, #MP_STATUS]
	ldrh	r0, [r7, #MP_TEMPO_COUNT]
	subs	r0, #150
.L5:
	strh	r0, [r7, #MP_TEMPO_COUNT]
	cmp	r0, #150
	bcc.n	.L27
	b.n	.L28
.L27:
	ldrb	r2, [r7, #MP_TRACK_COUNT]
	ldr	r5, [r7, #MP_TRACKS]
.L37:
	ldrb	r0, [r5, #MPT_FLAGS]
	movs	r1, #128
	tst	r1, r0
	beq.n	.L29
	movs	r1, #15
	tst	r1, r0
	beq.n	.L29
	mov	r9, r2
	adds	r0, r7, #0
	adds	r1, r5, #0
	bl	TrkVolPitSet
	ldr	r4, [r5, #MPT_NOTES]
	cmp	r4, #0
	beq.n	.L30
.L36:
	ldrb	r1, [r4, #SC_STATE]
	movs	r0, #199
	tst	r0, r1
	bne.n	.L31
	adds	r0, r4, #0
	bl	ClearChain
	b.n	.L32
.L31:
	ldrb	r0, [r4, #SC_KIND]
	movs	r6, #7
	ands	r6, r0
	ldrb	r3, [r5, #MPT_FLAGS]
	movs	r0, #3
	tst	r0, r3
	beq.n	.L33
	bl	ChnVolSetAsm
	cmp	r6, #0
	beq.n	.L33
	ldrb	r0, [r4, #SC_MODIFIED]
	movs	r1, #1
	orrs	r0, r1
	strb	r0, [r4, #SC_MODIFIED]
.L33:
	ldrb	r3, [r5, #MPT_FLAGS]
	movs	r0, #12
	tst	r0, r3
	beq.n	.L32
	ldrb	r1, [r4, #SC_KEY]
	movs	r0, #MPT_PITCH_HI
	ldrsb	r0, [r5, r0]
	adds	r2, r1, r0
	bpl.n	.L34
	movs	r2, #0
.L34:
	cmp	r6, #0
	beq.n	.L35
	mov	r0, r8
	ldr	r3, [r0, #SI_CGB_FREQUENCY]
	adds	r1, r2, #0
	ldrb	r2, [r5, #MPT_PITCH_LO]
	adds	r0, r6, #0
	bl	.L1
	str	r0, [r4, #SC_FREQUENCY]
	ldrb	r0, [r4, #SC_MODIFIED]
	movs	r1, #2
	orrs	r0, r1
	strb	r0, [r4, #SC_MODIFIED]
	b.n	.L32
.L35:
	adds	r1, r2, #0
	ldrb	r2, [r5, #MPT_PITCH_LO]
	ldr	r0, [r4, #SC_SAMPLE]
	bl	MidiKeyToFreq
	str	r0, [r4, #SC_FREQUENCY]
.L32:
	ldr	r4, [r4, #SC_NEXT]
	cmp	r4, #0
	bne.n	.L36
.L30:
	ldrb	r0, [r5, #MPT_FLAGS]
	movs	r1, #240
	ands	r0, r1
	strb	r0, [r5, #MPT_FLAGS]
	mov	r2, r9
.L29:
	subs	r2, #1
	ble.n	.L3
	movs	r0, #MPT_SIZE
	adds	r5, r5, r0
	bgt.n	.L37
.L3:
	ldr	r0, .Lmplay_ident
	str	r0, [r7, #MP_IDENT]
	pop	{r0, r1, r2, r3, r4, r5, r6, r7}
	mov	r8, r0
	mov	r9, r1
	mov	sl, r2
	mov	fp, r3
	pop	{r3}
.L1:
	.global call_r3
call_r3:
	bx	r3
	.2byte	0x0000
.Lmplay_clock_table:
	.4byte ClockTable
.Lmplay_sound_info:
	.4byte SOUND_INFO_PTR
.Lmplay_ident:
	.4byte ID_NUMBER
	.global TrackStop
	.thumb_func
TrackStop:
	push	{r4, r5, r6, lr}
	adds	r5, r1, #0
	ldrb	r1, [r5, #MPT_FLAGS]
	movs	r0, #128
	tst	r0, r1
	beq.n	.Lstop_done
	ldr	r4, [r5, #MPT_NOTES]
	cmp	r4, #0
	beq.n	.Lstop_clear_list
	movs	r6, #0
.Lstop_note:
	ldrb	r0, [r4, #SC_STATE]
	cmp	r0, #0
	beq.n	.Lstop_unlink
	ldrb	r0, [r4, #SC_KIND]
	movs	r3, #7
	ands	r0, r3
	beq.n	.Lstop_note_off
	ldr	r3, .Lstop_sound_info
	ldr	r3, [r3, #0]
	ldr	r3, [r3, #SI_CGB_MUTE]
	bl	call_r3
.Lstop_note_off:
	strb	r6, [r4, #SC_STATE]
.Lstop_unlink:
	str	r6, [r4, #SC_TRACK]
	ldr	r4, [r4, #SC_NEXT]
	cmp	r4, #0
	bne.n	.Lstop_note
.Lstop_clear_list:
	str	r4, [r5, #MPT_NOTES]
.Lstop_done:
	pop	{r4, r5, r6}
	pop	{r0}
	bx	r0
	.2byte	0x0000
.Lstop_sound_info:
	.4byte	SOUND_INFO_PTR
	.global ChnVolSetAsm
	.thumb_func
ChnVolSetAsm:
	ldrb	r1, [r4, #SC_VELOCITY]
	movs	r0, #SC_RHYTHM_PAN
	ldrsb	r2, [r4, r0]
	movs	r3, #128
	adds	r3, r3, r2
	muls	r3, r1
	ldrb	r0, [r5, #MPT_OUT_VOLUME_A]
	muls	r0, r3
	asrs	r0, r0, #14
	cmp	r0, #255
	bls.n	.L_tail0
	movs	r0, #255
.L_tail0:
	strb	r0, [r4, #SC_OUT_RIGHT]
	movs	r3, #127
	subs	r3, r3, r2
	muls	r3, r1
	ldrb	r0, [r5, #MPT_OUT_VOLUME_B]
	muls	r0, r3
	asrs	r0, r0, #14
	cmp	r0, #255
	bls.n	.L_tail1
	movs	r0, #255
.L_tail1:
	strb	r0, [r4, #SC_OUT_LEFT]
	bx	lr
	.weak ply_note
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
	ldr	r1, .Lnote_sound_info
	ldr	r1, [r1, #0]
	str	r1, [sp, #4]
	ldr	r1, .Lnote_clock_table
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
	bcs.n	.Lnote_store_pointer
	strb	r0, [r5, #MPT_VELOCITY]
	adds	r3, #1
	ldrb	r0, [r3, #0]
	cmp	r0, #128
	bcs.n	.Lnote_store_pointer
	ldrb	r1, [r5, #MPT_GATE]
	adds	r1, r1, r0
	strb	r1, [r5, #MPT_GATE]
	adds	r3, #1
.Lnote_store_pointer:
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
	lsls	r1, r0, #1
	adds	r1, r1, r0
	lsls	r1, r1, #2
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
	ldr	r6, [sp, #16]
	adds	r7, r5, #0
	movs	r2, #0
	mov	r8, r2
	ldr	r4, [sp, #4]
	ldrb	r3, [r4, #SI_PCM_NOTE_COUNT]
	adds	r4, #SI_PCM_NOTES
.Lnote_scan:
	ldrb	r1, [r4, #SC_STATE]
	movs	r0, #199
	tst	r0, r1
	beq.n	.Lnote_take
	movs	r0, #64
	tst	r0, r1
	beq.n	.Lnote_scan_active
	cmp	r2, #0
	bne.n	.Lnote_scan_compare
	adds	r2, #1
	ldrb	r6, [r4, #SC_PRIORITY]
	ldr	r7, [r4, #SC_TRACK]
	b.n	.Lnote_scan_take
.Lnote_scan_active:
	cmp	r2, #0
	bne.n	.Lnote_scan_next
.Lnote_scan_compare:
	ldrb	r0, [r4, #SC_PRIORITY]
	cmp	r0, r6
	bcs.n	.Lnote_scan_tie
	adds	r6, r0, #0
	ldr	r7, [r4, #SC_TRACK]
	b.n	.Lnote_scan_take
.Lnote_scan_tie:
	bhi.n	.Lnote_scan_next
	ldr	r0, [r4, #SC_TRACK]
	cmp	r0, r7
	bls.n	.Lnote_scan_same
	adds	r7, r0, #0
	b.n	.Lnote_scan_take
.Lnote_scan_same:
	bcc.n	.Lnote_scan_next
.Lnote_scan_take:
	mov	r8, r4
.Lnote_scan_next:
	adds	r4, #SC_SIZE
	subs	r3, #1
	bgt.n	.Lnote_scan
	mov	r4, r8
	cmp	r4, #0
	beq.n	.Lnote_done
.Lnote_take:
	adds	r0, r4, #0
	bl	ClearChain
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
	bl	clear_modM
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
	bl	ChnVolSetAsm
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
	bl	call_r3
	b.n	.Lnote_start
.Lnote_pcm_frequency:
	ldrb	r2, [r5, #MPT_PITCH_LO]
	adds	r1, r3, #0
	adds	r0, r7, #0
	bl	MidiKeyToFreq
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
	pop	{r0}
	bx	r0
	.2byte	0x0000
.Lnote_sound_info:
	.4byte	SOUND_INFO_PTR
.Lnote_clock_table:
	.4byte	ClockTable
	.global ply_endtie
	.thumb_func
ply_endtie:
	push	{r4, r5}
	ldr	r2, [r1, #MPT_CURSOR]
	ldrb	r3, [r2, #0]
	cmp	r3, #128
	bcs.n	.Lrelease_same_key
	strb	r3, [r1, #MPT_KEY]
	adds	r2, #1
	str	r2, [r1, #MPT_CURSOR]
	b.n	.Lrelease_key_known
.Lrelease_same_key:
	ldrb	r3, [r1, #MPT_KEY]
.Lrelease_key_known:
	ldr	r1, [r1, #MPT_NOTES]
	cmp	r1, #0
	beq.n	.Lrelease_done
	movs	r4, #131
	movs	r5, #64
.Lrelease_note:
	ldrb	r2, [r1, #SC_STATE]
	tst	r2, r4
	beq.n	.Lrelease_next
	tst	r2, r5
	bne.n	.Lrelease_next
	ldrb	r0, [r1, #SC_SONG_KEY]
	cmp	r0, r3
	bne.n	.Lrelease_next
	movs	r0, #64
	orrs	r2, r0
	strb	r2, [r1, #SC_STATE]
	b.n	.Lrelease_done
.Lrelease_next:
	ldr	r1, [r1, #SC_NEXT]
	cmp	r1, #0
	bne.n	.Lrelease_note
.Lrelease_done:
	pop	{r4, r5}
	bx	lr

	.balign 4, 0
	.thumb
	.global clear_modM
	.thumb_func
clear_modM:
	movs	r2, #0
	strb	r2, [r1, #MPT_MOD_AMOUNT]
	strb	r2, [r1, #MPT_LFO_PHASE]
	ldrb	r2, [r1, #MPT_MOD_TARGET]
	cmp	r2, #0
	bne.n	.Lclear_modulation_volume
	movs	r2, #12
	b.n	.Lclear_modulation_flags
.Lclear_modulation_volume:
	movs	r2, #3
.Lclear_modulation_flags:
	ldrb	r3, [r1, #MPT_FLAGS]
	orrs	r3, r2
	strb	r3, [r1, #MPT_FLAGS]
	bx	lr
	.balign 4, 0
	.balign 4, 0
	.thumb
	.global ld_r3_tp_adr_i_unchecked
	.thumb_func
ld_r3_tp_adr_i_unchecked:
	ldr	r2, [r1, #MPT_CURSOR]
	adds	r3, r2, #1
	str	r3, [r1, #MPT_CURSOR]
	ldrb	r3, [r2, #0]
	bx	lr
	.balign 4, 0
	.thumb
	.global ply_lfos
	.thumb_func
ply_lfos:
	mov	ip, lr
	bl	ld_r3_tp_adr_i_unchecked
	strb	r3, [r1, #MPT_LFO_SPEED]
	cmp	r3, #0
	bne.n	.Llfo_speed_done
	bl	clear_modM
.Llfo_speed_done:
	bx	ip
	.balign 4, 0

	.global ply_mod
	.thumb_func
ply_mod:
	mov	ip, lr
	bl	ld_r3_tp_adr_i_unchecked
	strb	r3, [r1, #MPT_MOD_DEPTH]
	cmp	r3, #0
	bne.n	.Lmodulation_done
	bl	clear_modM
.Lmodulation_done:
	bx	ip
	.2byte 0
