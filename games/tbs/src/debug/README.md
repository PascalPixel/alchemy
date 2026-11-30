# Debug Mode & Test Rooms (`games/tbs/src/debug/`)

This page is a guide to the `games/tbs/src/debug/` folder of the Alchemy
project. Camelot's developer test rooms, debug menus, and testing shortcuts
still ship inside Golden Sun: The Broken Seal behind a single global flag.

The developers appear not to have walked from Vale to Venus Lighthouse each time
a room needed testing. Their scene selector, flag editor, palette editor,
cheats, and 10 test rooms all sit behind one global byte, `DebugMode`. Boot code
in `system/system_start_up.c` clears it to `0`, and only an unreachable sprite
viewer ever turns it on.

Once it is enabled, button combinations open live debugging tools over the field
or jump directly into test rooms stocked with Djinn, items, and UI triggers. The
sections below list all the `DebugMode` shortcuts and the three debug overlays.
An overview of how `DebugMode` is gated is given in
[Debug Mode](../../../../docs/tbs/debug.md).

## `DebugMode` shortcuts and flags

![The TBS debug scene selector opened in Vale, stepping through SPWV00, PLOGV00, WORLD, UTIL, TITLE, MENU, and GET_ITEM](https://alchemy.pascalpixel.com/guides/debug/map-select.gif)

When `DebugMode` is non-zero in memory (initialised to `0` inside `syInit()` in
`system/system_start_up.c`), the retail game enables every hook below:

| Input or Flag                              | Where     | Effect                                                                                                                                                                              |
| ------------------------------------------ | --------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `Start + B`                                | Field     | Opens the **Scene selector** (`mnDebugSceneSelectRun` in `window/screens_debug.c`), listing all 201 scenes by internal code (`SPWV00`, `PLOGV00`, `WORLD`, `TITLE`) and entrance ID |
| `Start + L`                                | Field     | Opens the live **Palette editor** (`fdPaletteEditorRun` in `field/field_engine_palette_editor.c`)                                                                                   |
| `Select + B`                               | Field     | Opens the **4,096-flag editor** (`mnDebugFlagEditorRun` in `window/screens_debug.c`)                                                                                                |
| Hold `L` while moving                      | Field     | **Walk through walls** (skips collision checks in `field/field_player_control.c`, and stalls tick loops slightly for slowdown testing)                                              |
| `Start + Select`                           | Anywhere  | **Freeze and single-tick step** (`DebugPaused` in `system/system_frame.c`): while frozen, `A`, `B`, `Select`, or D-pad advances 1 tick, and `Start` resumes                         |
| `R` or `L`                                 | Cutscenes | **Fast-forward script waits** (`fdScriptUpdateDebugSkip`): `R` skips all `fdScriptWait` calls, and `L` restores normal waits                                                        |
| Hold `R` _(with `FLAG_DEBUG_BATTLE_KEYS`)_ | Battle    | **Instant victory** (`battle/battle_action.c`), while holding **`R + Select`** defeats your own party                                                                               |
| Hold `Start` + select Status               | Battle    | **Inspect enemy Status screens** (`window/screens_battle_party_commands.c`)                                                                                                         |
| Pause menu                                 | Field     | Adds stub labels (`Rough menu`, `Recovery test`, `Restart quest`) and unlocks the sound test                                                                                        |
| `FLAG_DEBUG_STEPS_OFF` or `FLAG_FAST_WALK` | Field     | Disables random encounter steps, while `FLAG_FAST_WALK` plus holding `B` walks faster                                                                                               |

## The three debug overlays (10 test rooms)

![In a dark debug test room, Isaac talks to Flint and plays the full Djinni capture sequence](https://alchemy.pascalpixel.com/guides/debug/djinn-room.gif)

| File                             | Scenes                                   | Purpose                                                                                                                                                                                                                                                                                                          |
| -------------------------------- | ---------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [`test_scenes.c`](test_scenes.c) | `TEST0`–`TEST7` (8 scenes)               | Dark room with four Djinn that join when talked to and immediately clear their caught flag for re-testing. At 150 lines, it's the cleanest minimal scene overlay to read first.                                                                                                                                  |
| [`level.c`](level.c)             | `GET_ITEM` (**Increase item and level**) | Room for granting any item or level. International editions add an ability browser, two emote testers, `1.6×` level-editor scaling (vs. `1.7×` in `tbs-ja`), and a different Force test ([How The Lost Age Evolved from The Broken Seal](../../../../docs/tla/sequel.md#it-grew-from-the-japanese-broken-seal)). |
| [`test.c`](test.c)               | `MENU` (**Menu test**)                   | NPCs that each trigger one UI test: shop, inn, sanctum, or messages.                                                                                                                                                                                                                                             |
