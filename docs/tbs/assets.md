# Graphics & Sound

Every visual and audio asset in Golden Sun: The Broken Seal is stored in an
editable modern format — indexed PNGs, `.tsv` metadata tables, MIDI sequences,
and 8-bit PCM WAV samples — and compiled byte-for-byte into GBA hardware formats
during `make`.

## GBA graphics fundamentals

![The title intro fades in from dark red to full color by stepping hardware palette entries](https://alchemy.pascalpixel.com/guides/graphics/title-fade.gif)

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

### Sprites, monsters, tilesets, and battle backgrounds

![A battle opens on a Skeleton; its sprite swaps between front and back poses as the camera swings around](https://alchemy.pascalpixel.com/guides/graphics/monster.gif)

![The title intro separated into its cloud, mountain, and sun background layers](https://alchemy.pascalpixel.com/guides/graphics/title-intro-layers-3d.gif)

- **5-direction character strips (`sprite/`):** Characters are vertical PNG
  strips (e.g., `isaac.png`: 210 × 32×32 pictures) paired with `.tsv` animation
  scripts. Indices step by 5 because each pose draws 5 directions (S, SE, E, NE,
  N) and horizontally mirrors the 3 west facings. All drawable figures register
  in the 512-row `sprite/sprites.tsv`.
- **Palette-swapped monsters (`monster/`):** 54 `8bpp` strips (typically 12 ×
  64×64 pictures = 6 poses drawn front and back for the orbiting camera) are
  recolored across 165+ enemies; giant bosses like Fusion Dragon split across
  two side-by-side 64×64 sprites.
- **Tilesets (`tileset/`):** 69 tileset folders plus `palette/` supply
  14×16-color palettes (leaving sub-palettes 14–15 for UI windows) and 512-tile
  `4bpp` sheets, mixed and recolored independently across maps.
- **128-color battle backgrounds (`battle_backgrounds/`):** 34 raw 256×120
  bitmaps restricted to 128 colors so two backdrops can share VRAM during
  credits crossfades.

Static assets link directly into their owning module; dynamically loaded assets
live in the 1,000-row resource directory.

## Sound architecture and MusicPlayer2000 (m4a)

![Isaac opens a chest in Sol Sanctum, playing the treasure jingle over the background music](https://alchemy.pascalpixel.com/guides/front/chest.gif)

All audio routes through a single entry point, `sySoundPlay` (`sound/sound.c`).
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
mixed by Camelot's custom **352-sample/frame** IWRAM mixer.

### Rule-based music selection and VBlank jingle ducking

![Isaac stays at an inn: the screen closes to black, waits for the inn jingle to finish, and opens as town music fades back in](https://alchemy.pascalpixel.com/guides/sound/inn-fanfare.gif)

- **Area & boss music rules:** Before a scene overlay loads, `gmMainRoutineRun`
  scans `field/music_rules.s` (matching scene/area + optional flag; first match
  wins) so Vale's five story themes are inherited automatically by every house
  in Vale. Special boss tracks live in `field/battle_music.c`.
- **VBlank jingle ducking:** Playing a jingle sets the BGM volume target to `0`
  while keeping BGM running silently. Every VBlank (~60 Hz), volume steps toward
  its target; when the jingle finishes, BGM fades back in over ~1 second.
  Because audio runs on VBlank frames rather than game ticks, music holds exact
  tempo during slowdown.

## Code references

- **[Graphics assets (`games/tbs/src/graphics/`)](../../games/tbs/src/graphics/README.md)**
  — Complete folder inventory of all 2,103 PNGs and `.tsv` tables plus
  `ags-graphics` build details.
- **[Audio engine & assets (`games/tbs/src/sound/`)](../../games/tbs/src/sound/README.md)**
  — `sound.c`, `sounds.h`, `music_rules.s`, `battle_music.c`, the
  352-sample/frame IWRAM mixer, shared m4a SDK, and MIDI/WAV sources.
