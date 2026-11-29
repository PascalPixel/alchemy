# Codebase Map (`games/tla/src/`)

Everything in The Lost Age lives under `games/tla/`: `src/` holds the C source,
assembly, maps, and graphics; `include/` holds shared headers; `text/` holds
every localized line; and `sound/` holds MIDI songs and WAV samples.

## Finding the code for something in the game

**Start from the text.** Every line the game displays has a unique symbol that
leads straight to the code showing it:

1. Search [`../text/en.po`](../text/en.po) for a few words of the line. Its
   `msgctxt` entry gives its symbol, such as `MsgFieldISawABrightLightIn`.
2. Grep `games/tla/src/` for that symbol — it lands directly in the scene or UI
   file that uses it (for example, [`scene/daila.c`](scene/daila.c)):

   ```c
   {CUE_TALK, ACTOR_MAN_WHO_SAW_A_LIGHT, CONDITION_ALWAYS, MSGNO(MsgFieldISawABrightLightIn)},
   ```

That trick works for dialogue, menus, item descriptions, and battle messages
alike. For everything else:

| To find                                                  | Open                                                                                                                                              |
| -------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------- |
| A town's NPCs, lines, and cutscenes                      | Its overlay in `src/scene/`, e.g. [`scene/daila.c`](scene/daila.c)                                                                                |
| The inside of a house                                    | Follow the town's exit row to its rooms map, e.g. [`scene/champa_rooms.c`](scene/champa_rooms.c)                                                  |
| Item, ability, enemy, class, Djinni, or summon stats     | Its row in `src/game/*_table.c`                                                                                                                   |
| Shop inventories & Sunshine's Forge recipes              | [`shop/shop_tables.c`](shop/shop_tables.c)                                                                                                        |
| How a spell, unleash, or 3D summon animates              | Its `src/battle_effect/battle_effect_*.c` file (or `render_*.s` for 3D kernels)                                                                   |
| A sprite, monster, tileset, or UI picture                | A PNG under `src/graphics/`                                                                                                                       |
| A song, SFX, or music rule                               | [`../sound/`](../sound), [`field/music_rules.s`](field/music_rules.s), and `EncounterBattleMusic` in [`field/scene_rules.c`](field/scene_rules.c) |
| A map's tiles, terrain flags, heights, or items          | `src/map/<place>/` (`grid_*.tsv`, `shape_grid.tsv`, `points.tsv`)                                                                                 |
| Numeric IDs for flags, sounds, scenes, items, or sprites | [`../include/`](../include): `flags.h`, `sounds.h`, `scene_ids.h`, `item_ids.h`, `ability_ids.h`, `sprite_ids.h`                                  |

To read the game in execution order from power-on, start at `syInit` in
[`system/system_start_up.c`](system/system_start_up.c), which hands off to
`gmMainRoutineRun` in [`game/main_routine.c`](game/main_routine.c).

## Directory map

