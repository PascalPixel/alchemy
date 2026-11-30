@ Two copies of the sprite picture decoder: fdRenderDecodePictureCode in the
@ field bank (using SpriteColorTables) and BattleEffectDecodePictureCode in the
@ field-engine bank (using SpriteColorTablesCopy).
@
@ Each block is copied to EWRAM together with the .data words right after its .text, which its
@ pc-relative loads and stores reach directly. The nop after add pc, pc, r2, lsl #2 is never run,
@ as pc reads 8 bytes ahead.
@ Why fdRenderDecodePictureCode and BattleEffectDecodePictureCode are assembly:
@ Each Thumb entry is arm_entry's bx pc (stub.inc). In picture_decoder, line 41,
@ add pc, pc, r2, lsl #2: GCC 2.95.2 prints only addls pc (-fpic casesi); line 90,
@ ldrsh r4, [pc, r4]: GCC 2.95.2 never indexes off pc; and line 122,
@ ldm r2!, {r4, r5, r6, r7, r8, r9, ip}: GCC 2.95.2 writes back only lists that start at r0, and
@ register pairs. The .Lfill blocks are part of each decoder.
.syntax unified
	.include "games/tla/src/system/stub.inc"

.macro decode_lane shift=0, check_end=0
.if \shift == 0
	ands	r2, r4, r3
.else
	ands	r2, r4, r3, lsr #\shift
.endif
.if \check_end
	bxeq	lr
.endif
	subs	ip, r2, #223
	addhi	r1, r1, ip
	strbls	r2, [r1], #1
.endm

.macro picture_decoder text_sec, data_sec, code_name, copy_end, end_label, color_tables
	.section \text_sec,"ax",%progbits
	arm_entry \code_name
	cmp	r2, #0
	bne	.Lmode_dispatch_\@
.Lplain_decode_\@:
	mov	r4, #0xff
	ands	r2, r0, #3
	ldm	r0!, {r3}
	add	r2, r2, r2, lsl #2
	add	pc, pc, r2, lsl #2
	nop
.Lplain_word_checked_\@:
	decode_lane 0, 1
	decode_lane 8, 1
	decode_lane 16, 1
	decode_lane 24, 1
	ldm	r0!, {r3}
	and	r2, r3, r3, lsr #16
	ands	r2, r2, r2, lsr #8
	beq	.Lplain_word_checked_\@
.Lplain_word_fast_\@:
	decode_lane 0, 0
	decode_lane 8, 0
	decode_lane 16, 0
	decode_lane 24, 0
	ldm	r0!, {r3}
	and	r2, r3, r3, lsr #16
	ands	r2, r2, r2, lsr #8
	bne	.Lplain_word_fast_\@
	b	.Lplain_word_checked_\@

.Lfill_byte_ptr_\@:
	.4byte	DecodeFillByte
.Lfill_custom_\@:
	ldr	r2, .Lfill_byte_ptr_\@
	ldrb	r2, [r2]
	b	.Lfill_next_\@
.Lfill_0_\@:
	mov	r2, #0
	b	.Lfill_next_\@
.Lfill_1_\@:
	mov	r2, #1
	b	.Lfill_next_\@
.Lfill_15_\@:
	mov	r2, #15
	b	.Lfill_next_\@
.Lfill_pixel_\@:
	subs	r3, r3, #223
	addhi	r1, r1, r3
	strbls	r2, [r1], #1
.Lfill_next_\@:
	ldrb	r3, [r0], #1
	cmp	r3, #0
	bne	.Lfill_pixel_\@
	bx	lr

.Lmode_dispatch_\@:
	add	r4, r2, r2
	ldrsh	r4, [pc, r4]
	add	pc, pc, r4
.Lmode_table_\@:
	.2byte	.Lplain_decode_\@ - (.Lmode_table_\@ + 4)
	.rept 6
	.2byte	.Lremap_load_\@ - (.Lmode_table_\@ + 4)
	.endr
	.rept 2
	.2byte	.Lfill_15_\@ - (.Lmode_table_\@ + 4)
	.endr
	.rept 4
	.2byte	.Lremap_high_\@ - (.Lmode_table_\@ + 4)
	.endr
	.2byte	.Lfill_custom_\@ - (.Lmode_table_\@ + 4)
	.2byte	.Lfill_1_\@ - (.Lmode_table_\@ + 4)
	.2byte	.Lfill_0_\@ - (.Lmode_table_\@ + 4)

.Lremap_high_\@:
	sub	r2, r2, #2
.Lremap_load_\@:
	@ PC-relative offsets reach the companion .data words placed directly
	@ after this section: +0 cached table id, +8 table base, +12 224-byte
	@ cached colour table.
	ldr	r4, [pc, #136]
	cmp	r4, r2
	beq	.Lremap_start_\@
	str	r2, [pc, #124]
	ldr	r3, [pc, #128]
	add	r2, r3, r2, lsl #8
	add	r3, pc, #124
	push	{r5, r6, r7, r8, r9}
	.rept 8
	ldm	r2!, {r4, r5, r6, r7, r8, r9, ip}
	stmia	r3!, {r4, r5, r6, r7, r8, r9, ip}
	.endr
	pop	{r5, r6, r7, r8, r9}
.Lremap_start_\@:
	add	r2, pc, #48
	b	.Lremap_next_\@
.Lremap_skip_\@:
	add	r1, r1, r4
.Lremap_next_\@:
	ldrb	r3, [r0], #1
	subs	r4, r3, #223
	bhi	.Lremap_skip_\@
	cmp	r3, #0
	ldrbne	r3, [r2, r3]
	strbne	r3, [r1], #1
	bne	.Lremap_next_\@
	bx	lr

	.section \data_sec,"aw",%progbits
	.balign 4
	.arm
	@ The table number last loaded, then the colour tables' address less
	@ 224 bytes (unused) and less 256 bytes: table n is the 256 bytes at
	@ that base + n * 256.
	.4byte	0x00000000
	.4byte	\color_tables - 0xe0
	.4byte	\color_tables - 0x100
	.global \copy_end
\copy_end:
	.space	224, 0
	.global \end_label
\end_label:
.endm

	picture_decoder .text, .data, fdRenderDecodePictureCode, fdRenderDecodePictureCopyEnd, fdRenderDecodePictureEnd, SpriteColorTables
	picture_decoder .text.field_engine, .data.field_engine, BattleEffectDecodePictureCode, BattleEffectDecodePictureCopyEnd, BattleEffectDecodePictureEnd, SpriteColorTablesCopy
