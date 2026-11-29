# Codebase Map (`games/tbs/src/`)

Everything in The Broken Seal lives under `games/tbs/`: `src/` holds the C
source, assembly, maps, and graphics; `include/` holds shared headers; `text/`
holds every localized line; and `sound/` holds MIDI songs and WAV samples.

## Finding the code for something in the game

**Start from the text.** Every line the game displays has a unique symbol that
leads straight to the code showing it:

1. Search [`../text/en.po`](../text/en.po) for a few words of the line. Its
   `msgctxt` entry gives its symbol, such as `MsgValeYouGuysAreSoLuckyGaret`.
2. Grep `games/tbs/src/` for that symbol — it lands directly in the scene or UI
   file that uses it (for example, [`scene/vale.c`](scene/vale.c)):

   ```c
   { CUE_TALK, ACTOR_GARETS_SISTER, CONDITION_ALWAYS, MSGNO(MsgValeYouGuysAreSoLuckyGaret) },
   ```

That trick works for dialogue, menus, item descriptions, and battle messages
alike. For everything else:

| To find                                                  | Open                                                                                                             |
| -------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------- |
| A town's NPCs, lines, and cutscenes                      | Its overlay in `src/scene/`, e.g. [`scene/vale.c`](scene/vale.c)                                                 |
| The inside of a house                                    | Follow the town's exit row to its rooms map, e.g. `CottageRoomsC`                                                |
| Item, ability, enemy, class, Djinni, or summon stats     | Its row in `src/game/*_table.c`                                                                                  |
| What a town shop sells                                   | [`shop/shop_stock.c`](shop/shop_stock.c)                                                                         |
| How a spell or unleash animates                          | Its `src/battle_effect/battle_effect_*.c` file (opening comment lists its abilities)                             |
| A sprite, monster, tileset, or UI picture                | A PNG under `src/graphics/`                                                                                      |
| A song or sound effect                                   | A MIDI/WAV under [`../sound/`](../sound) and rules in [`field/music_rules.s`](field/music_rules.s)               |
| A map's tiles, heights, or chests                        | `src/map/<place>/` (`grid_*.tsv`, `spots.tsv`)                                                                   |
| Numeric IDs for flags, sounds, scenes, items, or sprites | [`../include/`](../include): `flags.h`, `sounds.h`, `scene_ids.h`, `item_ids.h`, `ability_ids.h`, `sprite_ids.h` |

To read the game in execution order from power-on, start at `syInit` in
[`system/system_start_up.c`](system/system_start_up.c), which hands off to
`gmMainRoutineRun` in [`game/main_routine.c`](game/main_routine.c).

## Directory map

