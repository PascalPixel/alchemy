@ The Thumb entry of the cell tiles builder: callers enter in Thumb and bx pc switches to the ARM
@ code of mnScanlineWindowBuildSpans (window_spans.c) that follows.
@ Why assembly: line 8, arm_entry's bx pc (stub.inc): alchemy-gcc and old_agbcc never print bx pc
@ in Thumb code.
.syntax unified
	.include "games/tla/src/system/stub.inc"

	arm_entry mnScanlineWindowBuildSpansCode
