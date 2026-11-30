@ The Thumb entry of the cell tiles builder: callers enter in Thumb and bx pc switches to the ARM
@ code of mnScanlineWindowBuildSpans (window_spans.c) that follows.
@ Why assembly: line 8, arm_entry's bx pc (stub.inc): no Thumb pattern of alchemy-gcc or
@ old_agbcc names pc.
.syntax unified
	.include "games/tla/src/system/stub.inc"

	arm_entry mnScanlineWindowBuildSpansCode
