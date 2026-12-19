# Shared Code (`games/common/`)

In either game, removing an item closes the gap in the character’s pack and
keeps the remaining items in order. Both games call the same
[`gmInventoryCompactSlots`](game/inventory_slots.h) when removing items or
saving an inventory snapshot. The routines that decide what to take from the
party stay in [The Broken Seal](../tbs/src/game/README.md) and
[The Lost Age](../tla/src/game/README.md).

This directory holds source and data formats the two games use identically.
A shared header can describe one part of a larger system. For example,
[`menu/djinn_entry.h`](menu/djinn_entry.h) describes the bits of a list
entry. Each game keeps its own tutorial text and screen state. Shared files
have no game-selection branches.

## File map

| Directory | Contents |
| --- | --- |
| [`sdk/`](sdk/README.md) | Flash saves, the MusicPlayer2000 sound driver and hardware definitions |
| `engine/` | Cartridge entry, move-to-front decoding, background decoding, colour blending, link transfers and actor wandering |
| `battle/` | First strikes, weapon kinds, arena link order, prompts, recovery, action staging and timing for Meteor and Outer Space |
| `field/` | Emote bubbles and flags for effects attached to actors |
| `game/` | Inventory slot compaction |
| `menu/` | Djinn list dimensions and packed entries, chooser results, item use, list layout, cancellation and status displays |
| `shop/` | Sanctum services, donations and sparkle states |
| `window/` | Djinn counts, summon order and target cursor tracking |

The top level provides [`stddef.h`](stddef.h),
[`static_assert.h`](static_assert.h) and the edition helpers in
[`features.h`](features.h). The compiler searches `games/<game>/include`
before `games/common`, so callers include a shared header by its path here,
such as `#include "game/inventory_slots.h"`.

Each edition compiles shared source into `out/<edition>/obj/games/common/`.
Each game’s linker script places the objects at that cartridge’s addresses.
