# The system library

The system library is the runtime foundation of Golden Sun: The Broken Seal. It
owns boot, top-level mode switching, the blocking tick loop and per-tick event
scheduler, IWRAM/EWRAM bump allocators, compressed scene overlays, atomic flash
saving, and link-cable I/O.

Four core ideas explain how the whole program hangs together.

## The main routine

![Isaac walks through Goma Cave until a random battle starts, wins the battle, and returns to the same spot in the cave](https://alchemy.pascalpixel.com/guides/overworld/battle-return.gif)

Power-on and soft reset (`A + B + Select + Start`) both run `syInit`
(`system_start_up.c`), which clears RAM, copies hot ARM routines into IWRAM,
enables interrupts, and enters `gmMainRoutineRun`
([`main_routine.c`](../../games/tbs/src/game/main_routine.c)), which never
returns.

`gmMainRoutineRun` is a coarse-grained **mode loop** — not a per-frame loop.
Each iteration runs an entire gameplay [mode](glossary.md#mode) to completion
and then launches the next one:

```mermaid
%%{init: {"theme": "base", "themeVariables": {"lineColor": "#9AA3AE", "edgeLabelBackground": "#FFFFFF"}, "flowchart": {"curve": "basis", "padding": 12}}}%%
flowchart TD
  loop(["gmMainRoutineRun: clear heap & events, read next mode"])
  loop --> field(["🏡 Field mode (one scene)"])
  loop --> battle(["⚔️ Battle mode (MODE_BATTLE)"])
  loop --> dice(["🎲 Lucky Dice (MODE_DICE)"])
  loop --> wheels(["🎰 Lucky Wheels (MODE_SLOTS)"])
  field & battle & dice & wheels --> ret(["Mode returns with exit or result in MainRoutineStateWork"])
  ret --> loop
  classDef mainRoutine fill:#DDE3EC,stroke:#8FA0B8,color:#2E3C50
  classDef mode fill:#D2EEF3,stroke:#7FC3D0,color:#1E5966
  classDef request fill:#FBE7C6,stroke:#E0B46A,color:#7A5212
  class loop mainRoutine
  class field,battle,dice,wheels mode
  class ret request
```

- **[Field mode](glossary.md#field-and-field-mode)** runs one
  [scene](glossary.md#scene-and-area) (a town, dungeon floor, World Map, Title
  Screen, File Screen, or Battle Arena) until the party takes an exit or starts
  another mode.
- **Battle mode** (`MODE_BATTLE`) runs one fight and returns `won`, `fled`, or
  `lost`.
- **Lucky Dice** (`MODE_DICE`) and **Lucky Wheels** (`MODE_SLOTS`) run Tolbi's
  two minigames.
- **Menus and shops are not modes.** They are ordinary blocking C functions
  called from inside field mode that return directly to their caller.

### Cold starts and persistent state

Between every two modes, `gmMainRoutineRun` wipes the slate clean: it clears the
event callback table, resets both heap allocators, stops looping sounds, and
disables HBlank line effects. When you leave Goma Cave for a random battle and
win, the cave is not suspended in memory — it is torn down before the battle and
rebuilt from scratch afterward.

Only three global blocks outside the heap survive a mode transition:

- **[Main routine's state](glossary.md#main-routines-state)**
  (`MainRoutineStateWork`) — Party roster and stats, coins, play time, settings,
  next destination/mode, and the last mode's outcome.
- **[Game flags](glossary.md#game-flag)** — 4,096 boolean bits remembering
  chests, Djinn, and story progress (including two 256-bit auto-clearing
  temporary ranges for
  [scene and area puzzles](../../games/tbs/src/scene/README.md#state-that-cleans-itself-up)).
- **Actor snapshot** (`ActorSnapshotWork`) — Saved positions and facings of
  every actor in the current scene, captured before entering a battle or writing
  a save so the scene can be reconstructed identically.

Consider the three thieves in Vault's inn: the cutscene script writes win and
loss destinations into `MainRoutineStateWork`, requests `MODE_BATTLE`, and lets
field mode end. The battle knows nothing about Vault; it runs and writes back
its outcome. `gmReturnFromMode` reads the outcome, selects the matching
destination, and starts a fresh field mode in the loft. That same decoupling
lets Camelot's debug scene selector jump directly into any scene in the game.

## Waiting and events

![A villager by Vale's river waits for the A Button while the animated river keeps flowing behind him](https://alchemy.pascalpixel.com/guides/engine/waiting-talk.gif)

Unlike engines with an inverted top-level `while (running)` loop, _The Broken
Seal_ puts its tick loop inside a single blocking function,
[`sySynch(Sint32 ticks)`](glossary.md#wait) (`system_frame.c`):

```c
void sySynch(Sint32 ticks)
{
    for (Sint32 i = 0; i < ticks; i++)
    {
        syExecuteEvent(EVENT_PASS_TICK); /* run tick-pass event callbacks, highest priority first */
        syOAMBuildBuffer(...);           /* flatten depth-sorted sprites into shadow OAM */
        TickRenderPending = 1;           /* mark this tick ready for VBlank */
        /* halt CPU until VBlank commits the frame to hardware */
        /* clear OAM buckets, increment TickCount, update key repeat & idle sleep */
    }
}
```

Calling `sySynch(10)` runs ten complete game ticks inline and then returns to
the next line of C.

```mermaid
%%{init: {"theme": "base", "themeVariables": {"lineColor": "#9AA3AE", "edgeLabelBackground": "#FFFFFF"}, "flowchart": {"curve": "basis", "padding": 12}}}%%
flowchart LR
  caller(["Foreground C runs until sySynch(n)"]) --> events(["Tick-pass events run (by priority)"])
  events --> oam(["Sprites built into shadow OAM"])
  oam --> ready(["TickRenderPending = 1"])
  ready --> vblank(["Halt until VBlank commits frame"])
  vblank -- "ticks left" --> events
  vblank -- "done: sySynch returns" --> caller
  classDef code fill:#DDE3EC,stroke:#8FA0B8,color:#2E3C50
  classDef tick fill:#D2EEF3,stroke:#7FC3D0,color:#1E5966
  classDef hardware fill:#FBE7C6,stroke:#E0B46A,color:#7A5212
  class caller code
  class events,oam,ready tick
  class vblank hardware
```

This single-coroutine model lets cutscenes, menus, shops, and battle effects
read top to bottom as straight C. An inn stay is literally: fade out, play the
jingle, wait for it to finish, restore HP/PP, and fade back in. The C call stack
_is_ the state machine.

### Events

An **[event](glossary.md#event)** (`EVENT` in `EventBuf`, capacity **20**) is a
registered per-tick C callback — _not_ a cutscene (cutscenes are
[scripts](glossary.md#script-and-script-command)). Every tick, `sySynch()` calls
each active tick-pass event once in descending `priority` order. A few
VBlank-pass events run inside `syVBlankHandler` instead (such as copying
prepared window tilemaps or battle canvases to VRAM).

Four rules govern events:

- **Events run only inside `sySynch()`.** If foreground code stops calling
  `sySynch()`, nothing on screen animates; the river above keeps flowing because
  the dialogue script is looping on `sySynch(1)` waiting for `A`.
- **An event must never call `sySynch()`** (and must not add/re-sort events
  mid-pass). It must return quickly so the tick can finish.
- **One event drives an entire subsystem, not an individual entity.** A villager
  or snow footprint is an [actor](glossary.md#actor-and-actor-script) in
  `ActorsWork`; one event (`fdActorUpdateAllOnField`) updates all 64 actors each
  tick.
- **Event slots carry no user data.** Each entry holds only a function pointer,
  priority, and flags mask; persistent state lives in the subsystem's own state
  struct (e.g., `FieldStateWork` or `MenuState`).

### Blocking waits vs. actor-script waits

An NPC actor cannot call `sySynch()` while pausing between strolls, because
`fdActorUpdateAllOnField` must return for the tick to finish. Instead, an
[actor script](glossary.md#actor-and-actor-script) is a bytecode table (`SC_*`)
whose `SC_WAIT(n)` order simply stores a countdown in that actor's struct:

```c
SC_ANIMATION(2),          /* walk */
SC_WANDER_HOME(4, 8, 16), /* pick a destination near home */
SC_SYNC,                  /* hold here until arrival */
SC_ANIMATION(1),          /* stand */
SC_WAIT(20),              /* decrement a counter for 20 ticks */
```

|                    | `sySynch(20)` in C                                  | `SC_WAIT(20)` in an actor script                   |
| ------------------ | --------------------------------------------------- | -------------------------------------------------- |
| Mechanism          | Blocking function running 20 game ticks             | Bytecode order setting a per-actor countdown       |
| Caller             | Foreground code (mode, script, menu, battle effect) | Any of the 64 actors independently                 |
| Blocks other work? | Pauses the caller; tick events keep running         | No — the actor event skips that actor for 20 ticks |
| Concurrency        | One call stack active (may nest deeply)             | Up to 64 actors in parallel                        |

### Concurrent actions and who may wait

To animate two characters simultaneously from foreground C, start both with
non-blocking calls and wait once:

```c
fdActorWalkTo(ACTOR_PARTY_LEADER, 120, 96); /* starts walk, returns immediately */
fdActorWalkTo(ACTOR_GARET, 136, 96);        /* starts walk, returns immediately */
sySynch(40);                                /* both walk while this runs */
```

Commands ending in `AndWait` (like `fdActorWalkToAndWait`, which times out after
600 ticks / 10 s) simply start the action and loop `sySynch(1)` until it
completes. Because an event callback cannot block or launch a cutscene directly,
events communicate upward by setting a
[field request](glossary.md#field-request) in `FieldStateWork`; `fdModeRun`
reads and dispatches requests right after `sySynch(1)` returns.

| Context                                                        | Caller                            | Allowed to call `sySynch()`? |
| -------------------------------------------------------------- | --------------------------------- | ---------------------------- |
| Foreground code (modes, scripts, menus, shops, battle effects) | `gmMainRoutineRun` and each other | **Yes**                      |
| Tick-pass `EVENT` callback                                     | `sySynch()`                       | **No**                       |
| Actor script opcode (`SC_*`)                                   | `fdActorUpdateAllOnField`         | **No**                       |
| VBlank IRQ handler and VBlank-pass events                      | GBA hardware interrupt            | **No**                       |

### Ticks, frames, VBlank, and slowdown

During a tick, game code never writes directly to visible VRAM or OAM; it fills
RAM buffers and queues register changes (`syIOWriteQueueStore*`). At every
hardware [VBlank](glossary.md#vblank) (~60 Hz), `syVBlankHandler` runs:

1. If `TickRenderPending` is set, it commits the finished tick's OAM buffer and
   register writes to hardware atomically.
2. Always (even if the current tick is still running), it increments
   `FrameCount`, runs VBlank-pass events, polls the keypad, and runs the audio
   mixer (`MixerEnter`).

When a heavy tick exceeds one frame (~1/60 s), VBlank simply displays the
previous frame again and commits the new tick on the next VBlank. That is
[slowdown](glossary.md#slowdown): movement and animations stretch uniformly
without tearing, while VBlank-timed music keeps exact tempo.

For the full tick order, stack handling, event runner, heap allocator, and SGL
heritage, see [System library code](../../games/tbs/src/system/README.md).

## Overlays

All 201 scenes' dialogue, tables, and cutscenes together far exceed GBA RAM, and
only the current scene matters at any moment. Scene code is therefore compressed
in the ROM's [resource directory](glossary.md#resource-directory) as **96
[overlays](glossary.md#overlay)** (often shared across related scenes, such as
Crossbone Isle and all nine floors of its cave).

When entering a scene, `syOverlayLoad` decompresses its overlay into a fixed 32
KB EWRAM buffer (`0x02008000`), overwriting the previous one. Because only one
overlay is loaded at a time, overlays never call each other — shared routines
are compiled into each overlay that uses them (`scene/shared/`). The
always-loaded [main image](glossary.md#main-image) queries whichever overlay is
loaded through a fixed 6-stub entry table at the overlay's start, and the
overlay calls back into the main image through a build-generated import table at
its end
([How an overlay reaches the rest of the game](../../games/tbs/src/system/README.md#how-an-overlay-reaches-the-rest-of-the-game)).
Battles and Tolbi's minigames load no overlay.

## Saving

A save file writes the exact three things that outlive a mode: the 4,096 game
flags, `MainRoutineStateWork`, and `ActorSnapshotWork` (re-captured when saving
begins so current NPC positions persist). Anything new that needs to survive a
reload must live in either a game flag or `MainRoutineStateWork`.

Saves are stored on the cartridge's 64 KB [flash chip](glossary.md#flash-chip)
(16 sectors of 4 KB). Each of the three save files occupies **two 4 KB parts**
(1 sector each), leaving **10 spare sectors**. `syBupWritePart` writes the
updated part with a higher sequence counter and checksum into a spare sector,
verifies it by reading it back, and only then retires the previous sector —
guaranteeing that losing power mid-save never corrupts the existing file
([Saving](../../games/tbs/src/system/README.md#saving)).

## Folder guides in this division

- [System library code](../../games/tbs/src/system/README.md) — Start-up, tick
  loop, event runner, bump heaps, saving, link cable, SGL call reference, and
  the Game Pak layout.
- [Sound](../../games/tbs/src/sound/README.md) — Sound IDs, rule-based music
  selection, jingle ducking/fade-back, MusicPlayer2000 (m4a), and the
  352-sample/frame IWRAM mixer.
- [Graphics](../../games/tbs/src/graphics/README.md) — GBA palettes, tiles,
  5-direction sprite sheets, front/back monster strips, tilesets, battle
  backgrounds, and the PNG build pipeline.
- [Debug scenes](../../games/tbs/src/debug/README.md) — `DebugMode`, the scene
  selector, flag editor, palette editor, and Camelot's three debug overlays.
