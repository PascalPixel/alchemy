@ Why fdRenderDecodePicture is assembly:
@ Computed add pc dispatch into code; a later block saves r5-r9 without lr.
@ Why fdTileMapDrawRows is assembly:
@ r4 (0xffa00038) is at once two packed loop counters and an AND mask.
@ subs r4, r4, #0x01000000 / bpl counts the inner loop in its top byte, reset
@ by add r4, r4, #0x1e000000; sub r4, r4, #0x10000 with tst r4, #0x70000 and
@ tst r4, #0xff0000 / bne counts the rows in bits 16-23; and every
@ and sl, r4, r8, lsr #20 uses the same register as the mask, of which only
@ the low 0x38 can meet the 12 shifted bits. A compiler keeps two counters
@ and a constant mask as separate values.
@ Why assembly: r11/fp is a tile-data address (add fp, r3, r7, lsr #26), not a frame pointer.
.syntax unified
	.arm

	.macro decode_byte check_zero:req, shift
	.ifnb \shift
	ands	r2, r4, r3, lsr #\shift
	.else
	ands	r2, r4, r3
	.endif
	.if \check_zero
	bxeq	lr
	.endif
	subs	ip, r2, #223
	addhi	r1, r1, ip
	strbls	r2, [r1], #1
	.endm

	.global fdRenderDecodePicture
fdRenderDecodePicture:
	cmp	r2, #0
	bne	.Lmode
.Lcopy:
	mov	r4, #0xff
	ands	r2, r0, #3
	ldm	r0!, {r3}
	add	r2, r2, r2, lsl #2
	add	pc, pc, r2, lsl #2
	nop
.Lcopy_checked:
	decode_byte 1
	decode_byte 1, 8
	decode_byte 1, 16
	decode_byte 1, 24
	ldm	r0!, {r3}
	and	r2, r3, r3, lsr #16
	ands	r2, r2, r2, lsr #8
	beq	.Lcopy_checked
.Lcopy_unchecked:
	decode_byte 0
	decode_byte 0, 8
	decode_byte 0, 16
	decode_byte 0, 24
	ldm	r0!, {r3}
	and	r2, r3, r3, lsr #16
	ands	r2, r2, r2, lsr #8
	bne	.Lcopy_unchecked
	b	.Lcopy_checked
	.purgem decode_byte
.Lfill_byte_ptr:
	.4byte DecodeFillByte
.Lfill_custom:
	ldr	r2, .Lfill_byte_ptr
	ldrb	r2, [r2]
	b	.Lfill_next
.Lfill_0:
	mov	r2, #0
	b	.Lfill_next
.Lfill_1:
	mov	r2, #1
	b	.Lfill_next
.Lfill_15:
	mov	r2, #15
	b	.Lfill_next
.Lfill_put:
	subs	r3, r3, #223
	addhi	r1, r1, r3
	strbls	r2, [r1], #1
.Lfill_next:
	ldrb	r3, [r0], #1
	cmp	r3, #0
	bne	.Lfill_put
	bx	lr
.Lmode:
	add	r4, r2, r2
	ldrsh	r4, [pc, r4]
	add	pc, pc, r4
.Lmode_table:
	.equiv .Lmode_base, .Lmode_table + 4
	.2byte .Lcopy - .Lmode_base
	.2byte .Lmap_direct - .Lmode_base, .Lmap_direct - .Lmode_base
	.2byte .Lmap_direct - .Lmode_base, .Lmap_direct - .Lmode_base
	.2byte .Lmap_direct - .Lmode_base, .Lmap_direct - .Lmode_base
	.2byte .Lfill_15 - .Lmode_base, .Lfill_15 - .Lmode_base
	.2byte .Lmap_offset - .Lmode_base, .Lmap_offset - .Lmode_base
	.2byte .Lmap_offset - .Lmode_base, .Lmap_offset - .Lmode_base
	.2byte .Lfill_custom - .Lmode_base, .Lfill_1 - .Lmode_base, .Lfill_0 - .Lmode_base
.Lmap_offset:
	sub	r2, r2, #2
.Lmap_direct:
	ldr	r4, .Lloaded_table
	cmp	r4, r2
	beq	.Lmap_ready
	str	r2, .Lloaded_table
	ldr	r3, .Lcolor_tables_base
	add	r2, r3, r2, lsl #8
	adr	r3, .Lcolor_map_buf
	push	{r5, r6, r7, r8, r9}
	.rept 8
	ldm	r2!, {r4, r5, r6, r7, r8, r9, ip}
	stmia	r3!, {r4, r5, r6, r7, r8, r9, ip}
	.endr
	pop	{r5, r6, r7, r8, r9}
.Lmap_ready:
	adr	r2, .Lcolor_map_buf
	b	.Lmap_next
.Lmap_skip:
	add	r1, r1, r4
.Lmap_next:
	ldrb	r3, [r0], #1
	subs	r4, r3, #223
	bhi	.Lmap_skip
	cmp	r3, #0
	ldrbne	r3, [r2, r3]
	strbne	r3, [r1], #1
	bne	.Lmap_next
	bx	lr
	@ The table number last loaded, then the colour tables' address less
	@ 224 bytes (unused) and less 256 bytes: table n is the 256 bytes at
	@ that base + n * 256.
.Lloaded_table:
	.4byte 0
	.4byte SpriteColorTables - 224
.Lcolor_tables_base:
	.4byte SpriteColorTables - 256
	.global fdRenderDecodePictureEnd
fdRenderDecodePictureEnd:
.Lcolor_map_buf:
	.space 224, 0

	.macro draw_pixel dst:req
	lsr	sl, r8, #26
	add	fp, r3, r7, lsr #26
	ldrb	\dst, [fp, sl, lsl #6]!
	and	sl, r4, r8, lsr #20
	lsl	lr, r7, #6
	add	sl, sl, lr, lsr #29
	add	sl, sl, r2
	cmp	\dst, #0
	ldrbne	\dst, [sl, \dst, lsl #6]
	cmp	\dst, #0
	subeq	fp, fp, #0x1000
	ldrbeq	\dst, [fp]
	subeq	sl, sl, #0x4000
	ldrbeq	\dst, [sl, \dst, lsl #6]
	add	r7, r7, r5, lsl #15
	add	r8, r8, r6, lsl #15
	.endm

	.section .text.draw_map,"ax",%progbits
	.global fdTileMapDrawRows
fdTileMapDrawRows:
	push	{r5, r6, r7, r8, r9, sl, fp, lr}
	mov	r4, #0x00a00000
	orr	r4, r4, #0x38
	orr	r4, r4, #0xff000000
.Ldraw_row:
	ldrsh	r6, [r0, #4]
	ldr	r7, [r0, #8]
	ldr	r8, [r0, #12]
	ldrsh	r5, [r0], #32
	lsl	r7, r7, #15
	lsl	r8, r8, #15
	add	r4, r4, #0x1e000000
.Ldraw_cell:
	.rept 4
	draw_pixel ip
	draw_pixel r9
	orr	r9, ip, r9, lsl #8
	strh	r9, [r1], #2
	.endr
	add	r1, r1, #56
	subs	r4, r4, #0x01000000
	bpl	.Ldraw_cell
	sub	r1, r1, #1920
	add	r1, r1, #8
	sub	r4, r4, #0x10000
	tst	r4, #0x70000
	addeq	r1, r1, #1856
	tst	r4, #0xff0000
	bne	.Ldraw_row
	pop	{r5, r6, r7, r8, r9, sl, fp, lr}
	bx	lr
	.purgem draw_pixel
	.global fdTileMapDrawRowsCodeSize
	.set fdTileMapDrawRowsCodeSize, . - fdTileMapDrawRows
