@ An unused ARM copy of the perspective map's scanline table builder (fdWorldMapBuildScanlineTable
@ is the Thumb one). It calls slIWRAMSquart and slIWRAMTransformVector by bl through two 8-byte
@ stubs placed after its literal pool.
@ Why assembly: lines 22 and 84 bl to its own stubs (lines 100-112), inside it: GCC 2.95.2 emits a
@ function whole, and calls by bl only a function's symbol. Its Thumb entry is bx pc (stub.inc).
.syntax unified
	.include "games/tla/src/system/stub.inc"

	arm_entry fdWorldMapBuildScanlineTableArm
	push	{r5, r6, r7, r8, r9, sl, lr}
	mov	r5, #0
	sub	sp, sp, #76
	str	r5, [sp, #48]
	ldr	r3, [r1]
	str	r0, [sp, #8]
	mov	r7, r2
	str	r3, [sp, #44]
	add	r0, sp, #44
	ldr	r3, [r1, #8]
	add	r1, sp, #12
	str	r3, [sp, #52]
	bl	.Lcall_transform
	ldr	r3, [sp, #20]
	ldr	r1, [sp, #8]
	smull	r2, r3, r1, r3
	lsl	r3, r3, #16
	orr	r3, r3, r2, lsr #16
	ldr	r0, [sp, #16]
	mov	r8, r5
	ldr	r2, .Lprojection_work
	rsb	r0, r3, r0
	str	r0, [sp, #4]
	mov	r9, #0x8000
	ldr	r1, [r2]
	mov	sl, r8
	rsb	r1, r1, #0
	str	r1, [sp]
.Lscanline:
	ldr	r2, .Lprojection_center_y
	ldr	r0, [sp]
	ldr	r1, [r2]
	ldr	r3, .Ldiv_fx
	rsb	r1, r8, r1
	lsl	r1, r1, #16
	mov	lr, pc
	bx	r3
	ldr	r1, [sp, #8]
	mov	r5, r0
	ldr	r2, .Ldiv_fx
	cmp	r5, r1
	subne	r0, r5, r1
	moveq	r0, #1
	ldr	r1, [sp, #4]
	mov	lr, pc
	bx	r2
	subs	r6, r0, #0
	bge	.Labove_horizon
	rsb	r1, r6, #0
	smull	r3, r1, r9, r1
	lsl	r1, r1, #16
	orr	r1, r1, r3, lsr #16
	ldr	r3, .Lprojection_work
	ldr	r2, .Ldiv_fx
	ldr	r0, [r3]
	mov	lr, pc
	bx	r2
	str	r0, [r7]
	smull	r2, r1, r5, r6
	lsl	r5, r1, #16
	orr	r5, r5, r2, lsr #16
	add	r2, sp, #16
	ldm	r2, {r2, r3}
	rsb	r3, r6, r3
	asr	r3, r3, #4
	rsb	r5, r2, r5
	asr	r5, r5, #4
	smull	r2, r0, r3, r3
	lsl	r3, r0, #16
	orr	r3, r3, r2, lsr #16
	smull	r1, r0, r5, r5
	lsl	r0, r0, #16
	orr	r0, r0, r1, lsr #16
	add	r0, r3, r0
	bl	.Lcall_squart
	lsl	r0, r0, #12
	cmp	r5, #0
	rsblt	r0, r0, #0
	smull	r3, r0, r9, r0
	lsl	r0, r0, #16
	orr	r0, r0, r3, lsr #16
	str	r0, [r7, #4]
	b	.Lnext_scanline

.Lprojection_work:
	.4byte	ProjectionWork
.Lprojection_center_y:
	.4byte	ProjectionWork + 16
.Ldiv_fx:
	.4byte	slIWRAMDivFX
.Lcall_squart:
	ldr	pc, [pc, #-4]
	.4byte	slIWRAMSquart
.Lcall_transform:
	ldr	pc, [pc, #-4]
	@ The Japanese edition's second stub reaches slIWRAMSquart, as its first
	@ does, so the transform's call takes a square root there; the later
	@ editions reach slIWRAMTransformVector.
	.ifdef TLA_EDITION_JA
	.4byte	slIWRAMSquart
	.else
	.4byte	slIWRAMTransformVector
	.endif

.Labove_horizon:
	str	sl, [r7]
	str	sl, [r7, #4]
.Lnext_scanline:
	str	sl, [r7, #8]
	add	r8, r8, #1
	str	sl, [r7, #12]
	add	r7, r7, #20
	cmp	r8, #159
	ble	.Lscanline
	add	sp, sp, #76
	pop	{r5, r6, r7, r8, r9, sl, lr}
	bx	lr
