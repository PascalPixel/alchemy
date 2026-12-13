#ifndef ALCHEMY_FIELD_ENGINE_H
#define ALCHEMY_FIELD_ENGINE_H

// What the field engine's object (field_engine.c) defines for the code outside
// it: encounters, the field's actors, the leader's walking, the scene's cues,
// treasure spots, screen transitions and the palette fade.

#include "types.h"
#include "fixed_math.h"
#include "field/field_engine_functions.h"
#include "field/field_engine_script.h"
#include "field/field_particle.h"
#include "field/screen_transition.h"

// The exit request whose destination is already in MainRoutineStateWork.next
// and .entrance, so that gmTakeExit leaves them as they are.
#define EXIT_KEEP_DESTINATION 999

// MainRoutineStateWork.movementMode: how the field engine hands the party
// leader back to the player (fdEngineRun).
typedef enum LEADER_MOVEMENT_MODE
{
    LEADER_MOVEMENT_WALK     = 0, // Walking: the pad moves the leader, on the
                                  // World Map or a layered map.
    LEADER_MOVEMENT_CLIMB    = 1, // On a climbable wall, moved 8 pixels a step.
    // Carried through the air (Suhalla Desert's storms, the World Map's
    // airborne travel): only the configured keys are checked.
    LEADER_MOVEMENT_AIRBORNE = 2
} LEADER_MOVEMENT_MODE;

// A window transition's shape: SCENE_TRANSITION(TRANSITION_WINDOW, mode)'s low
// byte, which fdScreenTransitionUpdateScanlineTable draws.
typedef enum WINDOW_TRANSITION_MODE
{
    WINDOW_TRANSITION_BARS            = 0, // A bar on each line, at random.
    WINDOW_TRANSITION_SHAPE           = 1, // A shape from
                                           // ScreenTransitionShapes.
    WINDOW_TRANSITION_NOISE           = 2, // Ragged lines from the left edge.
    WINDOW_TRANSITION_CIRCLE          = 3, // A circle at the screen's centre.
    WINDOW_TRANSITION_INTERLACED_WIPE = 4, // Alternate lines wiping in from the
                                           // left and the right.
    WINDOW_TRANSITION_LEADER_INVERSE  = 7, // As WINDOW_TRANSITION_LEADER with
                                           // inside and outside swapped and the
                                           // progress run the other way; it
                                           // flickers.
    WINDOW_TRANSITION_RIPPLE          = 8, // An ellipse around a point (the
                                           // state's centre) whose outline
                                           // ripples: Reveal's.
    WINDOW_TRANSITION_LEADER          = 9, // An ellipse wider than tall around
                                           // the party leader, 16 pixels above
                                           // its feet.
    // An ellipse a little taller than wide, 8 pixels above the leader's feet.
    WINDOW_TRANSITION_LEADER_LOW      = 77
} WINDOW_TRANSITION_MODE;

// Use the window around the party leader without changing the fade duration.
#define SET_LEADER_WINDOW_TRANSITION(field)                                    \
    do                                                                         \
    {                                                                          \
        (field)->transition =                                                  \
            SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_LEADER);     \
    } while (0)