| Folder                                      | Division                                            | Owns                                                                                                                                                                                                                    |
| ------------------------------------------- | --------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [`system/`](system/README.md)               | [Engine & Runtime](../../../docs/tla/engine.md)     | Boot, caller-stack `sySynch()`, 24-slot swapped-pass events, `RamHeapSlots`, `system_flags.c`, OAM/VRAM, matrices, overlays, 12 KB flash saving, link cable, 2,048-row resource directory, 528-sample/frame IWRAM mixer |
| [`game/`](game/README.md)                   | [RPG Data & Rules](../../../docs/tla/rpg-data.md)   | `gmMainRoutineRun`, expanded RPG data tables (516 items, 734 abilities, 380 enemies, 244 classes, 72 named Djinn, 29 summons), `UNIT` recalculation, 8-member party, rare counters, shared combat math                  |
| [`field/`](field/README.md)                 | [World, Scenes & Maps](../../../docs/tla/world.md)  | `fdModeRun` (step/push before battle), carrier-rider physics, movement-mode scripts, 12 new field Psynergies, World Map & Lemurian Ship, encounters, Lucky Dice, Lucky Wheels & Super Lucky Dice                        |
| [`scene/`](scene/README.md)                 | [World, Scenes & Maps](../../../docs/tla/world.md)  | 109 gameplay scene overlays (`entry.s` 7-stub table adding `scPrepareMap`), cues, `EXIT_FLAG_NONE` exits, cutscenes, Clear Data transfer, Battle Arena                                                                  |
| [`map/`](map/README.md)                     | [World, Scenes & Maps](../../../docs/tla/world.md)  | 301 `.tsv` metatile map folders (4 grids per map), height shapes, anchor points, tileset animations, blends                                                                                                             |
| [`battle/`](battle/README.md)               | [Battle & Effects](../../../docs/tla/battle.md)     | `btRun`, 660 formations, 8-member Switch & reserve swap-in, two-phase & multi-action enemy AI, build/stage/resolve actions, playback queue, zoomed backgrounds, spoils, per-action link battles                         |
| [`battle_effect/`](battle_effect/README.md) | [Battle & Effects](../../../docs/tla/battle.md)     | 128×128 brightness canvas, palette ramps, VBlank trail decay, blitters, motes, 29 summons, and IWRAM 3D software-rasterized polygon models                                                                              |
| [`window/`](window/README.md)               | [Dialogue, Menus & Shops](../../../docs/tla/ui.md)  | `mnWindowSystemUpdate` & `mnWindowSystemUpdateBattle` (12 windows in all editions), context-Huffman decoding, text typing/backends, Pause menu & save-lock flags, shared battle/debug screens                           |
| [`menu/`](menu/README.md)                   | [Dialogue, Menus & Shops](../../../docs/tla/ui.md)  | Paginated 8-member field menu + QoL shortcuts, live-copy Djinn preview, Echo tutorial, `title_intro.c`, `credits.c` (prologue crawl & ending scroll)                                                                    |
| [`shop/`](shop/README.md)                   | [Dialogue, Menus & Shops](../../../docs/tla/ui.md)  | Shops & General Stores (`shop_tables.c`), sanctums, inns, Sunshine's Forge (`shop_forge.c`), item picker (reused by Naribwe's fortune teller)                                                                           |
| [`graphics/`](graphics/README.md)           | [Graphics & Sound](../../../docs/tla/assets.md)     | Indexed PNGs and `.tsv` tables (sprites, monsters, tilesets, standalone palettes, battle backgrounds, summon textures, fonts, UI)                                                                                       |
| [`sound/`](sound/README.md)                 | [Graphics & Sound](../../../docs/tla/assets.md)     | `sySoundPlay` (`700+` BGM, heard-track bitfield, 4-player SFX fallback), BGM ramps, debug sound test, plus TLA driver overrides in [`sdk/sound/`](sdk/sound)                                                            |
| [`debug/`](debug/README.md)                 | [Debugging & Modding](../../../docs/tla/modding.md) | 5 debug overlays covering 12 test rooms (`TEST0`–`TEST7`, `level.c`, `shop_test.c`, `psynergy_test.c`, `psynergy_test_2.c`)                                                                                             |

## How the files are cut

- **15 resident modules (`ld_script.ld`):** Always-mapped Thumb code across the
  16 MB ROM (adding Super Lucky Dice; four modules — `game`, `field_mode`,
  `menu`, `shop` — shift base addresses slightly per language edition).
  Cross-module calls jump through 8-byte `*Stub` thunks (`stubs.s`), except
  module 0 (`system/`), which resident modules call directly.
- **Objects and parts:** Large translation units (`battle/battle.c`,
  `battle_effect/battle_effect.c`, `shop/shop.c`) `#include` sibling `*_*.c`
  parts in ROM order so each compiles into one matching `.o`.
- **114 compressed overlays (`-Os`):** Built from `scene/*.c` and `debug/*.c`
  with a 7-stub entry table (`scene/entry.s`, adding `scPrepareMap`) and
  build-generated import table (`system/overlay/imports.inc`), compressed into
  the 2,048-row resource directory.
- **Compilers, headers & naming:** Main-image Thumb C compiles with Alchemy GCC
  (`-O2 -mtune=gba -fcall-used-r4`, emitting 4-byte inline indirect calls);
  overlay-only C uses `-Os`; ARM C uses GCC 2.95.2; Nintendo SDK sound/flash
  code uses `old_agbcc`. Subsystem heap slots live at a fixed address accessed
  through `RamHeapSlots` (`RamHeapSlots->fieldState`). All system declarations
  live in [`../include/system.h`](../include/system.h). Functions take
  two-letter prefixes (`sy`, `gm`, `fd`, `sc`, `bt`, `mn`, `db`), types are
  `UPPER_SNAKE_CASE`, globals are `PascalCase`, and locals/fields are
  `camelCase` ([CONTRIBUTING.md](../../../CONTRIBUTING.md#names)).
