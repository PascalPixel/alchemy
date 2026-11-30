# Debug Mode & Test Rooms (`games/tla/src/debug/`)

This page is a guide to the `games/tla/src/debug/` folder of the Alchemy
project. Five developer test overlays and twelve debug rooms still ship on the
retail Golden Sun: The Lost Age cartridge.

Camelot's developers did not have to sail from Idejima to Mars Lighthouse each
time a room needed testing. Their scene selector, flag editor, palette editor,
battle cheats, four hidden boot starts, and 12 test rooms all remain inside the
game behind one global byte, `DebugMode`. Inside `system/system_start_up.c`,
`syInit()` clears it to `0`, and only an unreachable sprite viewer ever sets it.

The two tables below list every `DebugMode` button shortcut across the game and
describe the five debug overlays stored here. An overview of how `DebugMode` is
gated is given in [Debug Mode](../../../../docs/tla/debug.md).

## `DebugMode` shortcuts and tools

![The debug scene selector opened in Daila steps through DELY00 Daila, WORLD, SHOPTEST, and YAMTEST2 Psynergy Test 2](https://alchemy.pascalpixel.com/tla/guides/debug/map-select.gif)

When `DebugMode` is non-zero, the retail game unlocks these shortcuts (a search
of `games/tla/src/` for `DebugMode` finds every hook):

| Input or flag                                     | Where it lives                                         | Effect                                                                                                          |
| ------------------------------------------------- | ------------------------------------------------------ | --------------------------------------------------------------------------------------------------------------- |
| `Start + B` (field)                               | `window/` (`mnDebugSceneSelectRun`)                    | Open the 325-scene selector (`DELY00`, `WORLD`, `SHOPTEST`, ...) and warp directly there                        |
| `Start + L` (field)                               | `field/` (`fdPaletteEditorRun`)                        | Open the live hardware palette editor                                                                           |
| `Select + B` (field)                              | `window/` (`mnDebugFlagEditorRun`)                     | Open the 4,096-flag grid editor                                                                                 |
| Hold `L` while walking                            | `field/field_player_control.c`                         | Walk through walls                                                                                              |
| `Start + Select`                                  | `system/system_frame.c`                                | Freeze and single-tick step (`DebugPaused`: `A`, `B`, `Select`, or the D-pad steps 1 tick, and `Start` resumes) |
| `R` or `L` during cutscenes                       | `field/field_engine_script.c`                          | Fast-forward `fdScriptWait` (`R` on, `L` off)                                                                   |
| Hold `R` in battle (`FLAG_DEBUG_BATTLE_KEYS`)     | `battle/battle_action.c`                               | Instant battle victory (`R + Select` defeats the party)                                                         |
| Hold `Start` + Status in battle                   | `window/screens_battle_party_commands.c`               | Inspect enemy Status screens                                                                                    |
| `FLAG_DEBUG_STEPS_OFF`, or `FLAG_FAST_WALK` + `B` | `field/`                                               | Disable random encounters, or move at fast-walk speed                                                           |
| Pause menu and 4 hidden boot starts               | `window/window_settings_menu.c`, `game/main_routine.c` | Adds `Rough menu`, `Debug menu`, `Restart quest`, and 4 hidden `gmMainRoutineRun` starts                        |

## The five debug overlays (12 test rooms)

The final 12 of TLA's 325 scenes are held in five overlays here, each linking
[`../scene/entry.s`](../scene/entry.s) with `scInit` through `scPrepareMap`:

| File                                     | Purpose                                                                                                                                                                                                                                                                                                                                        |
| ---------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [`test_scenes.c`](test_scenes.c)         | Shared by 8 scenes (`TEST0`–`TEST7`). Carries four one-line Djinni scripts (Flint, Fizz, Forge, and Gust), though TLA empties the room's actor placement table so no Djinn spawn. At about 120 lines, it's the cleanest minimal TLA scene overlay to read first.                                                                               |
| [`level.c`](level.c)                     | **Increase item and level.** Inherited directly from the **Japanese** _Broken Seal_, omitting international TBS's extra testers (see [How The Lost Age Evolved from The Broken Seal](../../../../docs/tla/sequel.md#it-grew-from-the-japanese-broken-seal)). Four alternate entrances turn it into rows of NPCs who each speak their own name. |
| [`shop_test.c`](shop_test.c)             | Test NPCs for shops, an inn, a Sanctum, character naming, Sunshine's Forge, and a party level-up window.                                                                                                                                                                                                                                       |
| [`psynergy_test.c`](psynergy_test.c)     | Sandbox for TLA's new field Psynergies (4 Scoop spots, Cyclone leaves and warp ring, Pound torch, Parch floor, and Blaze startling Kraden), plus shop, inn, Sanctum, and naming NPCs.                                                                                                                                                          |
| [`psynergy_test_2.c`](psynergy_test_2.c) | Small test room with a rope, a Burst wall, a rock-scattering actor, and a step-triggered battle.                                                                                                                                                                                                                                               |
