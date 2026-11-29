# Battle Effects (`games/tla/src/battle_effect/`)

Every combat spectacle in The Lost Age — sword streaks, tiered Psynergy, Djinni
preludes, 29 summons, and IWRAM software-rasterized 3D meshes — runs here as a
self-contained visual handler that decides no damage and simply signals the
battle engine when the blow lands. For the conceptual architecture, see
[Battle & Effects](../../../../docs/tla/battle.md#decoupled-battle-effects-the-playback-queue-and-3d-models).

## Dispatch, variants, and 29 summons

![Felix casts Quake Sphere at Jenna, Sheba, and Piers as rock pillars erupt beneath them](https://alchemy.pascalpixel.com/tla/abilities/quake-sphere.gif)

`AbilityBattleEffects` in
[`../battle/ability_staging.c`](../battle/ability_staging.c) maps each ability
to an effect ID plus a variant (`0`, `1`, `2`, ...) so tiered lines like Quake,
Earthquake, and Quake Sphere share one handler with scaled timings and counts.
The 4 basic elemental summons run through the table; the remaining **25
summons** (Ramses through Iris, including all 13 multi-element summons from
Zagan to Iris) dispatch to dedicated handlers through `btEffectRunSummon`.

## The 128×128 brightness canvas

![Jenna casts Heat Wave at Piers: an additive brightness canvas makes flames glow across the darkened battlefield](https://alchemy.pascalpixel.com/tla/abilities/heat-wave.gif)

Nearly every effect draws 6-bit brightness intensities (`0..63`) — not direct
RGB colors — onto a 128×128 RAM canvas mapped through a 64-color palette ramp.
The same drawing comes out as fire under one ramp and ice under another. Most
effects stretch the canvas 2× horizontally and blend it additively so blasts
glow like light, while solid effects like Quake draw 1× opaque so pillars
occlude sprites behind them.

## VBlank transfer and automatic trails

![Jenna casts Fire at Felix, Piers, and Sheba: fireballs rise, hang, and stream into the targets with fading tails](https://alchemy.pascalpixel.com/tla/abilities/fire.gif)

Handlers never write VRAM directly: they draw into RAM and wait a tick while
`btEffectTransferCanvas` copies to VRAM during VBlank and applies one post-copy
rule:

| Post-copy mode  | Visual result                                              |
| --------------- | ---------------------------------------------------------- |
| Wipe clean      | Only this tick's drawing                                   |
| Decay to `3/4`  | Long fading trail (last tick's fireball, a quarter dimmer) |
| Decay to `1/2`  | Short crisp trail                                          |
| Leave untouched | Persistent buildup across ticks                            |

## Blitters, particles, and effect families

![Sheba casts Bolt at Felix: sparks gather, lightning strikes, and damage text streams while sparks linger](https://alchemy.pascalpixel.com/tla/abilities/bolt.gif)

Assembly blitters stamp graphics with replace, max-brightness, or additive
blending (Ray keeps the brighter pixel so bolts stay uniform, while stronger
variants add every other bolt so crossings flare). Shared round motes and square
flares unpack at 10 sizes from
[`../graphics/battle_effects/`](../graphics/README.md) (and summon textures from
`../graphics/summon/`). Effect families reuse code aggressively: Gaia and
Rockfall share one rock wall at different widths, Herbs borrow Ply's sparkles,
Djinn share a **prelude** handler, and one shared **casting impact** handler
covers 101 effect IDs. Start with `btEffectRunBolt` for a compact handler loop.

## IWRAM 3D software-rasterized polygon kernels

New in The Lost Age, `btRenderDrawModelList` projects 3D meshes
(`btRenderTransformVertices`) through the battle camera and copies ARM
rasterizer kernels (`MODEL_KIND`) into IWRAM to draw rings, columns, coils
(Coatlicue), whirlpools, and pillars (Iris) directly onto the 128×128 canvas:

- **Solid (`render_solid_kernels.s`):** Flat-shaded faces (replace,
  max-brightness, additive).
- **Textured (`render_textured_*kernel.s`):** Affine texture-mapped faces
  (replace, max-brightness, additive, narrow-span).
- **Shaded (`render_shaded_*.s`):** Adds a per-model shade value to each texel
  and discards pixels darkened to `0`.
- **Transforms & unused kernel:** `render_solid_narrow_and_transform_kernels.s`
  holds narrow solid spans and `btRenderTransformVertices`;
  `render_fill_mesh_kernels.s` is an unused ARM build of `btRenderFillMesh`.

## File map

[`battle_effect.c`](battle_effect.c) (`battle_effect_internal.h`) `#include`s
all `battle_effect_*.c` handlers in ROM order, paired with
[`effect_table.c`](effect_table.c), assembly blitters, `render_*.s` kernels, and
`stubs.s`.
