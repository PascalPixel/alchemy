# Battle effects

This folder implements every visual animation played during The Lost Age's
battles: weapon slashes, Psynergy, Djinni preludes, **29 summons** (16
single-element + 13 multi-element), assembly blitters, and **IWRAM 3D software
polygon rasterizers**. Each effect is a blocking C handler (`battle_effect_*.c`)
that loops on `sySynch(1)` drawing onto a 128×128 brightness canvas and calls
`btPlaybackStart` at the impact tick so [Battles](../battle/README.md) can play
damage reactions concurrently.

## Ability variants, 29 summons, and the 128×128 brightness canvas

![Jenna casts Heat Wave at Piers: an additive brightness canvas makes flames glow across the darkened battlefield](https://alchemy.pascalpixel.com/tla/abilities/heat-wave.gif)

![Sheba casts Bolt at Felix: sparks gather, lightning strikes, and damage text appears while sparks linger](https://alchemy.pascalpixel.com/tla/abilities/bolt.gif)

- **Dispatch (`AbilityBattleEffects` in
  [`../battle/ability_staging.c`](../battle/ability_staging.c)):** Maps each
  ability to an effect ID and variant (`0`, `1`, `2`, ...) so tiered abilities
  like Quake / Earthquake / Quake Sphere share one handler. The 4 basic
  elemental summons play through the table; the other **25 summons** (Ramses
  through Iris, including all 13 multi-element summons) dispatch to dedicated
  handlers via `btEffectRunSummon`. TLA's shared **casting impact** handler
  covers 101 effect IDs.
- **Brightness canvas & trail decay (`btEffectTransferCanvas`):** Effects draw
  6-bit brightness intensities (`0..63`) onto a 128×128 RAM canvas mapped
  through a 64-color palette ramp (typically stretched 2× horizontally and
  alpha-blended additively). At VBlank, `btEffectTransferCanvas` copies the
  canvas to VRAM and either clears it, decays every pixel to `3/4` (long glowing
  trails like Fire) or `1/2` (short trails), or leaves it untouched.
- **Blitters & particles:** Composable assembly blitters handle replace,
  max-brightness, and additive blending; round
  [motes](../../../../docs/tla/glossary.md#battle-effect-and-mote) and square
  flares are unpacked at 10 sizes from
  [`../graphics/battle_effects/`](../graphics/README.md) (and summon art from
  `../graphics/summon/`).

## 3D software-rasterized models

New in _The Lost Age_, `btRenderDrawModelList` transforms 3D polygon meshes
(`btRenderTransformVertices`) through the battle camera and copies ARM
rasterizer kernels (`MODEL_KIND`) into fast IWRAM to draw rings, columns, coils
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
all `battle_effect_*.c` handlers in ROM order (each named for its first ability
— start with `btEffectRunBolt` for a short example), paired with
[`effect_table.c`](effect_table.c), assembly blitters, `render_*.s` kernels, and
`stubs.s`.
