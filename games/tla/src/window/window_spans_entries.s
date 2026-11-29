@ Why assembly: the Thumb entry of the cell tiles builder: callers enter in
@ Thumb and bx pc switches to the ARM code of mnScanlineWindowBuildSpans
@ (window_spans.c) that follows, a mode switch inside a function.
@ The halfword after it is never run.
.syntax unified
	.include "games/tla/src/system/stub.inc"

	arm_entry mnScanlineWindowBuildSpansCode
