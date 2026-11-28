# Graphics & Sound

Every visual and audio asset in Golden Sun: The Lost Age lives in an editable
modern format — 3,422 indexed PNGs, `.tsv` metadata tables, MIDI sequences, and
8-bit PCM WAV samples — compiled byte-for-byte into GBA formats during `make`.

## GBA graphics fundamentals

The GBA uses **indexed color**: images store palette indices while hardware
palettes map indices to 15-bit RGB colors (32 levels per channel;
`tools/ags-graphics` rejects non-exact RGB values). Storing colors in palettes
rather than tile pixels lets fades, Psynergy tints, and enemy recolors run
without modifying tile data.

- **Palettes & bit depths:** 256 background colors and 256 sprite colors. `8bpp`
  assets index all 256 entries directly; `4bpp` assets select one of sixteen
  16-color sub-palettes via a 4-bit **palette number** (index `0` is
  transparent).
- **Tiles & sprites:** Pixels pack into 8×8 tiles; hardware sprites (OAM) range
  up to **64×64 pixels**.

### Sprites, monsters, tilesets, backgrounds, and 3D summon textures

![A battle opens on a Wild Wolf; its sprite switches between front and back poses as the camera swings around](https://alchemy.pascalpixel.com/tla/guides/graphics/monster.gif)

![The Lost Age intro valley separated into its background layer and flying bird sprite](https://alchemy.pascalpixel.com/tla/guides/graphics/title-intro-layers-3d.gif)

- **5-direction character strips (`sprite/`):** Vertical strips (e.g.,
  `isaac.png`: 215 × 32×32 poses) paired with `.tsv` animation scripts and enemy
  `battle_*.tsv` tables. Indices step by 5 (S, SE, E, NE, N, mirroring the 3
  west facings) and register in the **716-row** `sprite/sprites.tsv`.
- **Palette-swapped monsters (`monster/`):** **105** `8bpp` strips (64×64
  front/back pairs, 32×32 small enemies, and dual-sprite
  `dragon_left.png`/`dragon_right.png` bosses) reused across 380 enemy entries.
- **Tilesets (`tileset/`):** **126** map tileset folders plus `tileset/palette/`
  holding **72** standalone recolor palettes (14×16 colors each so sub-palettes
  14–15 remain reserved for UI).
- **Battle backgrounds & summons:** **82** 256×120 128-color bitmaps
  (`battle_backgrounds/`, half-palette for credits crossfades) plus
  variable-sized `battle_effects/` and `summon/` artwork including textures
  mapped onto TLA's 3D summon models.

Static assets link directly into their owning module; dynamically loaded assets
live in the 2,048-row resource directory.

## Sound architecture, `700+` tracks, and MusicPlayer2000 (m4a)

All audio routes through `sySoundPlay` (`sound/sound_play.c`), taking a numeric
ID from `include/sounds.h`:

| Range     | Kind                      | Behavior                                                                                      |
| --------- | ------------------------- | --------------------------------------------------------------------------------------------- |
| `0–79`    | **Music** (`MUS_*`)       | Loops continuously (`0` is `MUS_SILENCE`); requesting the active track is a no-op             |
| `80–99`   | **Jingle** (`MUS_*`)      | Plays once while ducking BGM to silence, then fades BGM back in                               |
| `100–699` | **Sound effect** (`SE_*`) | Plays over music and jingles                                                                  |
| `700+`    | **TLA Music** (`MUS_*`)   | 31 additional looping BGM tracks added above the SFX band so shared IDs stay aligned with TBS |

Every `sySoundPlay` call records the ID in a **heard-track bitfield**
(`sySoundFlagSet`) powering the Battle Arena lobby's track selector
(`L + R + Select` unlocks all tracks). Under `sound_play.c` sits Nintendo's
**MusicPlayer2000 (`m4a`)** driver (shared in `games/common/sdk/sound/` plus
five TLA-specific files in `games/tla/src/sdk/sound/`) across **8 players** —
adding **fallback allocation** on `MUSIC_PLAYER_SE_LAST` to borrow any idle SFX
player before cutting off a busy channel — mixed at 31,536 Hz by Camelot's
upgraded **528-sample/frame** IWRAM mixer.

### Rule-based area music, party-/ship-aware battle music, and VBlank ducking

![Felix stays at Daila's inn while the screen closes to black, waits for the inn jingle to finish, and fades town music back in](https://alchemy.pascalpixel.com/tla/guides/sound/inn-fanfare.gif)

- **Area rules (`fdChooseMusic`):** Scans `field/music_rules.s`
  (scene/area/entrance + optional flag; first match wins) before the scene
  overlay loads.
- **Battle rules (`fdEncounterSelectBattleMusic`):** Special bosses match
  `EncounterBattleMusic` (`field/scene_rules.c`); link battles keep lobby music;
  normal fights play `MUS_BATTLE_ON_THE_SEA` while sailing before the ship gains
  wings, or pick the standard battle theme from the front row
  (`MUS_BATTLE_THE_LOST_AGE` with Felix, `MUS_BATTLE_THE_BROKEN_SEAL` with
  Isaac, `MUS_BATTLE_JENNA` with Jenna).
- **VBlank jingle ducking (`sySoundUpdateBGMRamps`):** Jingles drop BGM volume
  to `0` while keeping BGM running silently and ramp volume back up over VBlank
  frames once finished, keeping exact tempo during slowdown.

## Code references

- **[Graphics assets (`games/tla/src/graphics/`)](../../games/tla/src/graphics/README.md)**
  — Complete folder inventory of all 3,422 PNGs and `.tsv` tables plus
  `ags-graphics` build details.
- **[Audio engine & assets (`games/tla/src/sound/`)](../../games/tla/src/sound/README.md)**
  — `sound_play.c`, `sound_test.c`, `sounds.h`, `music_rules.s`,
  `EncounterBattleMusic`, the 528-sample/frame mixer, TLA's `sdk/sound/`
  overrides, and MIDI/WAV sources.
