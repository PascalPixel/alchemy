#ifndef ALCHEMY_FIELD_ENGINE_INTERNAL_H
#define ALCHEMY_FIELD_ENGINE_INTERNAL_H

#include "rom_table.h"
#include "field/field_engine.h"
#include "field/scene_tables.h"
#include "system/event.h"

// A position slVectorAddPolarOffset moves: as a vector, or as its three
// coordinates.
typedef union POLAR_OFFSET_POS
{
    VECTOR3 vector;
    Sint32  coordinates[3];
} POLAR_OFFSET_POS;

STATIC_ASSERT(sizeof(POLAR_OFFSET_POS) == 12);

// No user named: fdUsePsynergy takes ISAAC, and fdUseItem whoever holds the
// item in the most inventory slots.
#define UNIT_NONE 15

// A scene's encounter zones (SceneEncounterRules, encounter_rules.s; rows of
// encounter_zones.c), ended by scene -1.
typedef struct SCENE_ENCOUNTER_RULE
{
    Sint16 sceneId;                // -1 ends the table
    Sint16 entrance;               // -1 for any entrance
    Sint16 flags             : 15; // -1, or a flag that turns the rule off once
                                   // set
    Sint16 firstZoneOnGround : 1;  // the first zone is for ground 0, not 1
    Sint16 firstZone;              // first of up to 7 consecutive zones; 0 for
                                   // none on any ground
} SCENE_ENCOUNTER_RULE;

// A rule choosing a scene's field music (SceneMusicRules, music_rules.s), ended
// by id -1.
typedef struct MAP_MUSIC_RULE
{
    Sint16 id;            // a scene, or an area
    Sint16 entrance : 15; // -1 for any entrance
    Uint16 idIsMap  : 1;  // 1 when id is a scene, 0 when it is an area
    Sint16 flags;         // -1, or a flag that must be set
    Sint16 music;         // sounds.h's MUS_ numbers
} MAP_MUSIC_RULE;

// A rule naming the area a scene is in (AreaNameRules, area_name_rules.s),
// ended by id -1. Area 0's rule (index 0, the Title's name) is also what an
// unmatched scene gets.
typedef struct AREA_NAME_RULE
{
    Sint16 id;            // a scene, or an area
    Sint16 entrance : 15; // -1 for any entrance
    Uint16 useMapId : 1;  // 1 when id is a scene, 0 when it is an area
    Sint32 areaNameIndex; // offset most readers add to MsgDebugAreaName (0:
                          // Title's name)
} AREA_NAME_RULE;

// The party leader's actor placement table (actor_placement.c), which
// fdActorResetForLeader copies into the field state.
extern const ACTOR_PLACE          FieldDefaultActorPlacements[2];

// The scenes' encounter rules; the first that matches the scene and entrance,
// with its flag unset, gives the encounter zones.
extern const SCENE_ENCOUNTER_RULE SceneEncounterRules[];

// The field music rules; the first that matches the scene or its area, the
// entrance and the flag gives the music.
extern const MAP_MUSIC_RULE       SceneMusicRules[];

// The area name rules; the first that matches the scene or its area and the
// entrance gives the name.
extern const AREA_NAME_RULE       AreaNameRules[];

// The battles that play music of their own (battle_music.c): each song as
// ENCOUNTER_BATTLE_MUSIC(song), followed by ENCOUNTER_KEY(zone, slot) rows.
extern const Uint16               EncounterBattleMusic[35];

// Curves mapping a 5-bit colour channel to the colour buffer's channel, shifted
// up 10 bits: plain, lightened and with more contrast (field_engine_tables.c).
extern ROM_TABLE Uint16           ColorBufferChannelCurve[32];
extern ROM_TABLE Uint16           ColorBufferChannelCurveLight[32];
extern ROM_TABLE Uint16           ColorBufferChannelCurveContrast[32];

#endif
