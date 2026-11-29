# Dialogue, Menus & Shops

Every bordered UI box in Golden Sun: The Broken Seal — villager dialogue, battle
messages, the field menu, the Pause menu, shops, sanctums, and inns — runs on
one shared UI engine (`window/`, `menu/`, `shop/`).

It rests on two patterns from [Engine & Runtime](engine.md): one per-tick event
(`mnWindowSystemUpdate`) animates and types into every open window, and every
menu or shop counter is a blocking C function running its own `sySynch(1)` input
loop and returning directly to its caller.

## Shared windows and text rendering

![Slowed-down view of a dialogue box in Vale growing from its center to full size, displaying text, and shrinking back to its center on close](https://alchemy.pascalpixel.com/guides/window/window-zoom.gif)

A **[window](glossary.md#window-and-message)** draws its border and fill as
tiles on the UI background layer while owning sprites or tile strips for its
glyphs, portrait, and cursor hand. Capacity is **12** simultaneous windows in
the Japanese edition (`tbs-ja`) and **8** in the five international editions.

Callers create a window and wait in `sySynch(1)`; every tick,
`mnWindowSystemUpdate` steps zoom animations, advances typing across up to 3
active messages, and prepares the UI tilemap for VBlank upload. Because every
box shares one renderer and palette, changing **Window Color** in Settings
recolors dialogue, menus, and shops simultaneously.

### Huffman messages, placeholders, and three glyph backends

![Isaac asks Bilibin's innkeeper for a room; the night's price is dynamically filled into the sentence beside Yes/No and Your Coins](https://alchemy.pascalpixel.com/guides/window/message-blanks.gif)

All localized text lives in `games/tbs/text/<lang>.po`, referenced strictly by
symbol (`MSGNO(...)`), and stored **Huffman-compressed** on the cartridge.
Sentences carry named placeholders instead of hardcoded values:

```text
You guys are so lucky, {actor_name:2}.
{argument_actor_name:1} takes {argument_signed_number} damage!
```

Displaying a message takes two steps:

1. **Decode (`window_decode.c`):** Decompresses the full string into a 512-entry
   16-bit ring buffer (`textBuf`), substituting state placeholders (custom
   character names), typed caller arguments (reorderable per language), and
   European grammar tags (articles, genders, capitalization).
2. **Type & render (`window_typing.c`):** Advances glyphs per tick using
   proportional widths, pausing at `{page_break}` and `{end_wait}`, through
   three backends:
   - **Field dialogue:** One OAM sprite per glyph (supports shaking letters,
     bounded by OAM slots).
   - **Battle log:** Painted into a shared tile strip (consumes zero sprites).
   - **Static menu labels:** Painted instantaneously into window tiles.

## Call-stack field menus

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

Opening the field menu does not switch modes: `fdModeRun` hides actors, suspends
overlay events, and calls the menu as a blocking C function. Each screen
(Psynergy, Djinn, Item, Status) chains nested blocking prompts (`A` calls
deeper, `B` returns up one level, and `Start` sets an unwind flag that every
prompt treats as `B`, closing any nesting depth cleanly back to the icon bar).

One clean boundary separates actions:

- **Party-only actions** (healing Psynergy, equipping items, swapping Djinn)
  execute directly inside the menu.
- **World-affecting actions** (Move, Frost, Reveal) record caster and ability in
  `FieldStateWork`, set a field Psynergy request, and unwind the menu so
  `fdModeRun` runs the spell on the field.

## Shops, sanctums, inns, and saving UI

![Isaac talks to Bilibin's item shopkeeper across the counter and buys an Herb. Watch the coins window drop from 500 to 490.](https://alchemy.pascalpixel.com/guides/shop/shop.gif)

- **Counters are talk scripts:** When Isaac faces a keeper across a counter, the
  NPC's talk script calls the shop, sanctum, or inn function directly and
  resumes dialogue when it returns (talking from the side plays gossip instead).
- **One shop, three voices (`shop_stock.c`):** Weapon, armor, and item shops run
  identical code with offset dialogue blocks; rare artifacts share global
  counters across all towns
  ([RPG Data & Rules](rpg-data.md#leveling-party-roster-and-global-rare-counters)).
  Buying also feeds a hidden coin-spent tally that hands out a Game Ticket each
  time it passes the next threshold — it looks like luck and is not.
- **Pause menu & save headers:** Pressing `Start` opens Save, Sleep, and
  Settings. Each save slot stores a compact summary header (leader, area, play
  time) so the File Screen lists all three slots without reading full saves.

## Code references

- **[Windows & text (`games/tbs/src/window/`)](../../games/tbs/src/window/README.md)**
  — File map, `mnWindowSystemUpdate`, Huffman decoding, glyph blitting,
  Pause/save UI, and shared battle/debug screens.
- **[Field menus, intro & credits (`games/tbs/src/menu/`)](../../games/tbs/src/menu/README.md)**
  — File map, live-copy Djinn preview, self-playing Flint tutorial,
  `title_intro.c`, and `credits.c`.
- **[Shops, sanctums & inns (`games/tbs/src/shop/`)](../../games/tbs/src/shop/README.md)**
  — File map, `shop_stock.c`, buy/sell/repair pricing, Game Tickets, sanctums,
  inns, and full-pack item picker.
