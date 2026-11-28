# The system library

The system library is the runtime foundation of Golden Sun: The Lost Age. It
owns boot, top-level mode switching across five gameplay modes, the blocking
tick loop and 24-slot event scheduler, `RamHeapSlots` bump allocators, 4,096
game flags, compressed scene overlays, 12 KB atomic flash saving, and link-cable
I/O.

Four core ideas explain how the whole program hangs together.

## The main routine

![Felix walks through a cave in the Kandorean Temple until a random battle with an Angle Worm starts, wins, and returns to the same spot](https://alchemy.pascalpixel.com/tla/guides/overworld/battle-return.gif)

Power-on and soft reset (`A + B + Select + Start`) both run `syInit`
(`system_start_up.c`), which clears RAM, copies hot ARM routines into IWRAM,
enables interrupts, and enters `gmMainRoutineRun`, which never returns.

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
  loop --> superdice(["🎲 Super Lucky Dice (MODE_SUPER_DICE)"])
  field & battle & dice & wheels & superdice --> ret(["Mode returns with exit or result in MainRoutineStateWork"])
  ret --> loop
  classDef mainRoutine fill:#DDE3EC,stroke:#8FA0B8,color:#2E3C50
  classDef mode fill:#D2EEF3,stroke:#7FC3D0,color:#1E5966
  classDef request fill:#FBE7C6,stroke:#E0B46A,color:#7A5212
  class loop mainRoutine
  class field,battle,dice,wheels,superdice mode
  class ret request
```

- **[Field mode](glossary.md#field-and-field-mode)** runs one
  [scene](glossary.md#scene-and-area) (a town, dungeon floor, World Map, Title
  Screen, File Screen, or Battle Arena lobby) until the party leaves or starts
  another mode.
- **Battle mode** (`MODE_BATTLE`) runs one fight and writes back an outcome
  (`won`, `fled`, or `lost`).
- **Minigames** run Lucky Dice (`MODE_DICE`), Lucky Wheels (`MODE_SLOTS`), and
  _The Lost Age_'s new **Super Lucky Dice** (`MODE_SUPER_DICE`) in Contigo's
  tent.
- **Menus, shops, and the forge are not modes.** They are blocking C functions
  called from inside field mode that return directly to their caller.

### Cold starts and persistent state

Between every two modes, `gmMainRoutineRun` resets everything: it clears the
event callback table, empties both bump allocators, stops looping sounds, and
disables HBlank line effects. When you return from a random battle in the
Kandorean Temple, the cave is rebuilt from scratch rather than resumed from
memory.

Only four global blocks outside the heap survive a mode transition:

- **[Main routine's state](glossary.md#main-routines-state)**
  (`MainRoutineStateWork`) — Party order, coins, play time, settings, Sunshine's
  forge state, next mode/destination, and the last mode's outcome.
- **[Game flags](glossary.md#game-flag)** — 4,096 boolean bits (including two
  256-bit auto-clearing temporary ranges for
  [scene and area puzzles](../../games/tla/src/scene/README.md#tla-overlay-structure-7-stub-entry-table)).
- **Character [units](glossary.md#unit)** (`CharacterUnits`) — Persistent
  332-byte stats, inventory, Djinn, and Psynergy records for all eight playable
  characters.
- **Actor snapshot** (`SnapshotObjects`) — Saved positions and facings of every
  actor in the current scene, captured before entering battle or writing a save.

Consider Obaba in the caverns above Champa: the cutscene script writes win and
loss destinations into `MainRoutineStateWork`, requests `MODE_BATTLE`, and lets
field mode end. The battle knows nothing about Champa; it runs and writes back
its result. `gmReturnFromMode` reads the outcome and starts a fresh field mode
at the matching destination.

## Waiting and events

![Felix talks to the man by the pond in Daila: a dialogue box opens at the top of the screen, types two pages with a bobbing arrow, and closes](https://alchemy.pascalpixel.com/tla/guides/window/talk.gif)

Rather than an inverted top-level frame loop, _The Lost Age_ keeps its tick loop
inside one blocking function, [`sySynch(Sint32 ticks)`](glossary.md#wait)
(`system_frame.c`):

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

Calling `sySynch(10)` executes ten full game ticks inline and then returns to
the next line of C. Unlike _The Broken Seal_, TLA's `sySynch()` runs events
directly on the caller's stack without relocating it.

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
read top to bottom as plain C, using the call stack itself as the state machine.

### Events

An **[event](glossary.md#event)** (`EVENT` in `EventBuf`, expanded to **24**
slots in TLA) is a registered per-tick C callback — _not_ a cutscene (cutscenes
are [scripts](glossary.md#script-and-script-command)). Events belong to two
passes distinguished by the high byte of their priority (swapped relative to TBS
so VBlank events sort to the front): `EVENT_PASS_VBLANK = 0xC80` runs inside
`syVBlankHandler`, while `EVENT_PASS_TICK = 0x480` runs inside `sySynch()`.

Four rules govern events:

- **Events run only inside `sySynch()`.** If foreground code stops calling
  `sySynch()`, nothing in the world moves.
- **An event must never call `sySynch()`** (and must not add/re-sort events
  mid-pass).
- **One event drives an entire subsystem.** Individual NPCs and splashes are
  [actors](glossary.md#actor-and-actor-script); one event
  (`fdActorUpdateAllOnField`) steps all 64 actors each tick, followed by
  `fdActorMoveWithCarriers` for riding actors.
- **Event slots carry no user data.** Persistent state lives in the subsystem's
  heap-slot struct (accessed via `RamHeapSlots`).

### Blocking waits vs. actor-script waits

An actor pauses using a non-blocking countdown in its
[actor script](glossary.md#actor-and-actor-script) (`SC_WAIT(n)`) rather than
blocking in `sySynch()`:

```c
SC_ANIMATION(2),          /* walk */
SC_WANDER_HOME(4, 8, 16), /* pick a destination near home */
SC_SYNC,                  /* hold here until arrival */
SC_ANIMATION(1),          /* stand */
SC_WAIT(20),              /* decrement a counter for 20 ticks */
```

To animate multiple actors concurrently from foreground C (such as the two
guards closing ranks on the Madra Drawbridge), start them with non-blocking
calls and wait once:

```c
fdActorWalkTo(ACTOR_WEST_GUARD, 148, 252);        /* starts walk, returns immediately */
fdActorWalkToAndWait(ACTOR_EAST_GUARD, 170, 252); /* starts walk, loops sySynch(1) until arrived */
fdActorWaitForMoveById(ACTOR_WEST_GUARD);         /* waits until west guard also finishes */
```

| Context                                                        | Caller                            | Allowed to call `sySynch()`? |
| -------------------------------------------------------------- | --------------------------------- | ---------------------------- |
| Foreground code (modes, scripts, menus, shops, battle effects) | `gmMainRoutineRun` and each other | **Yes**                      |
| Tick-pass `EVENT` callback                                     | `sySynch()`                       | **No**                       |
| Actor script opcode (`SC_*`)                                   | `fdActorUpdateAllOnField`         | **No**                       |
| VBlank IRQ handler and VBlank-pass events                      | GBA hardware interrupt            | **No**                       |

### Ticks, frames, VBlank, and slowdown

During a tick, game code fills RAM buffers and queues hardware register changes
(`syIOWriteQueueStore*`). At every hardware [VBlank](glossary.md#vblank) (~60
Hz), `syVBlankHandler` commits finished ticks atomically when
`TickRenderPending` is set, and unconditionally increments `FrameCount`, runs
VBlank-pass events, polls the keypad, and runs the audio mixer (`MixerEnter`).
If a heavy tick takes longer than one frame, VBlank displays the previous frame
again — producing tear-free [slowdown](glossary.md#slowdown) while music keeps
full tempo.

For the full file map, `RamHeapSlots`, TLA compiler/ABI changes, and new system
calls, see [System library code](../../games/tla/src/system/README.md).

## Overlays

All 325 scenes' dialogue, tables, and cutscenes are stored compressed in the
2,048-row [resource directory](glossary.md#resource-directory) as **114
[overlays](glossary.md#overlay)** (e.g., the three scenes of the Suhalla Gate
share one overlay).

When entering a scene, `syOverlayLoad` unpacks its overlay into a fixed 32 KB
EWRAM buffer (`0x02008000`), overwriting the previous one. Overlays never call
each other; shared helpers live in `scene/shared/` and are compiled into each
overlay that includes them. The [main image](glossary.md#main-image) queries the
active overlay through a fixed **7-stub** entry table (`scene/entry.s` — adding
`scPrepareMap` over TBS's 6), and the overlay calls back through a
build-generated import table at its end.

## Saving

A save file stores the four blocks that outlive a mode: `GameFlags`,
`MainRoutineStateWork`, `CharacterUnits`, and `SnapshotObjects` (re-captured as
the save starts).

On the cartridge's 64 KB [flash chip](glossary.md#flash-chip) (16 × 4 KB
sectors), each of the three save files is stored as a single **12 KB copy**
spanning **3 contiguous sectors**. The chip holds **5** such 12 KB slots,
leaving **2 spare slots** at all times. `syBupWritePart` writes the new copy
with a higher sequence counter and checksum into a spare slot, verifies it by
reading it back, and only then retires the previous slot — keeping the prior
save intact if power fails mid-write.

## Folder guides in this division

- [System library code](../../games/tla/src/system/README.md) — Start-up, tick
  loop, 24-slot event runner, `RamHeapSlots`, `system_flags.c`, 12 KB saving,
  TLA system calls, and the 16 MB Game Pak layout.
- [Sound](../../games/tla/src/sound/README.md) — Sound IDs (including `700+`
  BGM), heard-track flags, rule-based music, jingle ducking, m4a driver
  overrides, and the 528-sample/frame IWRAM mixer.
- [Graphics](../../games/tla/src/graphics/README.md) — GBA palettes, tiles, 716
  sprite rows, 105 monster strips, 126 tileset folders, 82 battle backgrounds,
  and the PNG build pipeline.
- [Debug scenes](../../games/tla/src/debug/README.md) — `DebugMode`, scene
  selector, flag editor, palette editor, and Camelot's five TLA debug overlays.
