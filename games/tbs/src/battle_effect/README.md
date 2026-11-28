# Battle Effects (`games/tbs/src/battle_effect/`)

Code reference for The Broken Seal's visual combat animations — weapon slashes,
Psynergy, Djinni preludes, and all 16 single-element summons. Each handler
(`battle_effect_*.c`) is a blocking C routine calling `sySynch(1)` and releasing
combat reactions with `btPlaybackStart`
([Battle & Effects](../../../../docs/tbs/battle.md#decoupled-battle-effects-and-the-playback-queue)).

## Variants, 128×128 brightness canvas, and VBlank trail decay

![Isaac casts Quake Sphere at Garet, Ivan, and Mia: variant 2 of the shared Quake effect](https://alchemy.pascalpixel.com/abilities/quake-sphere.gif)

![Garet casts Heat Wave at Mia: an additive brightness canvas makes fire glow over the darkened battlefield](https://alchemy.pascalpixel.com/abilities/heat-wave.gif)

![Garet casts Fire at Isaac, Mia, and Ivan: fireballs streak across the screen with fading glowing tails](https://alchemy.pascalpixel.com/abilities/fire.gif)

- **Shared variants (`battle_effect_table.c`):** Abilities map to
  `(effectId, variant)` pairs, so tiered spells like Quake / Earthquake / Quake
  Sphere share one handler at variants `0`, `1`, and `2`.
- **128×128 6-bit brightness canvas:** Most effects render onto a software
  canvas stretched 2× horizontally and hardware alpha-blended additively (opaque
  effects like Quake display at 1×). Each pixel holds a 6-bit brightness
  (`0..63`) mapped through a 64-color palette ramp supplied by the effect.
- **VBlank copy & trail modes:** After each `sySynch(1)`, a VBlank event copies
  the RAM canvas to VRAM and applies one of four decay modes to RAM:

| Post-transfer mode    | Visual result                                     |
| --------------------- | ------------------------------------------------- |
| Clear to `0`          | Only this tick's drawing (no trail)               |
| Scale pixels to `3/4` | Long glowing trails (e.g., Fire's fireball tails) |
| Scale pixels to `1/2` | Short motion trails                               |
| Leave untouched       | Cumulative buildup across ticks                   |

## Blitters, motes, hardware windows, and file map

![Ivan casts Bolt at Isaac: purple sparks gather, lightning strikes, and damage text starts while sparks linger](https://alchemy.pascalpixel.com/abilities/bolt.gif)

- **Assembly blitters (`blitter_*`):** Blit sprites onto the canvas with
  replace, additive, or max-brightness blending (Ray uses max brightness so
  crossing bolts do not blow out; stronger variants switch to additive so
  crossings flare).
- **Motes & particles:** Round motes and square flares unpack from
  [`../graphics/battle_effects/`](../graphics/README.md) at 10 sizes for smooth
  shrinking.
- **Viewport framing & HBlank lines:** Effects use GBA `WIN0`/`WIN1` to frame
  the battle viewport while darkening the backdrop, and register temporary
  HBlank DMA events for per-scanline effects (Ice's slanted shard band,
  Heartrender's horizontal wave, Meteor's blue sky gradient). Every handler
  unregisters its events before freeing heap memory.
- **Good starting points & unused handlers:** Start with
  [`battle_effect_bolt.c`](battle_effect_bolt.c) for a short handler;
  `battle_effect_casting_impact.c` drives 8 Djinn and many unleashes.
  `btEffectRunUnusedSevereBlowLeap` (`battle_effect_thrash.c`) is unused in TBS
  and becomes Severe Blow in _The Lost Age_; `btEffectRunUnusedTriangleStrike`
  (`battle_effect_bind.c`) is unused in both games
  ([How The Lost Age Evolved from The Broken Seal](../../../../docs/tla/sequel.md)).
- **Layout:** [`battle_effect.c`](battle_effect.c) `#include`s all
  `battle_effect_*.c` parts in ROM order alongside `battle_effect_table.c`,
  `blitter_*`, and `stubs.s`.
