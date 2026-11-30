@ Publishes a RAM object for iwram.s, iwram_high.s and ewram.s: a global label
@ named name, followed by size bytes when size is given. A label without a size
@ marks where the next object, or the end of the section, begins.
.macro ram name, size=0
    .global \name
\name:
.if \size
    .space \size
.endif
.endm
