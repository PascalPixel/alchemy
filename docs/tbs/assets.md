# Graphics & Sound

Every picture and sound in Golden Sun: The Broken Seal lives in an editable
format — indexed PNGs, `.tsv` metadata tables, MIDI sequences, and 8-bit PCM WAV
samples — and compiles byte-for-byte into GBA hardware formats during `make`.

## GBA graphics fundamentals

![The title intro fades in: watch every color of the sky, mountain, and sun brighten from dark red as hardware palette entries step toward their targets](https://alchemy.pascalpixel.com/guides/graphics/title-fade.gif)

The GBA uses **indexed color**: images store palette indices while separate
hardware palettes map indices to 15-bit RGB colors (32 levels per channel;
`tools/ags-graphics` rejects non-exact RGB values). Because colors live in
palettes rather than tile pixels, fades, Psynergy tints, and enemy recolors
never rewrite tile data.

- **Palettes & bit depths:** 256 background colors and 256 sprite colors. `8bpp`
  assets index all 256 entries directly; `4bpp` assets select one of sixteen
  16-color sub-palettes via a 4-bit **palette number** (index `0` is
  transparent).
- **Tiles & sprites:** Pixels pack into 8×8 tiles; hardware sprites (OAM) range
  up to **64×64 pixels**.

### Character sprites and 5-direction animations

Character sheets (`sprite/`) are vertical PNG strips (for example, `isaac.png`
holds 210 pictures of 32×32) paired with tab-separated `.tsv` animation scripts
— here is Isaac's walk (animation 2 in `sprite/isaac.tsv`):

```tsv
2	picture	55	6
2	picture	30	6
2	picture	35	6
2	picture	40	6
2	picture	45	6
2	picture	50	6
2	loop
```

Picture indices step in fives because each pose is drawn in 5 directions (S, SE,
E, NE, N) and horizontally mirrored for the 3 west facings, so one script works
facing any way. Monsters reuse the same sprite idea with front/back pose pairs
for the orbiting battle camera, sharing 54 `8bpp` strips across 165 enemies
through palette swaps.

### Tilesets and 128-color battle backgrounds

![The title intro pulled apart into its cloud, mountain, and sun background layers before closing back into the frame players see](https://alchemy.pascalpixel.com/guides/graphics/title-intro-layers-3d.gif)

- **Tilesets (`tileset/`):** Maps borrow palettes (14×16-color sets, leaving
  sub-palettes 14–15 for UI windows) and 512-tile `4bpp` sheets independently,
  so Mercury Lighthouse's walls appear across four areas under nine palettes.
- **Battle backgrounds (`battle_backgrounds/`):** Raw 256×120 bitmaps capped at
  128 colors so two backdrops can occupy VRAM simultaneously during ending
  credits crossfades.

Static assets link directly into their owning module; dynamically loaded assets
register in the 1,000-row resource directory.

## Sound architecture and MusicPlayer2000 (m4a)

![Isaac opens a chest in Sol Sanctum: watch the Small Jewel rise as the treasure jingle ducks the background music](https://alchemy.pascalpixel.com/guides/front/chest.gif)

All audio routes through one entry point, `sySoundPlay` (`sound/sound.c`).
Callers pass a numeric ID from `include/sounds.h`, whose range determines how it
plays:

| Range   | Kind                      | Behavior                                                                                                 |
| ------- | ------------------------- | -------------------------------------------------------------------------------------------------------- |
| `0–79`  | **Music** (`MUS_*`)       | Loops continuously; requesting the current track is a no-op so town music carries seamlessly into houses |
| `80–99` | **Jingle** (`MUS_*`)      | Plays once while ducking BGM to silence, then fades BGM back in                                          |
| `100+`  | **Sound effect** (`SE_*`) | Plays over music and jingles                                                                             |

Under `sySoundPlay` sits Nintendo's GBA SDK driver, **MusicPlayer2000 (`m4a`)**,
exposing **8 music players**: 1 for BGM, 1 for jingles, and 6 for sound effects.
Each row of `SongTable` pins a sound to a player — which is why dialogue voice
blips cleanly cut off the previous blip rather than overlapping. Sequences
(`songs/*.mid`) play over pitched 8-bit PCM samples
(`direct_sound_samples/*.pcm8.wav`) and the four legacy Game Boy tone channels,
mixed by Camelot's custom **352-sample/frame** IWRAM mixer (kept in
`system/mixer_render.s` so it shares the system library's `r4`-scratch ABI).

### Rule-based music selection and VBlank jingle ducking

![Isaac stays at an inn: watch how long the screen stays black — it is waiting for the inn fanfare to finish before town music swells back in](https://alchemy.pascalpixel.com/guides/sound/inn-fanfare.gif)

- **Area & boss music rules:** Before a scene overlay loads, `gmMainRoutineRun`
  scans `field/music_rules.s` (matching scene/area + optional flag; first match
  wins) so Vale's five story tracks are inherited automatically by every house
  in Vale. Special boss tracks live in `field/battle_music.c`.
- **VBlank jingle ducking:** A jingle does not stop the background music — it
  drops BGM volume to `0` and lets it play on unheard. Every VBlank (~60 Hz),
  volume steps toward its target; when the jingle finishes, BGM swells back in
  over ~1 second, having moved on as if the band had played through the night.
  Because audio runs on VBlank frames rather than game ticks, music holds exact
  tempo during slowdown.

## Code references

- **[Graphics assets (`games/tbs/src/graphics/`)](../../games/tbs/src/graphics/README.md)**
  — Folder inventory of all ~2,100 PNGs and `.tsv` tables, monster strips, and
  `ags-graphics` build details.
- **[Audio engine & assets (`games/tbs/src/sound/`)](../../games/tbs/src/sound/README.md)**
  — `sound.c`, `sounds.h`, `music_rules.s`, `battle_music.c`, the
  352-sample/frame IWRAM mixer, shared m4a SDK, and MIDI/WAV sources.