// The encounter table's zones (encounter_zones.c's entries) that code names:
// the World Map's, two to a region (its open ground, then its forest), and the
// rows no step on a map rolls.
typedef enum ENCOUNTER_ZONE_ID
{
    // No battles.
    ENCOUNTER_ZONE_NONE                            = 0,
    ENCOUNTER_ZONE_WORLD_MAP_VALE_VAULT            = 7,
    ENCOUNTER_ZONE_WORLD_MAP_VALE_VAULT_FOREST     = 8,
    // The script battles of Vale's stormy night (its monsters, and the
    // travelers who catch Isaac in Vale's plaza), Vault's thieves and the World
    // Map's Djinn tutorial battle.
    ENCOUNTER_ZONE_SCRIPTED_VALE_VAULT             = 12,
    ENCOUNTER_ZONE_WORLD_MAP_BILIBIN_KOLIMA        = 13,
    ENCOUNTER_ZONE_WORLD_MAP_BILIBIN_KOLIMA_FOREST = 14,
    ENCOUNTER_ZONE_WORLD_MAP_SNOWFIELD             = 29,
    ENCOUNTER_ZONE_WORLD_MAP_SNOW_FOREST           = 30,
    // The script battles of Tret Tree (Tret) and Mercury Lighthouse (the Lizard
    // Man, then Saturos at the aerie).
    ENCOUNTER_ZONE_SCRIPTED_TRET_MERCURY           = 36,
    ENCOUNTER_ZONE_WORLD_MAP_FUCHIN                = 37,
    ENCOUNTER_ZONE_WORLD_MAP_FUCHIN_FOREST         = 38,
    ENCOUNTER_ZONE_WORLD_MAP_XIAN_ALTIN            = 45,
    ENCOUNTER_ZONE_WORLD_MAP_XIAN_ALTIN_FOREST     = 46,
    // The script battles of Mogall Forest, Altin Peak and Lamakan Desert, whose
    // last two slots hold the battles with the Ant Lions and the Manticore.
    ENCOUNTER_ZONE_SCRIPTED_MOGALL_ALTIN_LAMAKAN   = 53,
    ENCOUNTER_ZONE_WORLD_MAP_KALAY                 = 54,
    ENCOUNTER_ZONE_WORLD_MAP_KALAY_FOREST          = 55,
    ENCOUNTER_ZONE_TOLBI_SHIP =
        62, // The monster attacks
            // on the Tolbi-bound
            // ship, the Kraken's
            // last.
            // The monsters behind the east doors of Crossbone Isle Cave's first
            // four floors, one slot a floor.
    ENCOUNTER_ZONE_CROSSBONE_ISLE_FIRST_GUARDS = 63,
    ENCOUNTER_ZONE_WORLD_MAP_TOLBI             = 64,
    ENCOUNTER_ZONE_WORLD_MAP_TOLBI_FOREST      = 65,
    // The battles that end the Colosso finals' matches, the slot chosen by how
    // the match went.
    ENCOUNTER_ZONE_COLOSSO                     = 72,
    ENCOUNTER_ZONE_WORLD_MAP_SUHALLA           = 80,
    ENCOUNTER_ZONE_WORLD_MAP_SUHALLA_FOREST    = 81,
    ENCOUNTER_ZONE_CROSSBONE_ISLE_LAST_GUARDS  = 84, // The monsters behind the
                                                     // east doors of Crossbone
                                                     // Isle Cave's next five
                                                     // floors, one slot a
                                                     // floor, then Deadbeard on
                                                     // the Pirate Ship.
    ENCOUNTER_ZONE_SCRIPTED                    = 98, // The script battles:
                                                     // Lunpa Fortress,
                                                     // Suhalla Desert,
                                                     // Venus Lighthouse
                                                     // Aerie and the World
                                                     // Map; its first slot
                                                     // is the Aerie's
                                                     // second battle.
    ENCOUNTER_ZONE_MIMIC =
        99,                                          // Mimic chests, by the
                                                     // chest's slot.
            // The Djinn battles, one zone for each element in element order.
    ENCOUNTER_ZONE_VENUS_DJINN   = 100,
    ENCOUNTER_ZONE_MERCURY_DJINN = 101,
    ENCOUNTER_ZONE_MARS_DJINN    = 102,
    ENCOUNTER_ZONE_JUPITER_DJINN = 103
} ENCOUNTER_ZONE_ID;

// A cue result below it is a message number, and from it on the address of the
// function to run: every function lies above it, so one word holds either.
#define CUE_RESULT_MESSAGE_END     65536

// These masks decode the cue and search-result words whose bit layouts and
// values scene_tables.h gives (CUE, CUE_KIND, FIND_).

// A cue's control bits 3..0, its kind (CUE_KIND).
#define CUE_KIND_MASK              0xf
// A Psynergy cue's control bits 30..28, its phase (PSYNERGY_PHASE).
#define PSYNERGY_PHASE_MASK        (7u << 28)
// An examine cue's control bits 8..0, its kind and what it is on, as
// EXAMINE_CUE() packs them.
#define EXAMINE_CUE_MASK           0x1ff
// A cue's control bits 15..12: the heading CUE_FLAG_FACING compares, in
// sixteenths of a turn.
#define CUE_FACING_MASK            0xf000

