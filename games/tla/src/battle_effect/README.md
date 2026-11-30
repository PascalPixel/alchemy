# Battle Effects (`games/tla/src/battle_effect/`)

This page is a guide to the `games/tla/src/battle_effect/` folder of the Alchemy
project. Spells, weapon unleashes, and summon animations all come to life on the
battlefield from its code.

Each animation runs as a blocking C handler on a shared 128×128 brightness
canvas, deciding no combat math at all. When the strike lands, the handler
signals `btPlaybackStart` so damage numbers and reactions play in sync. For
sequel summons, The Lost Age also adds IWRAM software-rasterized 3D meshes.

Read on for how abilities dispatch into shared variants, how VBlank canvas decay
creates free motion trails, and how the 2D blitters and ARM 3D kernels work,
followed by a file map. For the broader design, see
[Battle & Effects](../../../../docs/tla/battle.md#decoupled-battle-effects-the-playback-queue-and-3d-models).

## Dispatch, variants, and the 128×128 brightness canvas

![Jenna casts Heat Wave at Piers: an additive brightness canvas makes flames glow across the darkened battlefield](https://alchemy.pascalpixel.com/tla/abilities/heat-wave.gif)

`AbilityBattleEffects` in
[`../battle/ability_staging.c`](../battle/ability_staging.c) maps each ability
to an effect ID plus a variant (`0`, `1`, `2`, ...), so tiered lines like Quake,
Earthquake, and Quake Sphere share one handler. The 4 basic elemental summons
run through that same table. The remaining **25 summons** (Ramses through Iris,
including all 13 multi-element summons) dispatch to dedicated handlers via
`btEffectRunSummon`.

Nearly every effect draws 6-bit brightness intensities (`0..63`) onto a 128×128
RAM canvas mapped through a 64-color palette ramp. That lets the same drawing
come out as fire under one ramp and ice under another. Most effects stretch the
canvas 2× horizontally and blend additively so blasts glow like light, while
solid effects like Quake draw 1× opaque so pillars occlude sprites behind them.

## VBlank transfer and automatic trails

![Jenna casts Fire at Felix, Piers, and Sheba: watch each fireball leave a fading tail without drawing any trail sprite](https://alchemy.pascalpixel.com/tla/abilities/fire.gif)

Handlers draw into RAM and wait a tick while `btEffectTransferCanvas` copies to
VRAM during VBlank and applies one post-copy rule:

| Post-copy mode  | Visual result                                              |
| --------------- | ---------------------------------------------------------- |
| Wipe clean      | Only this tick's drawing                                   |
| Decay to `3/4`  | Long fading trail (last tick's fireball, a quarter dimmer) |
| Decay to `1/2`  | Short crisp trail                                          |
| Leave untouched | Persistent buildup across ticks                            |

## Blitters, particles, and effect families

![Sheba casts Bolt at Felix: sparks gather, lightning strikes, and damage text streams while sparks linger](https://alchemy.pascalpixel.com/tla/abilities/bolt.gif)

Assembly blitters stamp graphics with replace, max-brightness, or additive
blending. For example, Ray keeps the brighter pixel so bolts stay uniform, while
stronger variants add every other bolt so crossings flare. Shared round motes
and square flares unpack at 10 sizes from `../graphics/battle_effects/`, and
summon textures live in `../graphics/summon/`
([Graphics assets](../graphics/README.md)).

Many effects reuse the same routines under the hood. Gaia and Rockfall share one
rock wall at different widths, Herbs borrow Ply's sparkles, Djinn share a
**prelude** handler, and one shared **casting impact** handler covers 101 effect
IDs. If you want a compact handler loop to read first, start with
`btEffectRunBolt`.

## IWRAM 3D software-rasterized polygon kernels

New in The Lost Age, `btRenderDrawModelList` projects 3D meshes through the
battle camera using `btRenderTransformVertices`. It then copies ARM rasterizer
kernels (`MODEL_KIND`) into IWRAM to draw rings, columns, coils (Coatlicue),
whirlpools, and pillars (Iris) directly onto the 128×128 canvas:

- **Solid, textured, shaded, and transform kernels (`render_kernels.s`):**
  Flat-shaded faces (replace, max-brightness, additive), affine texture-mapped
  faces (replace, max-brightness, additive, narrow-span), shaded texels that
  discard pixels darkened to `0`, narrow solid spans, and
  `btRenderTransformVertices`.
- **Unused fill kernels (`render_fill_mesh_kernels.s`):** An unused ARM
  counterpart of `btRenderFillMesh`, and textured and shaded max-brightness
  prototypes that nothing reaches.

## File map

| File(s)                                                          | Role                                                                             |
| ---------------------------------------------------------------- | -------------------------------------------------------------------------------- |
| [`battle_effect.c`](battle_effect.c), `battle_effect_internal.h` | Parent translation unit `#include`ing all `battle_effect_*.c` parts in ROM order |
| `battle_effect_*.c`                                              | Per-ability and 25 dedicated summon handlers (`btEffectRunBolt`, etc.)           |
| [`battle_effect_table.c`](battle_effect_table.c)                 | Effect asset and handler dispatch tables                                         |
| `render_kernels.s`, `render_fill_mesh_kernels.s`                 | ARM IWRAM 3D software polygon rasterizer and vertex transform kernels            |
| Assembly blitters, `stubs.s`                                     | 2D canvas blitter fragments and jump-table stubs                                 |
