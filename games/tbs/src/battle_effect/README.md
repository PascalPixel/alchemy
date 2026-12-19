# Battle Effects (`games/tbs/src/battle_effect/`)

This page is a guide to the `games/tbs/src/battle_effect/` folder of the Alchemy
project, where every weapon slash, Psynergy blast, Djinni prelude, and summon
animation in Golden Sun: The Broken Seal lives as a self-contained visual
effect.

Each animation is a blocking C handler that paints onto a 128×128 brightness
canvas. None of these handlers decide combat math, damage numbers, or hit
checks. They draw the animation on screen and call `btPlaybackStart` at the
exact impact tick so that the battle engine can resolve the hit.

When a party member casts Fire, calls down Bolt, or unleashes a sword in battle,
the code in this folder lights the darkened arena. The sections below cover
ability dispatch, palette ramps, glowing trails, assembly blitters, unused
effects, and the file map. How effects stay decoupled from combat rules is
described in
[Battle & Effects](../../../../docs/tbs/battle.md#decoupled-battle-effects-and-the-playback-queue).

## Dispatch, variants, and the 128×128 brightness canvas

![Garet casts Heat Wave at Mia: an additive brightness canvas makes fire glow across the darkened battlefield](https://alchemy.pascalpixel.com/abilities/heat-wave.gif)

`battle_effect_table.c` maps every ability to an `(effectId, variant)` pair, so
tiered spells such as Quake, Earthquake, and Quake Sphere share one handler at
variants `0`, `1`, and `2`. Families reuse art widely: Herbs borrow Ply's
sparkles, Gaia and Rockfall share one rock-wall handler, and
`effects/casting_impact.c` drives 8 Djinn plus many weapon unleashes.

Nearly every effect draws 6-bit brightness values (`0..63`) onto a **128×128
software canvas**, then maps those values through an effect-supplied 64-colour
palette ramp. The same drawing routine therefore appears as fire under one ramp
and as ice under another. Most spells stretch the canvas 2× horizontally and
blend additively so blasts glow like light, while solid effects such as Quake
display 1× opaque so pillars hide sprites behind them.

## VBlank transfer and glowing trails

![Garet casts Fire at Isaac, Mia, and Ivan: watch each fireball leave a fading tail without drawing any trail sprite](https://alchemy.pascalpixel.com/abilities/fire.gif)

Handlers draw onto a RAM copy of the canvas and wait a tick via `slSynch(1)`. At
VBlank, a transfer event copies the canvas to VRAM and immediately applies one
of four post-copy decay modes to RAM. This is how Fire's fireballs leave glowing
tails that no code draws explicitly: **the tail is last tick's fireball, a
quarter dimmer.**

| Post-transfer mode    | Visual result                                     |
| --------------------- | ------------------------------------------------- |
| Clear to `0`          | Only this tick's drawing (no trail)               |
| Scale pixels to `3/4` | Long glowing trails (e.g., Fire's fireball tails) |
| Scale pixels to `1/2` | Short motion trails                               |
| Leave untouched       | Cumulative buildup across ticks                   |

## Blitters, motes, hardware windows, and unused handlers

![Ivan casts Bolt at Isaac: purple sparks gather, lightning strikes, and damage text starts while sparks linger](https://alchemy.pascalpixel.com/abilities/bolt.gif)

- **Assembly blitters (`blitter_*`):** Stamp sprites onto the canvas with
  replace, additive, or max-brightness blending. Ray keeps max brightness so
  crossing bolts stay uniform, while stronger variants switch to additive so
  crossings flare.
- **Motes and particles:** Round motes and square flares unpack from
  `../graphics/battle_effects/` ([Graphics assets](../graphics/README.md)) at 10
  sizes so particles shrink smoothly as they die.
- **Viewport framing and HBlank lines:** Effects use GBA display windows (`WIN0`
  and `WIN1`) to frame the viewport while darkening the backdrop. They also
  register temporary HBlank DMA events for per-scanline effects such as Ice's
  slanted shard band, Heartrender's wave, and Meteor's sky gradient. Every
  handler unregisters its events before freeing heap memory.
- **Starting point and unused handlers:**
  [`effects/bolt.c`](effects/bolt.c) contains a short handler loop.
  `btEffectRunUnusedSevereBlowLeap` (`effects/thrash.c`) goes unused in
  TBS and becomes Severe Blow in _The Lost Age_.
  `btEffectRunUnusedTriangleStrike` (`effects/bind.c`) is unused in both
  games
  ([How The Lost Age Evolved from The Broken Seal](../../../../docs/tla/sequel.md)).

## File map

| File(s)                                          | Role                                                                             |
| ------------------------------------------------ | -------------------------------------------------------------------------------- |
| `battle_effect_internal.h`                       | Shared drawing and timing helpers for effect handlers                              |
| `effect_canvas.h`, `effect_modes.h`              | Canvas operations and effect variants                                              |
| `effect_pictures.h`                              | Pictures used by several effects                                                   |
| `effect_projection.h`                            | Projection helpers for placing effects on the battlefield                          |
| `effects/*.c`                                    | Per-ability and summon visual handlers (named for their primary ability)          |
| [`battle_effect_table.c`](battle_effect_table.c) | Ability-to-`(effectId, variant)` dispatch and asset lookup tables                |
| `blitter_*.s`, `stubs.s`                         | Assembly canvas blitters and jump-table stubs                                    |
