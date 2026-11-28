# The menu engine

Every bordered UI box in The Broken Seal — villager dialogue, battle messages,
the field menu, the Pause menu, and shops, sanctums, and inns — is driven by one
shared menu engine (`window/`, `menu/`, `shop/`).

It rests on two patterns from [The system library](system.md): one per-tick
event (`mnWindowSystemUpdate`) animates and types into every window, and every
menu or shop counter is a blocking C function that runs its own `sySynch(1)`
input loop and returns directly to its caller.

## Windows

![Slowed-down view of a dialogue box in Vale growing from its center to full size, displaying text, and shrinking back to its center on close](https://alchemy.pascalpixel.com/guides/window/window-zoom.gif)

A [window](glossary.md#window-and-message) draws its border and fill as tiles on
the dedicated UI background layer, while its text glyphs, portrait, and cursor
hand are sprites (or tile strips) owned by the window and freed on close.
Capacity is **12** simultaneous windows in the Japanese edition (`tbs-ja`) and
**8** in the international editions.

Callers simply request a window and wait in `sySynch(1)`. Every tick,
`mnWindowSystemUpdate` steps all opening/closing zoom animations, advances text
typing across up to 3 active messages, and prepares the UI tilemap for VBlank
upload. Because every UI box shares one renderer and palette, changing **Window
Color** in Settings updates dialogue, menus, and shops simultaneously
([Windows](../../games/tbs/src/window/README.md#windows)).

## Messages

![Isaac asks Bilibin's innkeeper for a room; the night's price is dynamically filled into the sentence](https://alchemy.pascalpixel.com/guides/window/message-blanks.gif)

All game text lives in `games/tbs/text/<lang>.po` and is referenced strictly by
symbol (`MSGNO(...)`). On the cartridge, strings are **Huffman compressed** and
contain dynamic placeholders (character names, numeric/item arguments, and
European grammar tags for articles and capitalization).

Displaying a [message](glossary.md#window-and-message) takes two steps: first
`window_decode.c` decompresses the entire string and fills every placeholder
into a 512-entry ring buffer; then `mnWindowSystemUpdate` types it a few glyphs
per tick, right-justifying lines and pausing for button presses at
`{page_break}` and `{end_wait}` control codes
([Decoding a message](../../games/tbs/src/window/README.md#decoding-a-message)).

## Menus

![Isaac opens the field menu in Vale, steps from Psynergy to Item to Status, browses Status pages, and backs out](https://alchemy.pascalpixel.com/guides/menu/menus.gif)

```mermaid
%%{init: {"theme": "base", "themeVariables": {"lineColor": "#9AA3AE", "edgeLabelBackground": "#FFFFFF"}, "flowchart": {"curve": "basis", "padding": 12}}}%%
flowchart LR
  field(["🏡 Field mode"]) -- "A facing NPC" --> talk(["Scene talk script"])
  talk -- "Across counter" --> counter(["Shop / Sanctum / Inn"])
  field -- "A facing nothing, or Select" --> menu(["Field menu (Psynergy / Djinn / Item / Status)"])
  field -- "Start" --> pause(["Pause menu (Save / Sleep / Settings)"])
  classDef mode fill:#D2EEF3,stroke:#7FC3D0,color:#1E5966
  classDef request fill:#FBE7C6,stroke:#E0B46A,color:#7A5212
  class field mode
  class talk,counter,menu,pause request
```

Opening the field menu does not switch modes. `fdModeRun` hides field actors,
suspends overlay events, and calls the menu directly as a C function. Each
screen (Psynergy, Djinn, Item, Status) chains nested blocking prompts (`A` calls
deeper, `B` returns up a level, and `Start` sets a flag that unwinds the whole
call stack back to the icons).

One clean boundary decides where an action executes: **party-only actions**
(casting Cure, equipping items, swapping Djinn) execute directly inside the
menu; **world-affecting actions** (casting Move, Frost, Reveal) record the
caster and ability in `FieldStateWork`, set a field Psynergy request, and close
every window so `fdModeRun` performs the cast back on the field
([A screen is code that waits](../../games/tbs/src/menu/README.md#a-screen-is-code-that-waits)).

## Shops, sanctums, and inns

![Isaac talks to Bilibin's item shopkeeper across the counter and buys an Herb](https://alchemy.pascalpixel.com/guides/shop/shop.gif)

Counter visits start as ordinary NPC talk
[scripts](glossary.md#script-and-script-command): if Isaac faces the keeper
across the counter, the script calls the shop, sanctum, or inn entry function
directly and resumes dialogue when it returns. Every shop is a row in
`shop_stock.c` (weapon, armor, and item shops share one code path with offset
message blocks), artifacts track stock through global counters so sold rare
items appear in other towns, sanctums share one light-show sequence across all
four services, and inns bill only for living party members.

## Saving and the Pause menu

Pressing `Start` on the field opens the Pause menu (`window_settings_menu.c`,
`screens_save.c`) for Save, Sleep, and Settings. Each save file stores a small
summary header (leader, area, play time) alongside its data so the File Screen
lists all three slots without reading full saves ([Saving](system.md#saving)).

## Folder guides in this division

- [Windows](../../games/tbs/src/window/README.md) — Window animations, Huffman
  decoding, text rendering backends, Pause menu, saving UI, and shared
  battle/debug screens.
- [Menus](../../games/tbs/src/menu/README.md) — The four field menu screens,
  live-copy Djinn preview, self-playing Flint tutorial, title intro, and ending
  credits.
- [Shops](../../games/tbs/src/shop/README.md) — Weapon/armor/item shops,
  sanctums, inns, stock table, and the full-pack item picker.