// A search result's type, its top twelve bits (FIND_ITEM to FIND_MIMIC).
#define FIND_TYPE_MASK             0xfff00000
// Bits 27..24 of a search result, set only in a function's address: the result
// is then a function to call.
#define FIND_FUNCTION_BITS         0x0f000000
// Bits 19..16 of a chest's search result, which fdExamineMetatile compares only
// with FIND_CHEST_LOCKED. No chest of the game sets them, so none is locked.
#define FIND_CHEST_LOCK_MASK       0xf0000
// A chest that stays shut while a party member (up to ALLY_MAX) leads: "can't
// open it..." (MsgCantOpenIt).
#define FIND_CHEST_LOCKED          0x10000

// A field Psynergy or item use, packed into one value, as FIELD_STATE.psynergy
// and FIELD_STATE.item hold it. bits: 13..10 the user (13 is ACT_PACKED) | 9..0
// the Psynergy or item.

// Bits 9..0.
#define ACT_ID_MASK                0x3ff
// Bits 13..10.
#define ACT_UNIT_SHIFT             10
// The Psynergy.
#define ABILITY_ID(c)              ((c) & ACT_ID_MASK)
#define ACT_ITEM_ID(c)             ((c) & ACT_ID_MASK)
// Who uses it.
#define ACT_UNIT(c)                (((c) >> ACT_UNIT_SHIFT) & 15)
// Use it without paying PP.
#define ACT_PACKED                 0x2000
// The Psynergy request that ends Cloak, without paying PP.
#define CLOAK_END                  (ACT_PACKED | ABILITY_CLOAK)

// A 16.16 coordinate's whole metatile: a map grid metatile is 16 pixels square.
#define FIELD_METATILE_MASK        0xfff00000
// A 16.16 coordinate's shift to its map grid metatile: 16 bits of fraction and
// 4 of the metatile's 16 pixels.
#define FIELD_METATILE_SHIFT       20
// The map grid metatile a 16.16 coordinate lies in, counted from 0 along its
// axis.
#define FIELD_METATILE(coordinate) ((coordinate) >> FIELD_METATILE_SHIFT)
// The half metatile, 8 pixels, a 16.16 coordinate lies in, counted from 0 along
// its axis.
#define FIELD_HALF_METATILE(coordinate)                                        \
    ((coordinate) >> (FIELD_METATILE_SHIFT - 1))
// The 16.16 coordinate of a half metatile's first pixel, FIELD_HALF_METATILE
// undone.
#define FIELD_HALF_METATILE_ORIGIN(halfMetatile)                               \
    ((halfMetatile) << (FIELD_METATILE_SHIFT - 1))
// A 16.16 coordinate's whole pixels, its fraction cleared.
#define FIELD_PIXEL_MASK                0xffff0000
// The 16.16 coordinate of a map grid metatile's first pixel, FIELD_METATILE
// undone.
#define FIELD_METATILE_ORIGIN(metatile) ((metatile) << FIELD_METATILE_SHIFT)
// The 16.16 coordinate of the middle of a map grid metatile.
#define FIELD_METATILE_CENTER(metatile)                                        \
    (FIELD_METATILE_ORIGIN(metatile) + toFIXED(8))

// The ticks the leader pushes against a step cue, a ledge, a gap or a wall
// before it runs, jumps or climbs (FIELD_STATE.blockedSteps).
#define FIELD_PUSH_TICKS       12

// --------------------------------------------------------------------------
// The map's treasure spots (chests and Psynergy Stones)
// --------------------------------------------------------------------------
// The most treasure spots a map places.
#define TREASURE_SPOT_MAX      10
// The ids a treasure spot's cue answers to; the map's list of spots ends at
// column and row 255.
#define TREASURE_SPOT_FIRST_ID 100
#define TREASURE_SPOT_LAST_ID  239
#define TREASURE_SPOT_LIST_END 255

// fdItemDisplayShowPicture's and fdItemDisplayShowItem's flags.
typedef enum ITEM_DISPLAY_FLAG
{
    ITEM_DISPLAY_SPARKLES = 1, // sparkles appear round the picture
    ITEM_DISPLAY_RAISED   = 2  // the leader holds it up over his head
} ITEM_DISPLAY_FLAG;

// Mind Read's caster's palette cycle, two ticks a step (field_engine_tables.c).
extern const Uint8  MindReadCasterPaletteCycle[];

// The World Map cursor's angle for each +Control Pad direction, and its
// markers' blend cycle (field_engine_tables.c).
extern const Uint16 WorldMapCursorDirectionAngles[];
extern const Uint8  WorldMapMarkerBlendCycle[];

#endif
