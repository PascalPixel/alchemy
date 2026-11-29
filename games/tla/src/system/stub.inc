@ A stub, 8 bytes: it loads target's address into r4 and jumps to
@ it. Code calls a function of another module or overlay through its stub. A
@ stub is usually named for its target with Stub added:
@ mnTextDrawNumberAtOffsetStub reaches mnTextDrawNumberAtOffset. It may use r4
@ freely because every game C file is compiled with -fcall-used-r4, so no
@ caller expects r4 to survive a call, and bx switches to ARM for the IWRAM
@ functions.
	.syntax unified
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

@ Dual-mode Thumb-to-ARM entry placed directly after fallthrough ARM code:
@ 0x02004778 is a Thumb `bx pc; .2byte 0x0200` when entered from Thumb, and
@ an ARM `andeq r4, r0, #120, 14` (no-op when Z=0) when fallen into from ARM.
.macro arm_entry_fallthrough code_name
    .arm
    .balign 4
    .global \code_name
\code_name:
    .4byte 0x02004778
.endm

@ Lone Thumb BL-suffix indirect call through a register holding a Thumb
@ (or Thumb-veneered) target address.
.macro bl_via reg
    mov lr, \reg
    .inst.n 0xf800
.endm
