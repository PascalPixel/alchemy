# Battle Effects (`games/tbs/src/battle_effect/`)

Every weapon slash, Psynergy blast, Djinni prelude, and summon in The Broken
Seal is a blocking C handler (`battle_effect_*.c`) looping on `sySynch(1)` while
painting onto a 128×128 brightness canvas, releasing combat damage reactions at
the impact tick via `btPlaybackStart`
([Battle & Effects](../../../../docs/tbs/battle.md#decoupled-battle-effects-and-the-playback-queue)).

## Shared ability variants

![Isaac casts Quake Sphere at Garet, Ivan, and Mia: variant 2 of the shared Quake effect](https://alchemy.pascalpixel.com/abilities/quake-sphere.gif)

`battle_effect_table.c` maps every ability to an `(effectId, variant)` pair, so
tiered spells like Quake / Earthquake / Quake Sphere share one handler at
variants `0`, `1`, and `2`. Families reuse art generously: Herbs borrow Ply's
sparkles, Gaia and Rockfall share one rock-wall handler, and
`battle_effect_casting_impact.c` drives 8 Djinn plus many weapon unleashes.

## The 128×128 additive brightness canvas

![Garet casts Heat Wave at Mia: an additive brightness canvas makes fire glow over the darkened battlefield](https://alchemy.pascalpixel.com/abilities/heat-wave.gif)

Nearly every effect draws onto a **128×128 software canvas** laid over the
battlefield (stretched 2× horizontally and hardware alpha-blended additively so
fire and lightning look like light; opaque spells like Quake display at 1×
without blending). Each pixel stores a **6-bit brightness (`0..63`)** indexed
through a 64-color palette ramp supplied by the effect — so the exact same
drawing routine comes out as fire under one ramp and as ice under another.

## VBlank transfer and glowing trails

![Garet casts Fire at Isaac, Mia, and Ivan: fireballs streak across the screen with fading glowing tails](https://alchemy.pascalpixel.com/abilities/fire.gif)

Handlers draw onto a RAM copy of the canvas and call `sySynch(1)`. At VBlank, a
transfer event copies the canvas to VRAM and immediately applies one of four
decay modes to the RAM copy — which is how Fire's fireballs leave glowing tails
nobody explicitly draws: **the tail is last tick's fireball, a quarter dimmer.**

| Post-transfer mode    | Visual result                                     |
| --------------------- | ------------------------------------------------- |
| Clear to `0`          | Only this tick's drawing (no trail)               |
| Scale pixels to `3/4` | Long glowing trails (e.g., Fire's fireball tails) |
| Scale pixels to `1/2` | Short motion trails                               |
| Leave untouched       | Cumulative buildup across ticks                   |

## Blitters, motes, hardware windows, and layout

![Ivan casts Bolt at Isaac: purple sparks gather, lightning strikes, and damage text starts while sparks linger](https://alchemy.pascalpixel.com/abilities/bolt.gif)

- **Assembly blitters (`blitter_*`):** Blit sprites onto the canvas with
  replace, additive, or max-brightness blending (Ray keeps max brightness so
  crossing bolts do not blow out; stronger variants switch to additive so
  crossings flare).
- **Motes & particles:** Round motes and square flares unpack from
  [`../graphics/battle_effects/`](../graphics/README.md) at 10 sizes so
  particles shrink smoothly by stepping down sizes.
- **Viewport framing & HBlank lines:** Effects use GBA display windows
  (`WIN0`/`WIN1`) to frame the battle viewport while darkening the backdrop, and
  register temporary HBlank DMA events for per-scanline effects (Ice's slanted
  shard band, Heartrender's horizontal wave, Meteor's blue sky gradient). Every
  handler unregisters its events before freeing heap memory.
- **Good starting points & unused handlers:** Read
  [`battle_effect_bolt.c`](battle_effect_bolt.c) for a short handler.
  `btEffectRunUnusedSevereBlowLeap` (`battle_effect_thrash.c`) goes unused in
  TBS and becomes Severe Blow in _The Lost Age_;
  `btEffectRunUnusedTriangleStrike` (`battle_effect_bind.c`) is unused in both
  games
  ([How The Lost Age Evolved from The Broken Seal](../../../../docs/tla/sequel.md)).
- **Layout:** [`battle_effect.c`](battle_effect.c) `#include`s all
  `battle_effect_*.c` parts in ROM order alongside `battle_effect_table.c`,
  `blitter_*`, and `stubs.s`.
