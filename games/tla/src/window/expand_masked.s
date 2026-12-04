@ Why assembly: tile_expand's push {r5, r6, r7, r8, r9, sl} (tile_expand.inc:12): GCC 2.95.2
@ always pushes lr with saved registers. Its Thumb entry is arm_entry's bx pc (stub.inc).
.syntax unified
	.include "games/tla/src/system/stub.inc"
	.include "games/tla/src/window/tile_expand.inc"

	tile_expand mnTileExpandMaskedCode, TileExpandMaskedCodeSize, masked=1
