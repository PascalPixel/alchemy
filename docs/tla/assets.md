# Graphics & Sound

Every picture and sound in Golden Sun: The Lost Age lives in an editable format
— indexed PNGs, `.tsv` metadata tables, MIDI sequences, and 8-bit PCM WAV
samples — and compiles byte-for-byte into GBA hardware formats during `make`.

## GBA graphics fundamentals

![The Lost Age intro fades in: watch the clouds brighten from dark red toward their true colors as hardware palette entries step forward](https://alchemy.pascalpixel.com/tla/guides/graphics/title-fade.gif)

The GBA uses **indexed color**: images store palette indices while hardware
palettes map indices to 15-bit RGB colors (32 levels per channel;
`tools/ags-graphics` rejects non-exact RGB values). Storing colors in palettes
rather than tile pixels lets fades, Psynergy tints, and enemy recolors run
without rewriting tile data.

- **Palettes & bit depths:** 256 background colors and 256 sprite colors. `8bpp`
  assets index all 256 entries directly; `4bpp` assets select one of sixteen
  16-color sub-palettes via a 4-bit **palette number** (index `0` is
  transparent).
- **Tiles & sprites:** Pixels pack into 8×8 tiles; hardware sprites (OAM) range
  up to **64×64 pixels**.

### Character sprites and 5-direction animations

Character sheets (`sprite/`) are vertical PNG strips (for example, `isaac.png`
holds 215 pictures of 32×32) paired with tab-separated `.tsv` animation scripts
— here is `sprite/isaac.tsv` animation 2 (walk):

```tsv
2	picture	55	7
2	picture	30	7
2	picture	35	7
2	picture	40	7
2	picture	45	7
2	picture	50	7
2	loop
```

Picture indices step in fives (S, SE, E, NE, N, horizontally mirrored for the 3
west facings) so one animation works facing any direction. Monsters reuse the
same sprite concept with front/back pose pairs for the orbiting battle camera,
sharing 105 `8bpp` strips across 380 enemies through palette swaps.

### Tilesets, battle backgrounds, and 3D summon textures

![The Lost Age intro valley pulled apart into its background layer and flying bird sprite before closing back together](https://alchemy.pascalpixel.com/tla/guides/graphics/title-intro-layers-3d.gif)

- **Tilesets (`tileset/`):** Maps borrow palettes (14×16 colors so sub-palettes
  14–15 remain reserved for UI) and 512-tile `4bpp` sheets independently, backed
  by standalone recolor palettes in `tileset/palette/`.
- **Battle backgrounds & summons:** 82 raw 256×120 128-color bitmaps
  (`battle_backgrounds/`, half-palette for credits crossfades) plus
  variable-sized `battle_effects/` and `summon/` artwork including textures
  mapped onto TLA's 3D summon models.

Static assets link directly into their owning module; dynamically loaded assets
register in the 2,048-row resource directory.

## Sound architecture, `700+` tracks, and MusicPlayer2000 (m4a)

![Felix scoops under a puddle in Daila: watch the Psy Crystal rise as the treasure jingle ducks Daila's music](https://alchemy.pascalpixel.com/tla/guides/field/scoop.gif)

All audio routes through `sySoundPlay` (`sound/sound_play.c`), taking a numeric
ID from `include/sounds.h`:

| Range     | Kind                      | Behavior                                                                                      |
| --------- | ------------------------- | --------------------------------------------------------------------------------------------- |
| `0–79`    | **Music** (`MUS_*`)       | Loops continuously (`0` is `MUS_SILENCE`); requesting the active track is a no-op             |
| `80–99`   | **Jingle** (`MUS_*`)      | Plays once while ducking BGM to silence, then fades BGM back in                               |
| `100–699` | **Sound effect** (`SE_*`) | Plays over music and jingles                                                                  |
| `700+`    | **TLA Music** (`MUS_*`)   | 31 additional looping BGM tracks added above the SFX band so shared IDs stay aligned with TBS |

Every `sySoundPlay` call marks the ID in a **heard-track bitfield**
(`sySoundFlagSet`) powering the Battle Arena lobby's track selector
(`L + R + Select` unlocks all tracks). Under `sound_play.c` sits Nintendo's
**MusicPlayer2000 (`m4a`)** driver (shared in `games/common/sdk/sound/` plus
five TLA-specific files in `games/tla/src/sdk/sound/`) across **8 players** (1
BGM, 1 jingle, 6 SFX). For sounds assigned to `MUSIC_PLAYER_SE_LAST`, TLA looks
back across **3 prior SFX players (4 total)** for an idle slot before cutting
off the previous sound. Audio mixes at 31,536 Hz in Camelot's upgraded
**528-sample/frame** IWRAM mixer (kept in `system/mixer_render.s` so it shares
the system library's `r4`-scratch ABI).

### Rule-based area music, party-/ship-aware battle music, and VBlank ducking

![Felix stays at Daila's inn: watch how long the screen stays black — it is waiting for the inn fanfare to finish before town music swells back in](https://alchemy.pascalpixel.com/tla/guides/sound/inn-fanfare.gif)

- **Area rules (`fdChooseMusic`):** Scans `field/music_rules.s`
  (scene/area/entrance + optional flag; first match wins) before the scene
  overlay loads (Daila has 2 rules; the World Map has 6, two gated by story
  flags).
- **Battle rules (`fdEncounterSelectBattleMusic`):** Special bosses match
  `EncounterBattleMusic` (`field/scene_rules.c`); link battles keep lobby music;
  normal fights play `MUS_BATTLE_ON_THE_SEA` while sailing before the ship gains
  wings, or pick the standard battle theme from the front row
  (`MUS_BATTLE_THE_LOST_AGE` with Felix, `MUS_BATTLE_THE_BROKEN_SEAL` with
  Isaac, `MUS_BATTLE_JENNA` with Jenna).
- **VBlank jingle ducking (`sySoundUpdateBGMRamps`):** A jingle drops BGM volume
  to `0` while letting music play on unheard, then swells volume back up over
  VBlank frames once finished — moving on as if the band had played through the
  night and keeping exact tempo during slowdown.

## Code references

- **[Graphics assets (`games/tla/src/graphics/`)](../../games/tla/src/graphics/README.md)**
  — Folder inventory of all ~3,400 PNGs and `.tsv` tables, monster strips, and
  `ags-graphics` build details.
- **[Audio engine & assets (`games/tla/src/sound/`)](../../games/tla/src/sound/README.md)**
  — `sound_play.c`, `sound_test.c`, `sounds.h`, `music_rules.s`,
  `EncounterBattleMusic`, the 528-sample/frame mixer, TLA's `sdk/sound/`
  overrides, and MIDI/WAV sources.
