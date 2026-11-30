@ The IWRAM rasterizer and vertex-transform kernels for battle-effect models
@ (btRenderDrawModelList and btRenderTransformVertices, battle_effect_render.c).
@
@ Each kernel is DMA-copied into IWRAM before it runs. The textured and shaded kernels patch
@ shift immediates (and the shade immediate) in their own code and DMA the unrolled pixel loop
@ body into the code slot after it.
@ Each Thumb entry is arm_entry's bx pc (stub.inc); the reasons below are for the ARM bodies.
@ Why the render_solid_kernel kernels are assembly:
@ Line 107, umulls r5, ip, sl, r9: GCC 2.95.2 prints umull and smull, never with s.
@ Why the render_textured_kernel kernels are assembly:
@ Line 226, ldm r0!, {r3, r9, sl}: GCC 2.95.2 writes back only lists that start at r0, and pairs.
@ Why btRenderTransformKernel is assembly:
@ Line 586, ldmdb r4!, {r5, r6, r7, r8, r9, sl}: GCC 2.95.2 writes back ldmdb only for 2
@ registers.
.syntax unified
	.include "games/tla/src/system/stub.inc"

.macro solid_store_pixel blend
.ifc \blend, replace
	strb	r1, [r2, r9, ror #29]
.else
.ifc \blend, max
	ldrb	r4, [r2, r9, ror #29]
	cmp	r4, r1
	strbcc	r1, [r2, r9, ror #29]
.else
.ifc \blend, additive
	ldrb	r4, [r2, r9, ror #29]
	add	r4, r4, r1
	cmp	r4, #63
	movge	r4, #63
	strb	r4, [r2, r9, ror #29]
.else
	.error "unknown solid blend mode: \blend"
.endif
.endif
.endif
.endm

@ Solid-colour triangle rasterizer for a (1 << log_size)^2 8bpp tiled canvas.
.macro render_solid_kernel name, blend, log_size=7
	arm_entry \name
	push	{r5, r6, r7, r8, r9, sl, fp, ip, lr}
	ldr	fp, .Lsolid_recip\@
	bic	fp, fp, #1
	str	fp, .Lsolid_recip\@
	ldr	r1, [r0, #12]
	ldr	fp, [r0, #20]
	ldr	r9, [r0, #4]
	ldr	r0, [r0, #8]
	mov	lr, #0x3000000
	ldr	lr, [lr, #96]
.Lsolid_face\@:
	ldr	r3, [r0], #4
	lsls	r5, r3, #8
	beq	.Lsolid_done\@
	add	fp, fp, #1
	and	r5, r3, #0xff
	ldr	r6, [r1, r5, lsl #3]
	and	r5, r3, #0xff00
	ldr	r7, [r1, r5, lsr #5]
	and	r5, r3, #0xff0000
	ldr	r8, [r1, r5, lsr #13]
	tst	r9, #3
	beq	.Lsolid_sort\@
	asr	r5, r8, #16
	sub	r5, r5, r6, asr #16
	sub	r4, r7, r6
	lsl	r4, r4, #16
	asr	r4, r4, #16
	mul	r3, r4, r5
	asr	r5, r6, #16
	sub	r5, r5, r7, asr #16
	sub	r4, r8, r6
	lsl	r4, r4, #16
	asr	r4, r4, #16
	mlas	r3, r4, r5, r3
	beq	.Lsolid_face\@
	eors	r3, r3, r9, lsl #31
	bpl	.Lsolid_face\@
.Lsolid_sort\@:
	cmp	r6, r7
	eorgt	r6, r6, r7
	eorgt	r7, r7, r6
	eorgt	r6, r6, r7
	cmp	r7, r8
	ble	.Lsolid_sorted\@
	eor	r7, r7, r8
	eor	r8, r8, r7
	eor	r7, r7, r8
	cmp	r6, r7
	eorgt	r6, r6, r7
	eorgt	r7, r7, r6
	eorgt	r6, r6, r7
.Lsolid_sorted\@:
	asrs	r3, r6, #(16 + \log_size)
	bgt	.Lsolid_face\@
	asrs	r3, r6, #16
	rsbs	r4, r3, r8, asr #16
	beq	.Lsolid_face\@
	push	{r0, r1, r9}
	lsls	r6, r6, #16
	rsbs	r9, r6, r8, lsl #16
	rsbmi	r9, r9, #0
	ldr	r5, .Lsolid_recip\@
	ldr	sl, [r5, r4, lsl #2]
	umulls	r5, ip, sl, r9
	moveq	ip, r9
	rsbs	r9, r6, r8, lsl #16
	rsbmi	ip, ip, #0
	mov	r5, r6
	ldrb	r1, [fp, #-1]
.Lsolid_half\@:
	rsbs	r0, r3, r7, asr #16
	beq	.Lsolid_next_half\@
	rsbs	r9, r6, r7, lsl #16
	rsbmi	r9, r9, #0
	ldr	r4, .Lsolid_recip\@
	ldr	sl, [r4, r0, lsl #2]
	umulls	r4, r0, sl, r9
	moveq	r0, r9
	rsbs	r9, r6, r7, lsl #16
	rsbmi	r0, r0, #0
	cmp	r7, #(1 << (16 + \log_size))
	movgt	r7, #(1 << (16 + \log_size))
	bgt	.Lsolid_row_check\@
.Lsolid_row\@:
	asrs	r4, r3, #3
	bmi	.Lsolid_row_step\@
	asrs	r9, r5, #16
	subs	sl, r9, r6, asr #16
	rsbmi	sl, sl, #0
	asrgt	r9, r6, #16
	asrs	r4, r9, #\log_size
	bgt	.Lsolid_row_step\@
	addmi	sl, sl, r9
	movmi	r9, #0
	adds	r4, r9, sl
	ble	.Lsolid_row_step\@
	subs	r4, r4, #(1 << \log_size)
	subsgt	sl, sl, r4
	cmp	sl, #0
	ble	.Lsolid_row_step\@
	asrs	r4, r3, #3
	and	r2, r3, #7
	lsls	r2, r2, #3
	orr	r2, r2, r4, lsl #(\log_size + 3)
	add	r2, r2, lr
	bic	r4, r9, #7
	orr	r9, r4, r9, lsl #29
	tst	sl, #1
	bne	.Lsolid_pixel_odd\@
.Lsolid_pixel_pair\@:
	solid_store_pixel \blend
	adds	r9, r9, #0x20000000
	addcs	r9, r9, #8
.Lsolid_pixel_odd\@:
	solid_store_pixel \blend
	adds	r9, r9, #0x20000000
	addcs	r9, r9, #8
	subs	sl, sl, #2
	bgt	.Lsolid_pixel_pair\@
.Lsolid_row_step\@:
	add	r5, r5, ip
	add	r6, r6, r0
	add	r3, r3, #1
.Lsolid_row_check\@:
	subs	r4, r3, r7, asr #16
	bne	.Lsolid_row\@
.Lsolid_next_half\@:
	lsl	r6, r7, #16
	movs	r7, r8
	mov	r8, #0
	bne	.Lsolid_half\@
	pop	{r0, r1, r9}
	b	.Lsolid_face\@
.Lsolid_recip\@:
	.4byte	SystemReciprocalTable + 1
.Lsolid_done\@:
	pop	{r5, r6, r7, r8, r9, sl, fp, ip, lr}
	bx	lr
	.global \name\()CodeSize
	.set \name\()CodeSize, . - \name
.endm

.macro textured_store_pixel blend, shaded
.ifc \blend, replace
.if \shaded
	cmp	sl, #0
	strbne	sl, [r2, r7, ror #29]
.else
	strb	sl, [r2, r7, ror #29]
.endif
.else
.ifc \blend, max
	ldrb	lr, [r2, r7, ror #29]
	cmp	lr, sl
	strblt	sl, [r2, r7, ror #29]
.else
.ifc \blend, additive
	ldrb	lr, [r2, r7, ror #29]
	add	lr, lr, sl
	cmp	lr, #63
	movge	lr, #63
	strb	lr, [r2, r7, ror #29]
.else
	.error "unknown textured blend mode: \blend"
.endif
.endif
.endif
.endm

@ Textured (and optionally shaded) triangle rasterizer for a (1 << log_size)^2
@ 8bpp tiled canvas.
.macro render_textured_kernel name, blend, shaded=0, log_size=7, emit_words=0
	arm_entry \name
	b	.Ltex_setup\@
@ Two words of run-time state: stm r0, {r7, r8} writes them and
@ ldm lr, {r6, ip} reads them back.
.Ltex_vert_state\@:
	.4byte	0, 0
.Ltex_pop_face\@:
	add	sp, sp, #64
	pop	{r0, r1, fp}
.Ltex_face\@:
	ldm	r0!, {r3, r9, sl}
	lsls	r5, r3, #8
	beq	.Ltex_done\@
	and	r5, r3, #0xff
	ldr	r6, [r1, r5, lsl #3]
	and	r5, r3, #0xff00
	ldr	r7, [r1, r5, lsr #5]
	and	r5, r3, #0xff0000
	ldr	r8, [r1, r5, lsr #13]
	tst	fp, #3
	beq	.Ltex_sort\@
	asr	r5, r8, #16
	sub	r5, r5, r6, asr #16
	sub	r4, r7, r6
	lsl	r4, r4, #16
	asr	r4, r4, #16
	mul	r3, r4, r5
	asr	r5, r6, #16
	sub	r5, r5, r7, asr #16
	sub	r4, r8, r6
	lsl	r4, r4, #16
	asr	r4, r4, #16
	mlas	r3, r4, r5, r3
	beq	.Ltex_face\@
	eors	r3, r3, fp, lsl #31
	bpl	.Ltex_face\@
.Ltex_sort\@:
	cmp	r6, r7
	eorgt	r6, r6, r7
	eorgt	r7, r7, r6
	eorgt	r6, r6, r7
	rorgt	r9, r9, #16
	tst	r7, r8
	bmi	.Ltex_face\@
	cmp	r7, r8
	ble	.Ltex_sorted\@
	eor	r7, r7, r8
	eor	r8, r8, r7
	eor	r7, r7, r8
	lsl	r5, sl, #16
	ror	sl, r9, #16
	orr	r9, r5, sl, lsr #16
	cmp	r6, r7
	eorgt	r6, r6, r7
	eorgt	r7, r7, r6
	eorgt	r6, r6, r7
	rorgt	r9, r9, #16
.Ltex_sorted\@:
	asrs	r3, r6, #(16 + \log_size)
	bgt	.Ltex_face\@
	asrs	r3, r6, #16
	rsbs	r4, r3, r8, asr #16
	beq	.Ltex_face\@
	push	{r0, r1, fp}
	sub	sp, sp, #64
	adr	r0, .Ltex_vert_state\@
	stm	r0, {r7, r8}
	lsls	r6, r6, #16
	rsbs	r0, r6, r8, lsl #16
	rsbmi	r0, r0, #0
	ldr	r5, .Ltex_recip\@
	ldr	r1, [r5, r4, lsl #2]
	umulls	r5, ip, r1, r0
	moveq	ip, r0
	rsbs	r0, r6, r8, lsl #16
	rsbmi	ip, ip, #0
	str	ip, [sp, #8]
	and	r0, r9, #0xff00
	sub	r0, sl, r0
	lsls	r2, r0, #16
	rsbmi	r2, r2, #0
	umulls	r5, r4, r1, r2
	moveq	r4, r2
	lsls	r0, r0, #16
	rsbmi	r4, r4, #0
	sub	r0, sl, r9
	lsls	r2, r0, #24
	rsbmi	r2, r2, #0
	cmp	r1, #0
	umullsne	r5, r2, r1, r2
	lsls	r0, r0, #24
	rsbmi	r2, r2, #0
	ldr	r0, .Ltex_scroll\@
	add	sl, r9, r0
	add	sl, sl, sl
	add	sl, sl, #1
.Ltex_patch_u0\@:
	mov	sl, sl
	str	sl, [sp]
.Ltex_patch_du\@:
	mov	sl, r2
	str	sl, [sp, #16]
	lsr	r0, r0, #8
	lsl	fp, r9, #16
	and	fp, fp, #0xff000000
	orr	sl, fp, #0x800000
	add	sl, sl, r0, lsl #24
	str	sl, [sp, #4]
	lsl	sl, r9, #24
	str	r4, [sp, #20]
	str	r7, [sp, #24]
	rsbs	r0, r3, r7, asr #16
	mlane	fp, r4, r0, fp
	mlane	sl, r2, r0, sl
	mla	r1, ip, r0, r6
	rsb	r1, r1, r7, lsl #16
	asrs	r1, r1, #16
	beq	.Ltex_pop_face\@
	ldr	r5, .Ltex_recip\@
	ldr	r2, [r5, r0, lsl #2]
	rsbs	r0, r6, r7, lsl #16
	rsbmi	r0, r0, #0
	cmp	r2, #0
	umullsne	lr, r0, r2, r0
	rsbs	r2, r6, r7, lsl #16
	rsbmi	r0, r0, #0
	str	r0, [sp, #12]
	movs	r2, r1
	rsbmi	r2, r2, #0
	ldr	r2, [r5, r2, lsl #2]
	and	r4, r9, #0xff000000
	subs	r4, r4, fp
	eor	r5, r1, r4
	rsbmi	r4, r4, #0
	cmp	r2, #0
	umullsne	lr, r4, r2, r4
	movs	r5, r5
	rsbmi	r4, r4, #0
	and	r9, r9, #0xff0000
	rsbs	r9, sl, r9, lsl #8
	eor	r5, r1, r9
	rsbmi	r9, r9, #0
	cmp	r2, #0
	umullsne	lr, r9, r2, r9
	movs	r5, r5
	rsbmi	r9, r9, #0
	lsr	r9, r9, #16
.Ltex_patch_dudx\@:
	lsl	r9, r9, #16
	orr	r9, r9, r4, lsr #16
	asrs	r1, r1, #31
	submi	r6, r6, #0x10000
	mov	r5, r6
	rsbmi	r9, r9, #0
	movpl	r1, #1
	lsls	r1, r1, #29
	orrpl	r1, r1, #8
.Ltex_half\@:
	ldr	r4, [sp, #24]
	asr	r4, r4, #16
	cmp	r4, #(1 << \log_size)
	movge	r4, #(1 << \log_size)
	str	r4, [sp, #24]
	cmp	r3, r4
	beq	.Ltex_next_half\@
	ldm	sp, {r7, r8}
.Ltex_row\@:
	asrs	sl, r3, #3
	bmi	.Ltex_row_step\@
	asrs	r0, r6, #(16 + \log_size)
	mvnmi	ip, #0
	movpl	ip, #(1 << \log_size)
	asreq	ip, r6, #16
	asrs	r4, r5, #16
	asrs	fp, r4, #\log_size
	beq	.Ltex_span\@
	bmi	.Ltex_clip_left\@
	cmp	r6, #(1 << (16 + \log_size))
	bge	.Ltex_row_step\@
	sub	fp, r4, #((1 << \log_size) - 1)
	mov	r4, #((1 << \log_size) - 1)
	b	.Ltex_clip_apply\@
.Ltex_clip_left\@:
	movs	r6, r6
	bmi	.Ltex_row_step\@
	rsb	fp, r4, #0
	mov	r4, #0
.Ltex_clip_apply\@:
	mul	fp, r9, fp
	sub	r0, r4, r1, asr #29
	cmp	r0, ip
	beq	.Ltex_row_step\@
.Ltex_span\@:
	subs	r0, r4, ip
	beq	.Ltex_row_step\@
	rsbmi	r0, r0, #0
	and	r2, r5, #0xff00
	rsbmi	r2, r2, #0x10000
	asrs	ip, r9, #16
	mlane	r7, r2, ip, r7
	lsl	ip, r9, #16
	asrs	ip, ip, #16
	mlane	r8, r2, ip, r8
	lsr	ip, r7, #16
	add	ip, fp, ip, lsl #16
	add	ip, ip, r8, lsr #16
	adr	r7, .Ltex_state\@
	ldm	r7, {r7, r8, fp}
	and	r2, r3, #7
	add	r2, r7, r2, lsl #3
	add	r2, r2, sl, lsl #(\log_size + 3)
	bic	r7, r4, #7
	orr	r7, r7, r4, lsl #29
	tst	r0, #1
	bne	.Ltex_slot\@
.Ltex_body\@:
.Ltex_patch_and\@:
	and	sl, fp, ip
.Ltex_patch_orr\@:
	orr	sl, sl, ip, lsr #32
	add	ip, ip, r9
	ldrb	sl, [r8, sl]
.if \shaded
.Ltex_patch_shade\@:
	subs	sl, sl, #0
	ble	.Ltex_skip\@
.endif
	textured_store_pixel \blend, \shaded
.if \shaded
.Ltex_skip\@:
.endif
	adds	r7, r7, r1
	subcc	r7, r7, #8
.Ltex_slot\@:
@ Code slot DMA 3 fills with a copy of the unrolled pixel loop body above.
	.space	.Ltex_slot\@ - .Ltex_body\@, 0
	subs	r0, r0, #2
	bgt	.Ltex_body\@
.Ltex_row_step\@:
	ldm	sp, {r2, r4, r7, r8, sl, fp, ip}
	add	r5, r5, r7
	add	r6, r6, r8
	add	r7, r2, sl
	add	r8, r4, fp
	stm	sp, {r7, r8}
	adds	r3, r3, #1
	cmp	r3, ip
	blt	.Ltex_row\@
.Ltex_next_half\@:
	cmp	r3, #(1 << \log_size)
	bge	.Ltex_pop_face\@
	adr	lr, .Ltex_vert_state\@
	ldm	lr, {r6, ip}
	rsbs	r4, r3, ip, asr #16
	beq	.Ltex_pop_face\@
	str	ip, [sp, #24]
	lsl	r6, r6, #16
	rsbs	r8, r6, ip, lsl #16
	rsbmi	r8, r8, #0
	ldr	fp, .Ltex_recip\@
	ldr	r0, [fp, r4, lsl #2]
	cmp	r0, #0
	umullsne	lr, r8, r0, r8
	rsbs	r0, r6, ip, lsl #16
	rsbmi	r8, r8, #0
	str	r8, [sp, #12]
	movs	r1, r1
	submi	r6, r6, #0x10000
	b	.Ltex_half\@
.Ltex_setup\@:
	push	{r5, r6, r7, r8, r9, sl, fp, lr}
	ldr	fp, .Ltex_recip\@
	bic	fp, fp, #1
	str	fp, .Ltex_recip\@
	mov	r3, #0x3000000
	ldr	r3, [r3, #96]
	ldr	fp, [r0, #4]
	ldr	r2, [r0, #16]
	ldr	r4, [r2, #4]
	adr	lr, .Ltex_state\@
	stm	lr, {r3, r4}
	ldr	r1, [r0, #12]
	ldrb	r4, [r2]
	rsb	r5, r4, #32
	ldr	r3, .Ltex_patch_orr\@
	orr	r3, r3, r5, lsl #7
	str	r3, .Ltex_patch_orr\@
	rsb	r5, r4, #31
	ldr	r3, .Ltex_patch_u0\@
	orr	r3, r3, r5, lsl #7
	str	r3, .Ltex_patch_u0\@
	rsbs	r5, r4, #8
	ldr	r3, .Ltex_patch_du\@
	orr	r3, r3, r5, lsl #7
	str	r3, .Ltex_patch_du\@
	ldr	r3, .Ltex_patch_dudx\@
	orr	r3, r3, r5, lsl #7
	str	r3, .Ltex_patch_dudx\@
	ldr	r3, .Ltex_patch_and\@
	orr	r3, r3, r5, lsl #7
	orrne	r3, r3, #32
	str	r3, .Ltex_patch_and\@
	ldrb	r6, [r2, #1]
	mov	r5, #1
	rsb	r5, r5, r5, lsl r6
	lsl	r5, r5, r4
	str	r5, .Ltex_vmask\@
.if \shaded
	ldr	r4, [r0, #20]
	rsbs	r4, r4, #0
	strb	r4, .Ltex_patch_shade\@
.endif
	ldr	r3, [r0, #24]
	str	r3, .Ltex_scroll\@
	mov	r9, #0x4000000
	add	r9, r9, #212
	mov	r5, #(.Ltex_slot\@ - .Ltex_body\@) / 4
	orr	r5, r5, #0x84000000
	adr	r3, .Ltex_body\@
	adr	r4, .Ltex_slot\@
	stm	r9, {r3, r4, r5}
	ldr	r0, [r0, #8]
	b	.Ltex_face\@
.Ltex_recip\@:
	.4byte	SystemReciprocalTable + 1
@ Four words of run-time state: canvas base, texture pixels, V mask, UV scroll.
.Ltex_state\@:
	.4byte	0, 0
.Ltex_vmask\@:
	.4byte	0
.Ltex_scroll\@:
	.4byte	0
.Ltex_done\@:
	pop	{r5, r6, r7, r8, r9, sl, fp, lr}
	bx	lr
	.global \name\()CodeSize
	.set \name\()CodeSize, . - \name
.if \emit_words
	.global \name\()CodeWords
	.set \name\()CodeWords, \name\()CodeSize / 4
.endif
.endm

@ Rasterizer kernels in ROM order.
	render_solid_kernel btRenderSolidKernel, replace
	render_solid_kernel btRenderSolidMaxKernel, max
	render_solid_kernel btRenderSolidAdditiveKernel, additive
	render_textured_kernel btRenderTexturedKernel, replace, shaded=0, log_size=7, emit_words=1
	render_textured_kernel btRenderTexturedMaxKernel, max, shaded=0
	render_textured_kernel btRenderTexturedAdditiveKernel, additive, shaded=0
	render_textured_kernel btRenderShadedMaxKernel, max, shaded=1
	render_textured_kernel btRenderShadedAdditiveKernel, additive, shaded=1
	render_textured_kernel btRenderShadedKernel, replace, shaded=1, log_size=7, emit_words=1
	render_textured_kernel btRenderTexturedNarrowKernel, replace, shaded=0, log_size=6, emit_words=1
	render_solid_kernel btRenderSolidNarrowKernel, replace, log_size=6

@ Vertex-transform kernel: transforms count packed Sint8 vertices through
@ CurrentMatrixTranslation into 16.16 screen coordinates centred at (64, 64).
	arm_entry btRenderTransformKernel
	push	{r5, r6, r7, r8, r9, sl, fp}
	ldr	r4, .Ltransform_translation
	ldm	r4, {r5, r6}
	add	r5, r5, #0x400000
	add	r6, r6, #0x400000
	stm	r4, {r5, r6}
	add	r4, r4, #12
	mov	fp, #0xff000000
	b	.Ltransform_check
.Ltransform_loop:
	ldr	r3, [r0], #4
	ldmdb	r4!, {r5, r6, r7, r8, r9, sl}
	and	ip, fp, r3, ror #24
	asrs	ip, ip, #24
	mlane	r8, r5, ip, r8
	mlane	r9, r6, ip, r9
	mlane	sl, r7, ip, sl
	ldmdb	r4!, {r5, r6, r7}
	and	ip, fp, r3, ror #16
	asrs	ip, ip, #24
	mlane	r8, r5, ip, r8
	mlane	r9, r6, ip, r9
	mlane	sl, r7, ip, sl
	ldmdb	r4!, {r5, r6, r7}
	and	ip, fp, r3, ror #8
	asrs	ip, ip, #24
	mlane	r8, r5, ip, r8
	mlane	r9, r6, ip, r9
	mlane	sl, r7, ip, sl
	and	r9, r9, fp, asr #8
	orr	r9, r9, r8, lsr #16
	lsr	sl, sl, #16
	stmia	r1!, {r9, sl}
	add	r4, r4, #48
.Ltransform_check:
	subs	r2, r2, #1
	bpl	.Ltransform_loop
	sub	r4, r4, #12
	ldm	r4, {r5, r6}
	sub	r5, r5, #0x400000
	sub	r6, r6, #0x400000
	stm	r4, {r5, r6}
	pop	{r5, r6, r7, r8, r9, sl, fp}
	bx	lr
.Ltransform_translation:
	.4byte	CurrentMatrixTranslation
	.global btRenderTransformKernelCodeSize
	.set btRenderTransformKernelCodeSize, . - btRenderTransformKernel
