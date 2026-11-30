@ A stub, 8 bytes: it loads target's address into r4 and jumps to
@ it. Code calls a function of another module or overlay through its stub. A
@ stub is usually named for its target with Stub added:
@ mnTextDrawNumberAtOffsetStub reaches mnTextDrawNumberAtOffset. It may use r4
@ freely because every game C file is compiled with -fcall-used-r4, so no
@ caller expects r4 to survive a call, and bx switches to ARM for the IWRAM
@ functions.
@ Why assembly: line 14, bx r4: alchemy-gcc and old_agbcc bx only to lr or r0-r3.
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