| Folder                                      | Division                                            | Owns                                                                                                                                                         |
| ------------------------------------------- | --------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| [`system/`](system/README.md)               | [Engine & Runtime](../../../docs/tbs/engine.md)     | Boot, `sySynch()`, 20-slot events, heaps, OAM/VRAM, matrices, decompressors, overlays, flash saving, link cable, ROM header, resource directory, IWRAM mixer |
| [`game/`](game/README.md)                   | [RPG Data & Rules](../../../docs/tbs/rpg-data.md)   | `gmMainRoutineRun`, all 7 RPG data tables, `UNIT` stat recalculation, classes, Djinn, levels, 4,096 game flags, rare counters, shared combat math            |
| [`field/`](field/README.md)                 | [World, Scenes & Maps](../../../docs/tbs/world.md)  | `fdModeRun`, 12 field requests, 64 actors & `SC_*` scripts, collision, field Psynergy, World Map, random encounters, Lucky Dice & Lucky Wheels               |
| [`scene/`](scene/README.md)                 | [World, Scenes & Maps](../../../docs/tbs/world.md)  | 93 gameplay scene overlays (`entry.s` 6-stub table), cues, exits, entrances, cutscenes, Title/File Screen/Clear Data passwords, Battle Arena                 |
| [`map/`](map/README.md)                     | [World, Scenes & Maps](../../../docs/tbs/world.md)  | 182 `.tsv` metatile map folders, height shapes, treasure spots, tileset animations, blends                                                                   |
| [`battle/`](battle/README.md)               | [Battle & Effects](../../../docs/tbs/battle.md)     | `btRun`, 380 formations, turn order, two-phase enemy AI, build/stage/resolve actions, playback queue, zoomed backgrounds, spoils, auto-battle, link battles  |
| [`battle_effect/`](battle_effect/README.md) | [Battle & Effects](../../../docs/tbs/battle.md)     | 128×128 brightness canvas, palette ramps, VBlank trail decay, blitters, motes, weapon/Psynergy/Djinni/summon animations                                      |
| [`window/`](window/README.md)               | [Dialogue, Menus & Shops](../../../docs/tbs/ui.md)  | `mnWindowSystemUpdate` (12 JA / 8 intl windows), Huffman decoding, text typing/backends, Pause menu, save UI, shared battle/debug screens                    |
| [`menu/`](menu/README.md)                   | [Dialogue, Menus & Shops](../../../docs/tbs/ui.md)  | Call-stack field menu (Psynergy, Djinn, Item, Status), live-copy Djinn preview, Flint tutorial, `title_intro.c`, `credits.c`                                 |
| [`shop/`](shop/README.md)                   | [Dialogue, Menus & Shops](../../../docs/tbs/ui.md)  | Weapon/armor/item shops (`shop_stock.c`), sanctums, inns, full-pack item picker                                                                              |
| [`graphics/`](graphics/README.md)           | [Graphics & Sound](../../../docs/tbs/assets.md)     | Indexed PNGs and `.tsv` tables (sprites, monsters, tilesets, battle backgrounds, effects, fonts, UI)                                                         |
| [`sound/`](sound/README.md)                 | [Graphics & Sound](../../../docs/tbs/assets.md)     | `sySoundPlay`, BGM volume ramps, post-jingle fade-back, stubs (over `games/common/sdk/sound/` and `games/tbs/sound/`)                                        |
| [`debug/`](debug/README.md)                 | [Debugging & Modding](../../../docs/tbs/modding.md) | 3 debug overlays covering 10 test rooms (`TEST0`–`TEST7`, `GET_ITEM`, `MENU`)                                                                                |

## How the files are cut

- **14 resident modules (`ld_script.ld`):** Always-mapped Thumb code at fixed
  ROM addresses so modules can grow without shifting neighbors. Small modules
  live beside related code (for instance, the title intro and credits are
  standalone modules inside `menu/`). Cross-module calls jump through 8-byte
  `*Stub` thunks (`stubs.s`), except module 0 (`system/`), which resident
  modules call directly.
- **Objects and parts:** Functions stay in ROM order inside each translation
  unit. Very large units (such as `battle/battle.c` at ~13,000 lines,
  `system/system.c`, or `shop/shop.c`) `#include` sibling `*_*.c` parts in ROM
  order so files stay readable while compiling into one matching `.o`.
- **96 compressed overlays:** Each `.c` file in `scene/` or `debug/` links
  `scene/entry.s` (6 stubs) and a build-generated import table
  (`system/overlay/imports.inc`), then packs into the 1,000-row resource
  directory.
- **Headers & C/assembly split:** Every module exports its declarations in
  `include/<folder>/<file>.h`; the entire system library exposes one umbrella
  header, [`../include/system.h`](../include/system.h), mirroring SGL's `sgl.h`.
  Almost all logic is C; `.s` files mostly place assets/tables plus a handful of
  hand-written ARM/IWRAM routines (IRQs, math, mixer, decompressors).
- **Compilers & naming:** Thumb C compiles with Alchemy GCC (`xgcc -O2`, July
  2000 GCC 2.96 snapshot) and `-fcall-used-r4`; ARM C with GCC 2.95.2; Nintendo
  SDK files in [`games/common/sdk/`](../../common/sdk/README.md) with
  `old_agbcc`. Functions take two-letter owner prefixes (`sy`, `gm`, `fd`, `sc`,
  `bt`, `mn`, `db`), types are `UPPER_SNAKE_CASE`, globals are `PascalCase`, and
  locals/fields are `camelCase`
  ([CONTRIBUTING.md](../../../CONTRIBUTING.md#names)).
