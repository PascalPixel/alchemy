# Battle effects

This folder implements every visual animation played during The Broken Seal's
battles — weapon slashes, Psynergy blasts, Djinni preludes, and all 16
single-element summons. Each effect is a blocking C handler
(`battle_effect_*.c`) that loops on `sySynch(1)` drawing onto a 128×128
brightness canvas and calls `btPlaybackStart` at the impact tick so
[Battles](../battle/README.md#how-outcomes-reach-the-screen) can play damage
reactions concurrently.

## Ability variants and the 128×128 brightness canvas

![Isaac casts Quake Sphere at Garet, Ivan, and Mia: variant 2 of the shared Quake effect](https://alchemy.pascalpixel.com/abilities/quake-sphere.gif)

![Garet casts Heat Wave at Mia: an additive brightness canvas makes fire glow over the darkened battlefield](https://alchemy.pascalpixel.com/abilities/heat-wave.gif)

Every ability maps to an `(effectId, variant)` pair (`battle_effect_table.c`),
so tiered spells like Quake, Earthquake, and Quake Sphere share one handler at
variants `0`, `1`, and `2`.

Nearly every effect draws onto a **128×128 software canvas** laid over the
battlefield (typically stretched 2× horizontally and hardware alpha-blended
additively so fire and lightning glow; opaque effects like Quake display at 1×
without blending). Each pixel stores a **6-bit brightness (`0..63`)** indexed
through a 64-color palette ramp supplied by the effect — turning identical spark
routines into fire or ice purely by swapping ramps.

## VBlank canvas transfer and trail decay

![Garet casts Fire at Isaac, Mia, and Ivan: fireballs streak across the screen with fading glowing tails](https://alchemy.pascalpixel.com/abilities/fire.gif)

Handlers draw onto a RAM canvas copy and call `sySynch(1)`. A VBlank transfer
event copies the canvas to VRAM and immediately applies one of four
post-transfer modes to the RAM copy:

| Post-transfer mode    | Visual result                                     |
| --------------------- | ------------------------------------------------- |
| Clear to `0`          | Only this tick's drawing (no trail)               |
| Scale pixels to `3/4` | Long glowing trails (e.g., Fire's fireball tails) |
| Scale pixels to `1/2` | Short motion trails                               |
| Leave untouched       | Cumulative buildup across ticks                   |

## Blitters, particles, hardware windows, and HBlank effects

![Ivan casts Bolt at Isaac: purple sparks gather, lightning strikes, and damage text starts while sparks linger](https://alchemy.pascalpixel.com/abilities/bolt.gif)

- **Assembly blitters (`blitter_*`):** Copy small pictures onto the canvas with
  replace, additive, or max-brightness blending (Ray keeps max brightness so
  crossing bolts don't blow out; stronger variants switch to additive so
  crossings flare).
- **Motes and particles:** Shared round
  [motes](../../../../docs/tbs/glossary.md#battle-effect-and-mote) and square
  flares are unpacked from
  [`../graphics/battle_effects/`](../graphics/README.md) at 10 sizes so
  particles shrink smoothly by stepping down sizes.
- **Hardware framing & HBlank lines:** Effects use GBA display windows
  (`WIN0`/`WIN1`) to frame the battle viewport while darkening the backdrop, and
  register temporary HBlank DMA events for per-scanline effects (Ice's slanted
  shard band, Heartrender's horizontal wave, Meteor's blue sky gradient). Every
  handler unregisters its events before freeing heap memory.
- **Shared families & unused handlers:** Start with
  [`battle_effect_bolt.c`](battle_effect_bolt.c) for a short handler.
  **Preludes** animate Djinni entrances; **casting impacts**
  (`battle_effect_casting_impact.c`) drive 8 Djinn and many weapon unleashes.
  `btEffectRunUnusedSevereBlowLeap` (`battle_effect_thrash.c`) goes unused in
  TBS and becomes Severe Blow in _The Lost Age_;
  `btEffectRunUnusedTriangleStrike` (`battle_effect_bind.c`) is unused in both
  games ([How the two games relate](../../../../docs/tla/sequel.md)).
- **Layout:** [`battle_effect.c`](battle_effect.c) includes all
  `battle_effect_*.c` parts in ROM order beside `battle_effect_table.c`,
  `blitter_*`, and `stubs.s`.
