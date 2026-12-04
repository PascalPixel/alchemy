@ A stub, 8 bytes: it loads target's address into r4 and jumps to
@ it. Code calls a function of another module or overlay through its stub. A
@ stub is usually named for its target with Stub added:
@ mnTextDrawNumberAtOffsetStub reaches mnTextDrawNumberAtOffset. It may use r4
@ freely because every game C file is compiled with -fcall-used-r4, so no
@ caller expects r4 to survive a call, and bx switches to ARM for the IWRAM
@ functions.
@ Why assembly: line 15, bx r4: alchemy-gcc and old_agbcc bx only to lr or r0-r3.
	.syntax unified
	.include "games/common/sdk/hardware.inc"
.macro unnamed_stub target
    .thumb
    .balign 4
    ldr r4, .Lstub_target\@
    bx r4
    .balign 4
.Lstub_target\@:
    .4byte \target
.endm

@ Publish a named entry in a module's jump table or overlay import table.
@ When target is omitted, calls <name>Stub (the standard overlay import form).
.macro stub name, target=
    .thumb
    .balign 4
    .global \name
    .thumb_func
\name:
.ifb \target
    unnamed_stub \name\()Stub
.else
    unnamed_stub \target
.endif
.endm

@ Publish a module stub whose name is <target>Stub.
.macro export_stub target
    stub \target\()Stub, \target
.endm

@ Thumb-to-ARM entry veneer (4 bytes: bx pc + 0x0200 padding halfword) used
@ before RAM-loaded ARM functions called via Thumb indirect BL in TLA.
@ Why assembly: line 54, bx pc: alchemy-gcc and old_agbcc never print bx pc in Thumb code.
.macro arm_entry code_name, func_name=
    .thumb
    .balign 4
    .global \code_name
\code_name:
.ifnb \func_name
    .global \func_name
    .thumb_func
\func_name:
.endif
    bx pc
    .2byte 0x0200
    .arm
.endm

@ Dual-mode Thumb-to-ARM entry placed directly after ARM code that falls into
@ it. Its word, 78 47 00 02, is two instructions at once. A Thumb caller runs
@ bx pc (0x4778) and lands on the ARM code after the word; the halfword
@ 0x0200 (lsls r0, r0, #8) is never run. ARM code that falls through or
@ branches in runs the whole word as andeq r4, r0, #120, 14, which writes r4
@ only when Z is set. Without code_name it emits only the word, for a spot
@ that keeps it though only ARM code reaches it.
@ Why assembly: line 75, andeq r4, r0, #120, 14: as encodes a compiled 0x1e00000 as #30, 12, and the
@ same word is Thumb bx pc.
.macro arm_entry_fallthrough code_name=
    .arm
    .balign 4
.ifnb \code_name
    .global \code_name
\code_name:
.endif
    andeq r4, r0, #120, 14
.endm

@ Lone Thumb BL-suffix indirect call through a register holding a Thumb
@ (or Thumb-veneered) target address.
.macro bl_via reg
    mov lr, \reg
    .inst.n 0xf800
.endm

@ Stack-DMA kernel loader: copies size bytes of kernel onto the stack via DMA3,
@ calls the copy (via bl_via sp, or _call_via_sp when via_sp is non-zero), and
@ tears down the frame.
@ Why assembly: adr r4, .Ldma_\name: alchemy-gcc and old_agbcc print no Thumb adr.
.macro dma_stack_call name:req, kernel:req, size:req, via_sp=0
    .thumb
    .balign 4
    .global \name
    .thumb_func
\name:
    push    {r5, r6, r7, lr}
    adr     r4, .Ldma_\name
    ldmia   r4, {r4, r5, r7}
    sub     sp, #\size
    mov     r6, sp
    stmia   r4!, {r5, r6, r7}
    .if \via_sp
    bl      _call_via_sp
    .else
    bl_via  sp
    .endif
    add     sp, #\size
    pop     {r5, r6, r7, pc}
    .balign 4
.Ldma_\name:
    .4byte  REG_DMA3
    .4byte  \kernel
    .4byte  DMA_ENABLE_32BIT | (\size / 4)
.endm
