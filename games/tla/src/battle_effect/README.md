# Battle Effects (`games/tla/src/battle_effect/`)

Code reference for The Lost Age's visual combat animations: weapon slashes,
Psynergy, Djinni preludes, 29 summons (16 single-element + 13 multi-element),
assembly blitters, and IWRAM 3D software polygon rasterizers. For the conceptual
architecture, see
[Battle & Effects](../../../../docs/tla/battle.md#decoupled-battle-effects-the-playback-queue-and-3d-models).

## Dispatch, 128×128 brightness canvas, and VBlank decay

![Jenna casts Heat Wave at Piers: an additive brightness canvas makes flames glow across the darkened battlefield](https://alchemy.pascalpixel.com/tla/abilities/heat-wave.gif)

![Sheba casts Bolt at Felix: sparks gather, lightning strikes, and damage text appears while sparks linger](https://alchemy.pascalpixel.com/tla/abilities/bolt.gif)

- **Dispatch (`AbilityBattleEffects` in
  [`../battle/ability_staging.c`](../battle/ability_staging.c)):** Maps each
  ability to an effect ID and variant (`0`, `1`, `2`, ...) so tiered abilities
  share one handler. The 4 basic elemental summons run through the table; the
  other **25 summons** (Ramses through Iris, including all 13 multi-element
  summons) dispatch to dedicated handlers via `btEffectRunSummon`. TLA's shared
  **casting impact** handler covers 101 effect IDs.
- **Brightness canvas & trail decay (`btEffectTransferCanvas`):** Draws 6-bit
  brightness intensities (`0..63`) onto a 128×128 RAM canvas mapped through a
  64-color palette ramp (typically stretched 2× horizontally and alpha-blended
  additively). At VBlank, `btEffectTransferCanvas` copies to VRAM and clears,
  decays to `3/4` (long trails) or `1/2` (short trails), or preserves pixels.
- **Blitters & particles:** Assembly blitters support replace, max-brightness,
  and additive modes; round motes and square flares unpack at 10 sizes from
  [`../graphics/battle_effects/`](../graphics/README.md) (and summon
  art/textures from `../graphics/summon/`).

## IWRAM 3D software-rasterized polygon kernels

New in _The Lost Age_, `btRenderDrawModelList` transforms 3D meshes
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
all `battle_effect_*.c` handlers in ROM order (start with `btEffectRunBolt` for
a short example), paired with [`effect_table.c`](effect_table.c), assembly
blitters, `render_*.s` kernels, and `stubs.s`.
