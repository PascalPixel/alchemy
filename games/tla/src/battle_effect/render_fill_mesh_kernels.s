@ Three unused ARM triangle-mesh rasterizers for the battle effect canvas (128 by 128 pixels, a
@ byte each, in 8 by 8 tiles 16 to a row), each entered in Thumb through an arm_entry veneer:
@ - btRenderFillMeshKernel: the ARM counterpart of btRenderFillMesh (battle_effect_render_mesh.c),
@   which unused btRenderRunFillMeshKernel (battle_effect_render.c) copies to the heap and runs.
@ - btRenderFillTexturedMeshKernel and btRenderFillShadedMeshKernel: affine-textured prototypes
@   that keep the brighter of each pixel and its texel, the shaded one with a shade added to every
@   texel. Nothing reaches them.
@
@ All three bodies are GCC 2.95.2 ARM output (gcc2952_arm with the ARM_C flags: r4 call-used,
@ indirect calls as mov lr, pc; bx) built from C that embedded inline assembly or hard-register
@ locals (register ... __asm__), which plain C cannot emit without register-pinning fake matches.
@ Each Thumb entry is arm_entry's bx pc (stub.inc); the reasons below are for the ARM bodies.
@ Why btRenderFillMeshKernel is assembly:
@ Line 128, smlals r1, r2, ip, r3: GCC 2.95.2 has no smlal or umlal pattern.
@ Why btRenderFillTexturedMeshKernel is assembly:
@ Lines 630 and 632, mov sl, #0xff00 and asr sl, sl, r8 inside .Ltex_row (before the row < 0 skip),
@ while (Sint16)uvStep (lines 608-611) is hoisted into .Ltex_half: GCC 2.95.2's loop.c hoists pure
@ 0xff00 >> (8 - textureShift) out of the row loop unless r8 or sl is a pinned hard register, and
@ its linear loop-depth allocator cannot keep texture (line 391, r6) and 8 - textureShift (line
@ 395, r8) in registers across all seven calls while spilling v1, longX, u and v.
@ Why btRenderFillShadedMeshKernel is assembly:
@ Line 1062, ldr lr, [sp, #SHADE_ARG_SHADE] at the top of .Lshade_row (before the row < 0 skip),
@ plus lines 1076 and 1078 (mov sl, #0xff00 and asr sl, sl, r8): GCC 2.95.2 never reloads a
@ read-only argument into caller-saved lr on every row without hoisting or copy-propagating it
@ unless a local is pinned to hard register lr.
@
@ A face of the two prototypes is three words: three vertex indices, a byte each, in the low 24
@ bits (zero ends the list), then the corners' texture coordinates, a halfword each, (v << 8) | u.
@ A vertex is 8 bytes, its first word (y << 16) | x in canvas pixels, as render_kernels.s reads.
.syntax unified
	.include "games/tla/src/system/stub.inc"
@ btRenderFillMeshKernel(vertexCount, faceCount): transforms the vertexCount points (three 16.16
@ words each) in the battle sheet slot in place with slIWRAMTransformVector and moves them by
@ (64, 64), then fills every face of the list at byte 28800 of the battle effect state (28 bytes
@ each, btRenderFillMesh's SOLID_FACE: three corners as word offsets into the points, the colour
@ at byte 24) that faces the camera, keeping the brighter colour where faces overlap. It does not
@ clip. Its stack frame:
	.equ FILL_SAVE_CY,    0  @ the bottom corner's y while a divide runs
	.equ FILL_NEXT_ROW,   4  @ the row after this one
	.equ FILL_NEXT_FACE,  8  @ the face after this one
	.equ FILL_COLOR,     12  @ the face's colour
	.equ FILL_RIGHT_DX,  16  @ the long edge's x step a row, then the right edge's
	.equ FILL_LEFT_DX,   20  @ the short edge's x step a row, then the left edge's
	.equ FILL_CX,        24  @ the third corner's x
	.equ FILL_CANVAS,    28  @ the battle canvas
	.equ FILL_FACES_END, 32  @ the end of the face list
	.equ FILL_FACE,      36  @ the face being drawn
	.equ FILL_VERTICES,  40  @ the points, in the battle sheet slot
	arm_entry btRenderFillMeshKernel
	push	{r5, r6, r7, r8, r9, sl, lr}
	mov	r3, #0x3000000
	add	r0, r0, r0, lsl #1
	sub	sp, sp, #44
	ldr	r3, [r3, #100]
	mov	r7, r1
	ldr	r8, .Lfill_transform_vector
	mov	r5, r3
	add	r6, r3, r0, lsl #2
	cmp	r3, r6
	str	r3, [sp, #FILL_VERTICES]
	beq	.Lfill_faces
@ r5 walks the points: transform one, then add toFIXED(64) to its x and y.
.Lfill_transform:
	mov	r0, r5
	mov	r1, r5
	mov	lr, pc
	bx	r8
	ldm	r5, {r2, r3}
	add	r3, r3, #0x400000
	str	r3, [r5, #4]
	add	r2, r2, #0x400000
	str	r2, [r5], #12
	cmp	r5, r6
	bne	.Lfill_transform
@ The faces start 28800 bytes into the battle effect slot and run faceCount * 28 bytes.
.Lfill_faces:
	mov	r3, #0x7000
	mov	r0, #0x3000000
	ldr	r1, [r0, #92]
	add	r3, r3, #0x80
	add	r2, r1, r3
	str	r2, [sp, #FILL_FACE]
	rsb	r2, r7, r7, lsl #3
	add	r3, r3, r2, lsl #2
	add	r1, r1, r3
	str	r1, [sp, #FILL_FACES_END]
	ldr	r3, [sp, #FILL_FACE]
	ldr	r0, [r0, #96]
	cmp	r3, r1
	str	r0, [sp, #FILL_CANVAS]
	beq	.Lfill_done
@ r5, sl: the first corner's x (16.16) and y (whole); r9, r6: the second's; FILL_CX, r4: the
@ third's. The cross product (bx - ax) * (cy - ay) + (cx - ax) * (ay - by) runs 64 bits wide:
@ smlals sets N and Z from the sum (the ARM7TDMI leaves C and V meaningless after it) and addgt
@ adds 1 to the high word on greater than, so the high word is above zero for a face that faces
@ the camera. Any other face is skipped. The corners are then sorted by y with XOR swaps: first
@ and second, then second and third.
.Lfill_face:
	ldr	r2, [sp, #FILL_FACE]
	ldr	r3, [r2]
	ldr	r2, [sp, #FILL_VERTICES]
	ldr	r5, [r2, r3, lsl #2]
	add	r3, r2, r3, lsl #2
	ldr	sl, [r3, #4]
	ldr	r3, [sp, #FILL_FACE]
	ldr	r2, [r3, #4]
	ldr	r3, [sp, #FILL_VERTICES]
	ldr	r9, [r3, r2, lsl #2]
	add	r2, r3, r2, lsl #2
	ldr	r6, [r2, #4]
	ldr	r2, [sp, #FILL_FACE]
	ldr	r3, [r2, #8]
	ldr	r2, [sp, #FILL_VERTICES]
	ldr	r2, [r2, r3, lsl #2]
	str	r2, [sp, #FILL_CX]
	ldr	r2, [sp, #FILL_VERTICES]
	asr	sl, sl, #16
	add	r3, r2, r3, lsl #2
	ldr	r4, [r3, #4]
	asr	r6, r6, #16
	asr	r4, r4, #16
	rsb	r0, r5, r9
	rsb	r3, sl, r4
	smull	r1, r2, r0, r3
	ldr	r3, [sp, #FILL_CX]
	rsb	ip, r5, r3
	rsb	r3, r6, sl
	smlals	r1, r2, ip, r3
	addgt	r2, r2, #1
	cmp	r2, #0
	ldr	r2, [sp, #FILL_FACE]
	add	r2, r2, #28
	str	r2, [sp, #FILL_NEXT_FACE]
	ble	.Lfill_next_face
	cmp	sl, r6
	ble	.Lfill_sorted_ab
	eor	r5, r5, r9
	eor	r9, r9, r5
	eor	r5, r5, r9
	eor	sl, sl, r6
	eor	r6, r6, sl
	eor	sl, sl, r6
@ The second and third corners, then, after a swap there, the first two again.
.Lfill_sorted_ab:
	cmp	r6, r4
	ble	.Lfill_sorted
	ldr	r3, [sp, #FILL_CX]
	eor	r9, r9, r3
	eor	r3, r3, r9
	eor	r9, r9, r3
	str	r3, [sp, #FILL_CX]
	eor	r6, r6, r4
	eor	r4, r4, r6
	eor	r6, r6, r4
	cmp	sl, r6
	ble	.Lfill_sorted
	eor	r5, r5, r9
	eor	r9, r9, r5
	eor	r5, r5, r9
	eor	sl, sl, r6
	eor	r6, r6, sl
	eor	sl, sl, r6
@ The short edge's slope (bx - ax) / (by - ay), left unset for a flat top.
.Lfill_sorted:
	cmp	sl, r6
	beq	.Lfill_long_slope
	rsb	r0, r5, r9
	ldr	r2, .Lfill_divide
	rsb	r1, sl, r6
	str	r4, [sp, #FILL_SAVE_CY]
	mov	lr, pc
	bx	r2
	str	r0, [sp, #FILL_LEFT_DX]
	ldr	r4, [sp, #FILL_SAVE_CY]
@ The long edge's slope (cx - ax) / (cy - ay). Both edges start at the top corner (r5 and r7),
@ r8 counts the rows from the top, sl holds the lower half's height and the colour is read.
@ When the short edge's slope is the greater, the slopes swap so that r5 is the left edge, and
@ the lower half's height is negated to say the short edge is on the right.
.Lfill_long_slope:
	ldr	r3, [sp, #FILL_CX]
	str	r4, [sp, #FILL_SAVE_CY]
	rsb	r1, sl, r4
	ldr	r2, .Lfill_divide
	rsb	r0, r5, r3
	mov	lr, pc
	bx	r2
	str	r0, [sp, #FILL_RIGHT_DX]
	mov	r8, sl
	ldr	r4, [sp, #FILL_SAVE_CY]
	mov	r7, r5
	ldr	r3, [sp, #FILL_LEFT_DX]
	ldr	r2, [sp, #FILL_FACE]
	rsb	sl, r6, r4
	ldrb	r2, [r2, #24]
	cmp	r3, r0
	str	r2, [sp, #FILL_COLOR]
	ble	.Lfill_upper_half
	eor	r3, r3, r0
	mov	r2, r0
	eor	r2, r2, r3
	str	r2, [sp, #FILL_RIGHT_DX]
	eor	r3, r3, r2
	str	r3, [sp, #FILL_LEFT_DX]
	rsb	sl, sl, #0
@ The upper half, from the top row to the middle one.
.Lfill_upper_half:
	ldr	r3, [sp, #FILL_FACE]
	cmp	r8, r6
	add	r3, r3, #28
	str	r3, [sp, #FILL_NEXT_FACE]
	beq	.Lfill_lower_half
@ One row: steps both edges and fills the span from the left edge's pixel to the right edge's,
@ keeping the brighter of each pixel and the colour.
.Lfill_upper_row:
	asr	r0, r5, #16
	asr	r3, r7, #16
	cmp	r0, r3
	ldr	r2, [sp, #FILL_LEFT_DX]
	mov	r1, r3
	ldr	r3, [sp, #FILL_RIGHT_DX]
	add	r4, r5, r2
	add	r7, r7, r3
	add	r2, r8, #1
	str	r2, [sp, #FILL_NEXT_ROW]
	and	r2, r8, #7
	asr	r3, r8, #3
	lsl	r3, r3, #10
	orr	r3, r3, r2, lsl #3
	ldr	r2, [sp, #FILL_CANVAS]
	add	ip, r2, r3
	beq	.Lfill_upper_row_step
	mov	lr, r1
.Lfill_upper_pixel:
	asr	r3, r0, #3
	and	r2, r0, #7
	orr	r3, r2, r3, lsl #6
	ldrb	r1, [ip, r3]
	ldr	r2, [sp, #FILL_COLOR]
	cmp	r1, r2
	strbcc	r2, [ip, r3]
	add	r0, r0, #1
	cmp	r0, lr
	bne	.Lfill_upper_pixel
@ Moves to the next row of the upper half.
.Lfill_upper_row_step:
	ldr	r8, [sp, #FILL_NEXT_ROW]
	mov	r5, r4
	cmp	r8, r6
	bne	.Lfill_upper_row
@ The lower half, from the middle row to the bottom one, unless it has no rows. With the short
@ edge on the right (a negative height), the long edge carries on as the right edge. The new
@ short edge starts at the middle corner with the slope (cx - bx) / height; sl becomes the bottom
@ row, and the edges swap back into order if the new one starts to the right of the other.
.Lfill_lower_half:
	cmp	sl, #0
	beq	.Lfill_next_face
	movlt	r7, r5
	ldrlt	r3, [sp, #FILL_LEFT_DX]
	rsblt	sl, sl, #0
	strlt	r3, [sp, #FILL_RIGHT_DX]
	mov	r5, r9
	ldr	r2, [sp, #FILL_CX]
	mov	r1, sl
	ldr	r3, .Lfill_divide
	rsb	r0, r5, r2
	mov	lr, pc
	bx	r3
	add	sl, sl, r8
	cmp	r5, r7
	str	r0, [sp, #FILL_LEFT_DX]
	ble	.Lfill_lower_row_check
	eor	r5, r5, r7
	eor	r7, r7, r5
	eor	r5, r5, r7
	mov	r2, r0
	ldr	r3, [sp, #FILL_RIGHT_DX]
	eor	r2, r2, r3
	eor	r3, r3, r2
	str	r3, [sp, #FILL_RIGHT_DX]
	eor	r2, r2, r3
	str	r2, [sp, #FILL_LEFT_DX]
	b	.Lfill_lower_row_check
.Lfill_transform_vector:
	.4byte	slIWRAMTransformVector
.Lfill_divide:
	.4byte	slIWRAMSignedDivide
@ One row, as .Lfill_upper_row.
.Lfill_lower_row:
	asr	r0, r5, #16
	asr	r3, r7, #16
	cmp	r0, r3
	ldr	r2, [sp, #FILL_LEFT_DX]
	mov	r1, r3
	ldr	r3, [sp, #FILL_RIGHT_DX]
	add	r4, r5, r2
	add	r7, r7, r3
	add	r2, r8, #1
	str	r2, [sp, #FILL_NEXT_ROW]
	and	r2, r8, #7
	asr	r3, r8, #3
	lsl	r3, r3, #10
	orr	r3, r3, r2, lsl #3
	ldr	r2, [sp, #FILL_CANVAS]
	add	ip, r2, r3
	beq	.Lfill_lower_row_step
	mov	lr, r1
.Lfill_lower_pixel:
	asr	r3, r0, #3
	and	r2, r0, #7
	orr	r3, r2, r3, lsl #6
	ldrb	r1, [ip, r3]
	ldr	r2, [sp, #FILL_COLOR]
	cmp	r1, r2
	strbcc	r2, [ip, r3]
	add	r0, r0, #1
	cmp	r0, lr
	bne	.Lfill_lower_pixel
@ Moves to the next row of the lower half.
.Lfill_lower_row_step:
	ldr	r8, [sp, #FILL_NEXT_ROW]
	mov	r5, r4
@ Draws rows until the bottom one.
.Lfill_lower_row_check:
	cmp	r8, sl
	bne	.Lfill_lower_row
@ Moves to the next face until the list ends.
.Lfill_next_face:
	ldr	r3, [sp, #FILL_NEXT_FACE]
	ldr	r2, [sp, #FILL_FACES_END]
	str	r3, [sp, #FILL_FACE]
	cmp	r3, r2
	bne	.Lfill_face
@ Returns.
.Lfill_done:
	add	sp, sp, #44
	pop	{r5, r6, r7, r8, r9, sl, lr}
	bx	lr
	.global btRenderFillMeshKernelCodeSize
	.set btRenderFillMeshKernelCodeSize, . - btRenderFillMeshKernel
@ btRenderFillTexturedMeshKernel(faces, vertices, texture, textureShift): draws each face of the
@ list as an affine-textured triangle into the battle canvas, keeping the brighter of each pixel
@ and its texel. The texture is textureShift's power of two texels wide. The triangle is sorted
@ by y and drawn in two halves, upper and lower, a row at a time from the long edge (first corner
@ to third) toward the short one. Rows and columns outside the canvas are clipped. u and v run
@ in 8.24 along the long edge and packed in one word along a row: u's 8.8 in the high halfword,
@ v's 8.8 in the low one. Its stack frame:
	.equ TEX_SAVE_IP,          0  @ the second word of the face while a divide runs
	.equ TEX_SAVE_R4,          4  @ r4 across a divide: the third corner's uv, then the row
	.equ TEX_HIGH_HALF_SPILL,  8  @ 0xffff0000 again
	.equ TEX_BOTTOM_ROW,      12  @ the third corner's y
	.equ TEX_HALF_END_ROW,    16  @ the row this half ends at
	.equ TEX_C_X,             20  @ the third corner's x (16.16)
	.equ TEX_TOP_ROW,         24  @ the first corner's y
	.equ TEX_A_X,             28  @ the first corner's x (16.16)
	.equ TEX_NEXT_SHORT_X,    32  @ the short edge's x on the next row
	.equ TEX_NEXT_ROW,        36  @ the next row
	.equ TEX_NEXT_V,          40  @ v on the long edge on the next row
	.equ TEX_NEXT_U,          44  @ u on the long edge on the next row
	.equ TEX_NEXT_LONG_X,     48  @ the long edge's x on the next row
	.equ TEX_ROW_SHIFT,       52  @ 8 - textureShift: turns v's whole part into a row offset
	.equ TEX_NEXT_FACE,       56  @ the face after this one (12 bytes on)
	.equ TEX_HIGH_HALF,       60  @ 0xffff0000, which picks u's half of a packed u and v
	.equ TEX_DVDX,            64  @ v's step a pixel (8.8, sign-extended)
	.equ TEX_U0,              68  @ the first corner's u << 24
	.equ TEX_UV0,             72  @ the first corner's u and v << 16
	.equ TEX_MIDDLE_U,        76  @ u on the long edge at the middle row (from TEX_U0)
	.equ TEX_MIDDLE_V,        80  @ v on the long edge at the middle row (from v0 << 24)
	.equ TEX_UV_STEP,         84  @ u and v's packed step a pixel to the right
	.equ TEX_V,               88  @ v on the long edge (8.24)
	.equ TEX_U,               92  @ u on the long edge (8.24)
	.equ TEX_SHORT_DX,        96  @ the short edge's x step a row
	.equ TEX_LONG_X,         100  @ the long edge's x (16.16), where a row starts
	.equ TEX_LONG_DU,        104  @ the long edge's u step a row
	.equ TEX_LONG_DV,        108  @ the long edge's v step a row
	.equ TEX_LONG_DX,        112  @ the long edge's x step a row
	.equ TEX_HALF_HEIGHT,    116  @ the upper half's rows, then the lower half's
	.equ TEX_C,              120  @ the third corner's vertex word
	.equ TEX_HALF_BOTTOM,    124  @ the corner this half ends at: the second, then the third
	.equ TEX_CANVAS,         128  @ the battle canvas
	.equ TEX_SHIFT,          132  @ textureShift
	.equ TEX_VERTICES,       136  @ the vertices
	.equ TEX_FACE,           140  @ the face being drawn
	arm_entry btRenderFillTexturedMeshKernel
	push	{r5, r6, r7, r8, r9, sl, lr}
	sub	sp, sp, #144
	str	r0, [sp, #TEX_FACE]
	str	r1, [sp, #TEX_VERTICES]
	str	r3, [sp, #TEX_SHIFT]
	mov	r3, #0x3000000
	ldr	r3, [r3, #96]
	mov	r6, r2
	str	r3, [sp, #TEX_CANVAS]
	ldr	r1, [sp, #TEX_SHIFT]
	ldr	r2, [r0]
	rsb	r8, r1, #8
	lsls	r3, r2, #8
	beq	.Ltex_done
	mov	r0, #0x80000000
	asr	r0, r0, #15
	str	r0, [sp, #TEX_HIGH_HALF]
@ r1, TEX_HALF_BOTTOM, TEX_C: the three corners' vertex words (y << 16 | x); ip: the first two
@ corners' uvs, r4: the third's. The corners are sorted by y with XOR swaps, their uvs swapping
@ with them: first and second, then second and third.
.Ltex_face:
	mov	r3, #0x7f0
	add	r3, r3, #8
	ldr	r0, [sp, #TEX_VERTICES]
	and	r7, r3, r2, lsl #3
	ldr	r1, [r0, r7]
	and	r7, r3, r2, asr #5
	ldr	r7, [r0, r7]
	str	r7, [sp, #TEX_HALF_BOTTOM]
	and	r7, r3, r2, asr #13
	ldr	r2, [sp, #TEX_FACE]
	ldr	r3, [sp, #TEX_HALF_BOTTOM]
	ldr	r7, [r0, r7]
	str	r7, [sp, #TEX_C]
	ldr	ip, [r2, #4]
	cmp	r1, r3
	ldrh	r4, [r2, #8]
	ble	.Ltex_sorted_ab
	eor	r1, r1, r3
	eor	r3, r3, r1
	eor	r1, r1, r3
	str	r3, [sp, #TEX_HALF_BOTTOM]
	ror	ip, ip, #16
@ The second and third corners, then, after a swap there, the first two again.
.Ltex_sorted_ab:
	ldr	r0, [sp, #TEX_HALF_BOTTOM]
	ldr	r2, [sp, #TEX_C]
	cmp	r0, r2
	ble	.Ltex_sorted
	eor	r0, r0, r2
	eor	r2, r2, r0
	str	r2, [sp, #TEX_C]
	eor	r0, r0, r2
	str	r0, [sp, #TEX_HALF_BOTTOM]
	lsl	r3, r4, #16
	ror	r4, ip, #16
	orr	ip, r3, r4, lsr #16
	cmp	r1, r0
	ble	.Ltex_sorted
	eor	r1, r1, r0
	eor	r0, r0, r1
	eor	r1, r1, r0
	str	r0, [sp, #TEX_HALF_BOTTOM]
	ror	ip, ip, #16
@ A face whose top row is below the canvas, or with no rows, is skipped. Otherwise: the long
@ edge's x, u and v steps a row (divides by the height), and its x, u and v at the middle row.
.Ltex_sorted:
	asr	r3, r1, #23
	cmp	r3, #0
	ldr	r3, [sp, #TEX_SHIFT]
	ldr	r0, [sp, #TEX_FACE]
	rsb	r3, r3, #8
	str	r3, [sp, #TEX_ROW_SHIFT]
	add	r0, r0, #12
	str	r0, [sp, #TEX_NEXT_FACE]
	bgt	.Ltex_next_face
	ldr	r2, [sp, #TEX_C]
	asr	r3, r2, #16
	asr	r2, r1, #16
	str	r3, [sp, #TEX_BOTTOM_ROW]
	subs	sl, r3, r2
	str	r2, [sp, #TEX_TOP_ROW]
	beq	.Ltex_next_face
	lsl	r9, r1, #16
	ldr	r3, [sp, #TEX_HALF_BOTTOM]
	lsl	r0, ip, #16
	str	r0, [sp, #TEX_UV0]
	and	r1, r0, #0xff000000
	str	r1, [sp, #TEX_MIDDLE_V]
	ldr	r0, [sp, #TEX_C]
	ldr	r5, .Ltex_divide
	str	r4, [sp, #TEX_SAVE_R4]
	mov	r1, sl
	str	ip, [sp, #TEX_SAVE_IP]
	rsb	r3, r2, r3, asr #16
	lsl	r2, ip, #24
	str	r3, [sp, #TEX_HALF_HEIGHT]
	and	r3, r2, #0xff000000
	lsl	r7, r0, #16
	str	r2, [sp, #TEX_U0]
	rsb	r0, r9, r7
	str	r3, [sp, #TEX_MIDDLE_U]
	mov	lr, pc
	bx	r5
	str	r0, [sp, #TEX_LONG_DX]
	ldr	r4, [sp, #TEX_SAVE_R4]
	ldr	r1, [sp, #TEX_MIDDLE_V]
	lsl	r0, r4, #16
	and	r0, r0, #0xff000000
	rsb	r0, r1, r0
	mov	r1, sl
	mov	lr, pc
	bx	r5
	ldr	r4, [sp, #TEX_SAVE_R4]
	ldr	r2, [sp, #TEX_MIDDLE_U]
	mov	r1, sl
	str	r0, [sp, #TEX_LONG_DV]
	rsb	r0, r2, r4, lsl #24
	mov	lr, pc
	bx	r5
	ldr	r3, [sp, #TEX_HALF_HEIGHT]
	str	r0, [sp, #TEX_LONG_DU]
	str	r9, [sp, #TEX_A_X]
	str	r7, [sp, #TEX_C_X]
	ldr	ip, [sp, #TEX_SAVE_IP]
	cmp	r3, #0
	beq	.Ltex_middle
	ldr	r9, [sp, #TEX_LONG_DX]
	ldr	r0, [sp, #TEX_A_X]
	mla	r9, r3, r9, r0
	ldr	r1, [sp, #TEX_LONG_DV]
	ldr	r2, [sp, #TEX_MIDDLE_V]
	mla	r1, r3, r1, r2
	ldr	r0, [sp, #TEX_LONG_DU]
	str	r1, [sp, #TEX_MIDDLE_V]
	ldr	r1, [sp, #TEX_MIDDLE_U]
	mla	r0, r3, r0, r1
	str	r0, [sp, #TEX_MIDDLE_U]
@ The packed u and v step a pixel, from the middle row's width (the long edge to the second
@ corner), and r5, the direction a row runs: 1 rightward, -1 leftward. u and v start at the
@ first corner's, the long and short edges at its x, the short edge with the upper half's x step.
@ A leftward row starts one pixel left of the edges and steps u and v backward; a rightward one
@ starts u and v a step on, but crossed: it adds the packed step's u half to v and its v half to
@ u, where the rows and pixels below take u's step from the high half and v's from the low.
@ Nothing reaches this kernel, so the slip never shows on screen.
.Ltex_middle:
	ldr	r2, [sp, #TEX_HALF_BOTTOM]
	ldr	r3, [sp, #TEX_MIDDLE_V]
	and	r0, ip, #0xff000000
	str	ip, [sp, #TEX_SAVE_IP]
	lsl	sl, r2, #16
	rsb	r7, r9, sl
	asr	r7, r7, #16
	mov	r5, r7
	rsb	r0, r3, r0
	ldr	r2, .Ltex_divide
	mov	r1, r5
	mov	lr, pc
	bx	r2
	ldr	ip, [sp, #TEX_SAVE_IP]
	mov	r9, r0
	ldr	r3, [sp, #TEX_MIDDLE_U]
	mov	r1, r5
	ldr	r2, .Ltex_divide
	lsl	r0, ip, #8
	and	r0, r0, #0xff000000
	rsb	r0, r3, r0
	mov	lr, pc
	bx	r2
	mov	r2, #0x80000000
	asr	r2, r2, #15
	and	r0, r0, r2
	add	r9, r0, r9, asr #16
	ldr	r0, [sp, #TEX_UV0]
	ldr	r1, [sp, #TEX_U0]
	cmn	r7, #1
	ldr	r7, [sp, #TEX_A_X]
	str	r2, [sp, #TEX_HIGH_HALF_SPILL]
	and	r3, r0, #0xff000000
	orr	r3, r3, #0x800000
	str	r3, [sp, #TEX_V]
	orr	r1, r1, #0x800000
	str	r1, [sp, #TEX_U]
	ldr	r1, [sp, #TEX_HALF_HEIGHT]
	movgt	r5, #1
	mvnle	r5, #0
	ldr	r3, .Ltex_divide
	rsb	r0, r7, sl
	str	r7, [sp, #TEX_LONG_X]
	mov	lr, pc
	bx	r3
	str	r0, [sp, #TEX_SHORT_DX]
	str	r9, [sp, #TEX_UV_STEP]
	cmp	r5, #0
	ldr	r2, [sp, #TEX_HIGH_HALF_SPILL]
	sublt	r7, r7, #0x10000
	rsblt	r9, r9, #0
	strlt	r7, [sp, #TEX_LONG_X]
	blt	.Ltex_halves
	ldr	r0, [sp, #TEX_V]
	and	r3, r9, r2
	ldr	r1, [sp, #TEX_U]
	add	r0, r0, r3
	str	r0, [sp, #TEX_V]
	add	r1, r1, r9, lsl #16
	str	r1, [sp, #TEX_U]
@ The rows start at the top one, the upper half running to the second corner.
.Ltex_halves:
	ldr	r4, [sp, #TEX_TOP_ROW]
	ldr	r2, [sp, #TEX_SHIFT]
	ldr	r3, [sp, #TEX_FACE]
	rsb	r2, r2, #8
	str	r2, [sp, #TEX_ROW_SHIFT]
	add	r3, r3, #12
	str	r3, [sp, #TEX_NEXT_FACE]
@ One half: its end row clamped to the canvas, skipped when it has no rows.
.Ltex_half:
	ldr	r0, [sp, #TEX_HALF_BOTTOM]
	asr	r3, r0, #23
	cmp	r3, #0
	movgt	r0, #0x800000
	cmp	r4, r0, asr #16
	str	r0, [sp, #TEX_HALF_BOTTOM]
	beq	.Ltex_next_half
	ldr	r1, [sp, #TEX_UV_STEP]
	lsl	r3, r1, #16
	asr	r3, r3, #16
	str	r3, [sp, #TEX_DVDX]
@ One row from the long edge (TEX_LONG_X) to the short edge (r7). Rows above the canvas are
@ skipped. The row's u and v start from the long edge's, less their steps over the edge's
@ fraction of a pixel. A start outside the canvas moves to its edge, stepping u and v by the
@ pixels skipped, unless the row runs away from the canvas.
.Ltex_row:
	ldr	r2, [sp, #TEX_HALF_BOTTOM]
	ldr	r3, [sp, #TEX_LONG_X]
	ldr	r0, [sp, #TEX_LONG_DX]
	ldr	r1, [sp, #TEX_SHORT_DX]
	asr	r2, r2, #16
	str	r2, [sp, #TEX_HALF_END_ROW]
	add	r3, r3, r0
	str	r3, [sp, #TEX_NEXT_LONG_X]
	add	r1, r7, r1
	str	r1, [sp, #TEX_NEXT_SHORT_X]
	ldr	r2, [sp, #TEX_U]
	cmp	r4, #0
	ldr	r3, [sp, #TEX_LONG_DU]
	mov	sl, #0xff00
	ldr	r0, [sp, #TEX_V]
	asr	sl, sl, r8
	ldr	r1, [sp, #TEX_LONG_DV]
	add	r2, r2, r3
	str	r2, [sp, #TEX_NEXT_U]
	add	r0, r0, r1
	str	r0, [sp, #TEX_NEXT_V]
	add	r2, r4, #1
	str	r2, [sp, #TEX_NEXT_ROW]
	blt	.Ltex_row_step
	ldr	r3, [sp, #TEX_LONG_X]
	ldr	ip, [sp, #TEX_DVDX]
	and	r1, r3, #0xff00
	mul	ip, r1, ip
	ldr	r0, [sp, #TEX_UV_STEP]
	asr	r3, r0, #16
	mul	r2, r1, r3
	ldr	r1, [sp, #TEX_LONG_X]
	ldr	r3, [sp, #TEX_V]
	asr	r0, r1, #16
	lsrs	r1, r1, #23
	ldr	r1, [sp, #TEX_U]
	rsb	ip, ip, r3
	ldr	r3, [sp, #TEX_HIGH_HALF]
	rsb	r2, r2, r1
	and	r2, r2, r3
	orr	r2, r2, ip, lsr #16
	beq	.Ltex_span_end
	teq	r0, r5
	bpl	.Ltex_row_step
	cmp	r0, #0
	bge	.Ltex_clip_right
	rsb	r3, r0, #0
	mov	r0, #0
	b	.Ltex_skip_texels
.Ltex_divide:
	.4byte	slIWRAMSignedDivide
@ A start right of the canvas moves to column 127.
.Ltex_clip_right:
	sub	r3, r0, #127
	mov	r0, #127
@ Steps u and v past the skipped pixels.
.Ltex_skip_texels:
	mla	r2, r3, r9, r2
@ The row ends at the short edge's pixel, or just outside the canvas (-1 or 128).
.Ltex_span_end:
	asr	r3, r7, #16
	mov	ip, r3
	lsrs	r1, r7, #23
	beq	.Ltex_span
	cmn	r3, #1
	movgt	ip, #128
	mvnle	ip, #0
@ The next row's edges and u and v, then the row's pixels, unless it starts at its end or one
@ pixel past it.
.Ltex_span:
	rsb	r3, r5, r0
	cmp	r3, ip
	ldr	r3, [sp, #TEX_HALF_BOTTOM]
	ldr	r1, [sp, #TEX_LONG_X]
	asr	r3, r3, #16
	str	r3, [sp, #TEX_HALF_END_ROW]
	ldr	r3, [sp, #TEX_LONG_DX]
	add	r1, r1, r3
	str	r1, [sp, #TEX_NEXT_LONG_X]
	ldr	r1, [sp, #TEX_SHORT_DX]
	ldr	r3, [sp, #TEX_U]
	add	r7, r7, r1
	ldr	r1, [sp, #TEX_LONG_DU]
	add	r3, r3, r1
	str	r3, [sp, #TEX_NEXT_U]
	ldr	r3, [sp, #TEX_V]
	ldr	r1, [sp, #TEX_LONG_DV]
	str	r7, [sp, #TEX_NEXT_SHORT_X]
	add	r3, r3, r1
	str	r3, [sp, #TEX_NEXT_V]
	add	r3, r4, #1
	str	r3, [sp, #TEX_NEXT_ROW]
	beq	.Ltex_row_step
	and	r3, r4, #7
	asr	r1, r4, #3
	lsl	r1, r1, #10
	orr	r1, r1, r3, lsl #3
	ldr	r3, [sp, #TEX_CANVAS]
	cmp	r0, ip
	add	r1, r3, r1
	beq	.Ltex_row_step
@ One pixel: the texel at (u, v), kept where it is brighter than the pixel (the test of the texel
@ against 0 never passes for a byte).
.Ltex_pixel:
	and	r3, sl, r2, lsr r8
	orr	r3, r3, r2, lsr #24
	ldrb	r7, [r6, r3]
	cmp	r7, #0
	blt	.Ltex_pixel_step
	asr	r3, r0, #3
	and	lr, r0, #7
	orr	r3, lr, r3, lsl #6
	ldrb	r4, [r1, r3]
	cmp	r4, r7
	strblt	r7, [r1, r3]
@ Steps u, v and the column until the row's end.
.Ltex_pixel_step:
	add	r2, r2, r9
	add	r0, r0, r5
	cmp	r0, ip
	bne	.Ltex_pixel
@ Moves to the next row until the half's end row.
.Ltex_row_step:
	ldr	r0, [sp, #TEX_NEXT_LONG_X]
	ldr	r7, [sp, #TEX_NEXT_SHORT_X]
	ldr	r1, [sp, #TEX_NEXT_U]
	ldr	r2, [sp, #TEX_NEXT_V]
	ldr	r4, [sp, #TEX_NEXT_ROW]
	ldr	r3, [sp, #TEX_HALF_END_ROW]
	str	r0, [sp, #TEX_LONG_X]
	str	r1, [sp, #TEX_U]
	cmp	r4, r3
	str	r2, [sp, #TEX_V]
	bne	.Ltex_row
@ After the upper half, unless the rows have left the canvas or the lower half has none: the
@ short edge restarts at the second corner with the lower half's x step, and the half runs to
@ the third corner.
.Ltex_next_half:
	asr	r3, r4, #7
	cmp	r3, #0
	bgt	.Ltex_next_face
	ldr	r0, [sp, #TEX_BOTTOM_ROW]
	ldr	r1, [sp, #TEX_HALF_BOTTOM]
	subs	r0, r0, r1, asr #16
	str	r0, [sp, #TEX_HALF_HEIGHT]
	beq	.Ltex_next_face
	ldr	r2, [sp, #TEX_C_X]
	lsl	r7, r1, #16
	ldr	r1, [sp, #TEX_HALF_HEIGHT]
	str	r4, [sp, #TEX_SAVE_R4]
	ldr	r3, .Ltex_divide_lower
	rsb	r0, r7, r2
	mov	lr, pc
	bx	r3
	str	r0, [sp, #TEX_SHORT_DX]
	sub	r3, r7, #0x10000
	ldr	r0, [sp, #TEX_C]
	cmp	r5, #0
	ldr	r4, [sp, #TEX_SAVE_R4]
	movlt	r7, r3
	str	r0, [sp, #TEX_HALF_BOTTOM]
	b	.Ltex_half
.Ltex_divide_lower:
	.4byte	slIWRAMSignedDivide
@ Moves to the next face until the list ends.
.Ltex_next_face:
	ldr	r1, [sp, #TEX_NEXT_FACE]
	str	r1, [sp, #TEX_FACE]
	ldr	r2, [r1]
	ldr	r8, [sp, #TEX_ROW_SHIFT]
	lsls	r3, r2, #8
	bne	.Ltex_face
@ Returns.
.Ltex_done:
	add	sp, sp, #144
	pop	{r5, r6, r7, r8, r9, sl, lr}
	bx	lr
@ btRenderFillShadedMeshKernel(faces, vertices, texture, textureShift, shade):
@ btRenderFillTexturedMeshKernel with shade added to each texel, a texel made negative skipped.
@ Its frame holds the same values, some at other offsets, and the fifth argument above it:
	.equ SHADE_SAVE_IP,          0  @ the second word of the face while a divide runs
	.equ SHADE_SAVE_R4,          4  @ r4 across a divide: the third corner's uv, then the row
	.equ SHADE_HIGH_HALF_SPILL,  8  @ 0xffff0000 again
	.equ SHADE_BOTTOM_ROW,      12  @ the third corner's y
	.equ SHADE_HALF_END_ROW,    16  @ the row this half ends at
	.equ SHADE_C_X,             20  @ the third corner's x (16.16)
	.equ SHADE_TOP_ROW,         24  @ the first corner's y
	.equ SHADE_A_X,             28  @ the first corner's x (16.16)
	.equ SHADE_NEXT_SHORT_X,    32  @ the short edge's x on the next row
	.equ SHADE_NEXT_V,          36  @ v on the long edge on the next row
	.equ SHADE_NEXT_U,          40  @ u on the long edge on the next row
	.equ SHADE_NEXT_ROW,        44  @ the next row
	.equ SHADE_NEXT_LONG_X,     48  @ the long edge's x on the next row
	.equ SHADE_ROW_SHIFT,       52  @ 8 - textureShift: turns v's whole part into a row offset
	.equ SHADE_NEXT_FACE,       56  @ the face after this one (12 bytes on)
	.equ SHADE_HIGH_HALF,       64  @ 0xffff0000, which picks u's half of a packed u and v
	.equ SHADE_DVDX,            68  @ v's step a pixel (8.8, sign-extended)
	.equ SHADE_MIDDLE_WIDTH,    72  @ the row's width at the middle row, in pixels
	.equ SHADE_C_X_SPILL,       76  @ the third corner's x (16.16), copied to SHADE_C_X
	.equ SHADE_U0,              80  @ the first corner's u << 24
	.equ SHADE_UV0,             84  @ the first corner's u and v << 16
	.equ SHADE_MIDDLE_U,        88  @ u on the long edge at the middle row (from SHADE_U0)
	.equ SHADE_MIDDLE_V,        92  @ v on the long edge at the middle row (from v0 << 24)
	.equ SHADE_UV_STEP,         96  @ u and v's packed step a pixel to the right
	.equ SHADE_V,              100  @ v on the long edge (8.24)
	.equ SHADE_U,              104  @ u on the long edge (8.24)
	.equ SHADE_SHORT_DX,       108  @ the short edge's x step a row
	.equ SHADE_LONG_X,         112  @ the long edge's x (16.16), where a row starts
	.equ SHADE_LONG_DU,        116  @ the long edge's u step a row
	.equ SHADE_LONG_DV,        120  @ the long edge's v step a row
	.equ SHADE_LONG_DX,        124  @ the long edge's x step a row
	.equ SHADE_HALF_HEIGHT,    128  @ the upper half's rows, then the lower half's
	.equ SHADE_C,              132  @ the third corner's vertex word
	.equ SHADE_HALF_BOTTOM,    136  @ the corner this half ends at: the second, then the third
	.equ SHADE_CANVAS,         140  @ the battle canvas
	.equ SHADE_SHIFT,          144  @ textureShift
	.equ SHADE_VERTICES,       148  @ the vertices
	.equ SHADE_FACE,           152  @ the face being drawn
	.equ SHADE_ARG_SHADE,      184  @ shade, the fifth argument, above the frame and the pushes
	arm_entry btRenderFillShadedMeshKernel
	push	{r5, r6, r7, r8, r9, sl, lr}
	sub	sp, sp, #156
	str	r0, [sp, #SHADE_FACE]
	str	r1, [sp, #SHADE_VERTICES]
	str	r3, [sp, #SHADE_SHIFT]
	mov	r3, #0x3000000
	ldr	r3, [r3, #96]
	mov	r6, r2
	str	r3, [sp, #SHADE_CANVAS]
	ldr	r1, [sp, #SHADE_SHIFT]
	ldr	r2, [r0]
	rsb	r8, r1, #8
	lsls	r3, r2, #8
	beq	.Lshade_done
	mov	r4, #0x80000000
	asr	r4, r4, #15
	str	r4, [sp, #SHADE_HIGH_HALF]
@ As .Ltex_face.
.Lshade_face:
	mov	r3, #0x7f0
	add	r3, r3, #8
	ldr	r0, [sp, #SHADE_VERTICES]
	and	r7, r3, r2, lsl #3
	ldr	r1, [r0, r7]
	and	r7, r3, r2, asr #5
	ldr	r7, [r0, r7]
	str	r7, [sp, #SHADE_HALF_BOTTOM]
	and	r7, r3, r2, asr #13
	ldr	r2, [sp, #SHADE_FACE]
	ldr	r3, [sp, #SHADE_HALF_BOTTOM]
	ldr	r7, [r0, r7]
	str	r7, [sp, #SHADE_C]
	ldr	ip, [r2, #4]
	cmp	r1, r3
	ldrh	r4, [r2, #8]
	ble	.Lshade_sorted_ab
	eor	r1, r1, r3
	eor	r3, r3, r1
	eor	r1, r1, r3
	str	r3, [sp, #SHADE_HALF_BOTTOM]
	ror	ip, ip, #16
@ As .Ltex_sorted_ab.
.Lshade_sorted_ab:
	ldr	r0, [sp, #SHADE_HALF_BOTTOM]
	ldr	r2, [sp, #SHADE_C]
	cmp	r0, r2
	ble	.Lshade_sorted
	eor	r0, r0, r2
	eor	r2, r2, r0
	str	r2, [sp, #SHADE_C]
	eor	r0, r0, r2
	str	r0, [sp, #SHADE_HALF_BOTTOM]
	lsl	r3, r4, #16
	ror	r4, ip, #16
	orr	ip, r3, r4, lsr #16
	cmp	r1, r0
	ble	.Lshade_sorted
	eor	r1, r1, r0
	eor	r0, r0, r1
	eor	r1, r1, r0
	str	r0, [sp, #SHADE_HALF_BOTTOM]
	ror	ip, ip, #16
@ As .Ltex_sorted.
.Lshade_sorted:
	asr	r3, r1, #23
	cmp	r3, #0
	ldr	r3, [sp, #SHADE_SHIFT]
	ldr	r0, [sp, #SHADE_FACE]
	rsb	r3, r3, #8
	str	r3, [sp, #SHADE_ROW_SHIFT]
	add	r0, r0, #12
	str	r0, [sp, #SHADE_NEXT_FACE]
	bgt	.Lshade_next_face
	ldr	r2, [sp, #SHADE_C]
	asr	r3, r2, #16
	asr	r2, r1, #16
	str	r3, [sp, #SHADE_BOTTOM_ROW]
	subs	sl, r3, r2
	str	r2, [sp, #SHADE_TOP_ROW]
	beq	.Lshade_next_face
	lsl	r9, r1, #16
	ldr	r3, [sp, #SHADE_HALF_BOTTOM]
	lsl	r0, ip, #16
	str	r0, [sp, #SHADE_UV0]
	and	r1, r0, #0xff000000
	str	r1, [sp, #SHADE_MIDDLE_V]
	ldr	r0, [sp, #SHADE_C]
	ldr	r5, .Lshade_divide
	str	r4, [sp, #SHADE_SAVE_R4]
	mov	r1, sl
	str	ip, [sp, #SHADE_SAVE_IP]
	rsb	r3, r2, r3, asr #16
	lsl	r2, ip, #24
	str	r3, [sp, #SHADE_HALF_HEIGHT]
	and	r3, r2, #0xff000000
	str	r2, [sp, #SHADE_U0]
	lsl	r0, r0, #16
	str	r0, [sp, #SHADE_C_X_SPILL]
	rsb	r0, r9, r0
	str	r3, [sp, #SHADE_MIDDLE_U]
	mov	lr, pc
	bx	r5
	str	r0, [sp, #SHADE_LONG_DX]
	ldr	r4, [sp, #SHADE_SAVE_R4]
	ldr	r1, [sp, #SHADE_MIDDLE_V]
	lsl	r0, r4, #16
	and	r0, r0, #0xff000000
	rsb	r0, r1, r0
	mov	r1, sl
	mov	lr, pc
	bx	r5
	ldr	r4, [sp, #SHADE_SAVE_R4]
	ldr	r2, [sp, #SHADE_MIDDLE_U]
	mov	r1, sl
	str	r0, [sp, #SHADE_LONG_DV]
	rsb	r0, r2, r4, lsl #24
	mov	lr, pc
	bx	r5
	ldr	r3, [sp, #SHADE_HALF_HEIGHT]
	str	r0, [sp, #SHADE_LONG_DU]
	str	r9, [sp, #SHADE_A_X]
	ldr	r4, [sp, #SHADE_C_X_SPILL]
	ldr	ip, [sp, #SHADE_SAVE_IP]
	cmp	r3, #0
	str	r4, [sp, #SHADE_C_X]
	beq	.Lshade_middle
	ldr	r9, [sp, #SHADE_LONG_DX]
	ldr	r0, [sp, #SHADE_A_X]
	mla	r9, r3, r9, r0
	ldr	r1, [sp, #SHADE_LONG_DV]
	ldr	r2, [sp, #SHADE_MIDDLE_V]
	mla	r1, r3, r1, r2
	ldr	r4, [sp, #SHADE_LONG_DU]
	ldr	r0, [sp, #SHADE_MIDDLE_U]
	mla	r4, r3, r4, r0
	str	r1, [sp, #SHADE_MIDDLE_V]
	str	r4, [sp, #SHADE_MIDDLE_U]
@ As .Ltex_middle, with the same crossed step.
.Lshade_middle:
	ldr	r1, [sp, #SHADE_HALF_BOTTOM]
	str	ip, [sp, #SHADE_SAVE_IP]
	and	r0, ip, #0xff000000
	ldr	r3, .Lshade_divide
	lsl	sl, r1, #16
	rsb	r2, r9, sl
	asr	r2, r2, #16
	str	r2, [sp, #SHADE_MIDDLE_WIDTH]
	mov	r5, r2
	ldr	r2, [sp, #SHADE_MIDDLE_V]
	mov	r1, r5
	rsb	r0, r2, r0
	mov	lr, pc
	bx	r3
	ldr	ip, [sp, #SHADE_SAVE_IP]
	mov	r9, r0
	ldr	r4, [sp, #SHADE_MIDDLE_U]
	mov	r1, r5
	ldr	r2, .Lshade_divide
	lsl	r0, ip, #8
	and	r0, r0, #0xff000000
	rsb	r0, r4, r0
	mov	lr, pc
	bx	r2
	mov	r2, #0x80000000
	asr	r2, r2, #15
	ldr	r3, [sp, #SHADE_MIDDLE_WIDTH]
	and	r0, r0, r2
	ldr	r4, [sp, #SHADE_UV0]
	add	r9, r0, r9, asr #16
	ldr	r0, [sp, #SHADE_U0]
	ldr	r7, [sp, #SHADE_A_X]
	ldr	r1, [sp, #SHADE_HALF_HEIGHT]
	str	r2, [sp, #SHADE_HIGH_HALF_SPILL]
	cmn	r3, #1
	and	r3, r4, #0xff000000
	orr	r3, r3, #0x800000
	str	r3, [sp, #SHADE_V]
	orr	r0, r0, #0x800000
	str	r0, [sp, #SHADE_U]
	movgt	r5, #1
	mvnle	r5, #0
	ldr	r3, .Lshade_divide
	rsb	r0, r7, sl
	str	r7, [sp, #SHADE_LONG_X]
	mov	lr, pc
	bx	r3
	str	r0, [sp, #SHADE_SHORT_DX]
	str	r9, [sp, #SHADE_UV_STEP]
	cmp	r5, #0
	ldr	r2, [sp, #SHADE_HIGH_HALF_SPILL]
	sublt	r7, r7, #0x10000
	rsblt	r9, r9, #0
	strlt	r7, [sp, #SHADE_LONG_X]
	blt	.Lshade_halves
	ldr	r4, [sp, #SHADE_V]
	and	r3, r9, r2
	ldr	r0, [sp, #SHADE_U]
	add	r4, r4, r3
	str	r4, [sp, #SHADE_V]
	add	r0, r0, r9, lsl #16
	str	r0, [sp, #SHADE_U]
@ As .Ltex_halves.
.Lshade_halves:
	ldr	r4, [sp, #SHADE_TOP_ROW]
	ldr	r1, [sp, #SHADE_SHIFT]
	ldr	r2, [sp, #SHADE_FACE]
	rsb	r1, r1, #8
	str	r1, [sp, #SHADE_ROW_SHIFT]
	add	r2, r2, #12
	str	r2, [sp, #SHADE_NEXT_FACE]
@ As .Ltex_half.
.Lshade_half:
	ldr	r0, [sp, #SHADE_HALF_BOTTOM]
	asr	r3, r0, #23
	cmp	r3, #0
	movgt	r0, #0x800000
	cmp	r4, r0, asr #16
	str	r0, [sp, #SHADE_HALF_BOTTOM]
	beq	.Lshade_next_half
	ldr	r1, [sp, #SHADE_UV_STEP]
	lsl	r3, r1, #16
	asr	r3, r3, #16
	str	r3, [sp, #SHADE_DVDX]
@ As .Ltex_row, lr holding the shade.
.Lshade_row:
	ldr	lr, [sp, #SHADE_ARG_SHADE]
	ldr	r2, [sp, #SHADE_HALF_BOTTOM]
	ldr	r3, [sp, #SHADE_LONG_X]
	ldr	r0, [sp, #SHADE_LONG_DX]
	ldr	r1, [sp, #SHADE_SHORT_DX]
	asr	r2, r2, #16
	str	r2, [sp, #SHADE_HALF_END_ROW]
	add	r3, r3, r0
	str	r3, [sp, #SHADE_NEXT_LONG_X]
	add	r1, r7, r1
	str	r1, [sp, #SHADE_NEXT_SHORT_X]
	ldr	r2, [sp, #SHADE_U]
	cmp	r4, #0
	ldr	r3, [sp, #SHADE_LONG_DU]
	mov	sl, #0xff00
	ldr	r0, [sp, #SHADE_V]
	asr	sl, sl, r8
	ldr	r1, [sp, #SHADE_LONG_DV]
	add	r2, r2, r3
	str	r2, [sp, #SHADE_NEXT_U]
	add	r0, r0, r1
	str	r0, [sp, #SHADE_NEXT_V]
	add	r2, r4, #1
	str	r2, [sp, #SHADE_NEXT_ROW]
	blt	.Lshade_row_step
	ldr	r3, [sp, #SHADE_LONG_X]
	ldr	ip, [sp, #SHADE_DVDX]
	and	r1, r3, #0xff00
	mul	ip, r1, ip
	ldr	r0, [sp, #SHADE_UV_STEP]
	asr	r3, r0, #16
	mul	r2, r1, r3
	ldr	r1, [sp, #SHADE_LONG_X]
	ldr	r3, [sp, #SHADE_V]
	asr	r0, r1, #16
	lsrs	r1, r1, #23
	ldr	r1, [sp, #SHADE_U]
	rsb	ip, ip, r3
	ldr	r3, [sp, #SHADE_HIGH_HALF]
	rsb	r2, r2, r1
	and	r2, r2, r3
	orr	r2, r2, ip, lsr #16
	beq	.Lshade_span_end
	teq	r0, r5
	bpl	.Lshade_row_step
	cmp	r0, #0
	bge	.Lshade_clip_right
	rsb	r3, r0, #0
	mov	r0, #0
	b	.Lshade_skip_texels
.Lshade_divide:
	.4byte	slIWRAMSignedDivide
@ As .Ltex_clip_right.
.Lshade_clip_right:
	sub	r3, r0, #127
	mov	r0, #127
@ As .Ltex_skip_texels.
.Lshade_skip_texels:
	mla	r2, r3, r9, r2
@ As .Ltex_span_end.
.Lshade_span_end:
	asr	r3, r7, #16
	mov	ip, r3
	lsrs	r1, r7, #23
	beq	.Lshade_span
	cmn	r3, #1
	movgt	ip, #128
	mvnle	ip, #0
@ As .Ltex_span.
.Lshade_span:
	rsb	r3, r5, r0
	cmp	r3, ip
	ldr	r3, [sp, #SHADE_HALF_BOTTOM]
	ldr	r1, [sp, #SHADE_LONG_X]
	asr	r3, r3, #16
	str	r3, [sp, #SHADE_HALF_END_ROW]
	ldr	r3, [sp, #SHADE_LONG_DX]
	add	r1, r1, r3
	str	r1, [sp, #SHADE_NEXT_LONG_X]
	ldr	r1, [sp, #SHADE_SHORT_DX]
	ldr	r3, [sp, #SHADE_U]
	add	r7, r7, r1
	ldr	r1, [sp, #SHADE_LONG_DU]
	add	r3, r3, r1
	str	r3, [sp, #SHADE_NEXT_U]
	ldr	r3, [sp, #SHADE_V]
	ldr	r1, [sp, #SHADE_LONG_DV]
	str	r7, [sp, #SHADE_NEXT_SHORT_X]
	add	r3, r3, r1
	str	r3, [sp, #SHADE_NEXT_V]
	add	r3, r4, #1
	str	r3, [sp, #SHADE_NEXT_ROW]
	beq	.Lshade_row_step
	and	r3, r4, #7
	asr	r1, r4, #3
	lsl	r1, r1, #10
	orr	r1, r1, r3, lsl #3
	ldr	r4, [sp, #SHADE_CANVAS]
	cmp	r0, ip
	add	r1, r4, r1
	beq	.Lshade_row_step
@ One pixel: the texel at (u, v) plus the shade, skipped when negative and kept where it is
@ brighter than the pixel.
.Lshade_pixel:
	and	r3, sl, r2, lsr r8
	orr	r3, r3, r2, lsr #24
	ldrb	r7, [r6, r3]
	adds	r7, r7, lr
	bmi	.Lshade_pixel_step
	asr	r3, r0, #3
	and	r4, r0, #7
	orr	r3, r4, r3, lsl #6
	ldrb	r4, [r1, r3]
	cmp	r4, r7
	strblt	r7, [r1, r3]
@ As .Ltex_pixel_step.
.Lshade_pixel_step:
	add	r2, r2, r9
	add	r0, r0, r5
	cmp	r0, ip
	bne	.Lshade_pixel
@ As .Ltex_row_step.
.Lshade_row_step:
	ldr	r0, [sp, #SHADE_NEXT_LONG_X]
	ldr	r7, [sp, #SHADE_NEXT_SHORT_X]
	ldr	r1, [sp, #SHADE_NEXT_U]
	ldr	r2, [sp, #SHADE_NEXT_V]
	ldr	r4, [sp, #SHADE_NEXT_ROW]
	ldr	r3, [sp, #SHADE_HALF_END_ROW]
	str	r0, [sp, #SHADE_LONG_X]
	str	r1, [sp, #SHADE_U]
	cmp	r4, r3
	str	r2, [sp, #SHADE_V]
	bne	.Lshade_row
@ As .Ltex_next_half.
.Lshade_next_half:
	asr	r3, r4, #7
	cmp	r3, #0
	bgt	.Lshade_next_face
	ldr	r0, [sp, #SHADE_BOTTOM_ROW]
	ldr	r1, [sp, #SHADE_HALF_BOTTOM]
	subs	r0, r0, r1, asr #16
	str	r0, [sp, #SHADE_HALF_HEIGHT]
	beq	.Lshade_next_face
	ldr	r2, [sp, #SHADE_C_X]
	lsl	sl, r1, #16
	ldr	r1, [sp, #SHADE_HALF_HEIGHT]
	str	r4, [sp, #SHADE_SAVE_R4]
	ldr	r3, .Lshade_divide_lower
	rsb	r0, sl, r2
	mov	lr, pc
	bx	r3
	mov	r7, sl
	str	r0, [sp, #SHADE_SHORT_DX]
	sub	r3, r7, #0x10000
	ldr	r0, [sp, #SHADE_C]
	cmp	r5, #0
	ldr	r4, [sp, #SHADE_SAVE_R4]
	movlt	r7, r3
	str	r0, [sp, #SHADE_HALF_BOTTOM]
	b	.Lshade_half
.Lshade_divide_lower:
	.4byte	slIWRAMSignedDivide
@ As .Ltex_next_face.
.Lshade_next_face:
	ldr	r1, [sp, #SHADE_NEXT_FACE]
	str	r1, [sp, #SHADE_FACE]
	ldr	r2, [r1]
	ldr	r8, [sp, #SHADE_ROW_SHIFT]
	lsls	r3, r2, #8
	bne	.Lshade_face
@ Returns.
.Lshade_done:
	add	sp, sp, #156
	pop	{r5, r6, r7, r8, r9, sl, lr}
	bx	lr
