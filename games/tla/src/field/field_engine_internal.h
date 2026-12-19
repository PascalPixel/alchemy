#ifndef ALCHEMY_FIELD_ENGINE_INTERNAL_H
#define ALCHEMY_FIELD_ENGINE_INTERNAL_H

#include "field/field_engine.h"
#include "system/event.h"

// No user named: fdUsePsynergy takes the first party member, and fdUseItem
// whoever holds the item in the most inventory slots.
#define UNIT_NONE     15

// The running scene's entry table, at the start of OverlayArea.
#define SCENE_ENTRIES ((SCENE_ENTRY_TABLE *)OverlayArea)

// A point that slVectorAddPolarOffset moves as three coordinates and the item
// display reads as a Vector3.
typedef union POLAR_OFFSET_POS
{
    VECTOR3 vector;
    Sint32  coordinates[3];
} POLAR_OFFSET_POS;

// CONTAINER_ROW.type identifies what the leader checks when talking to a
// container actor. scene_items.s reads these values through ags-enums.
typedef enum CONTAINER_KIND
{
    CONTAINER_CHEST          = 128, // "checked the chest..."
    CONTAINER_MIMIC          = 129, // a chest that is "really a Mimic!"
    CONTAINER_PSYNERGY_STONE = 130, // restores the party's PP
    CONTAINER_GROUND         = 131, // "There's something buried here!": the
                                    // Scoop spot, actor 79
    CONTAINER_STONE_TABLET   = 132, // a summon tablet
    CONTAINER_POND           = 133  // "...gazed into the pond..."
} CONTAINER_KIND;

// A row of the scene's container table (fdSceneItemGetRows), numbered from
// actor 64.
typedef struct CONTAINER_ROW
{
    Sint16 type;     // CONTAINER_KIND.
    Sint16 point;    // The scene point it stands on (fdSceneItemFindPos); in
                     // Venus Lighthouse the chest on point 0 is "already open"
                     // until its flag is set.
    Sint16 flags;    // Set once it has been opened; -1 for none.
    Sint16 contents; // The item inside, 0 for none; a Mimic's formation slot; a
                     // Psynergy Stone's number; a tablet's summon.
} CONTAINER_ROW;

// CONTAINER_ROW.contents and FIELD_STATE.scoopedItem: coins rather than an
// item, their count in the bits under it.
#define CONTAINER_COINS           0x8000
// The most treasure spots a scene places, each an actor from
// FIELD_TREASURE_ACTOR on.
#define TREASURE_SPOT_MAX         16
// ACTOR.sceneWord of a treasure spot that stands for a map metatile rather than
// an actor: its metatile is in timer and userValue, and it stands at x and z 0.
#define TREASURE_SPOT_ON_METATILE 0x31415927
// SceneItems: bit 14 marks a scene's header word, its scene number in the bits
// under it; a flag word follows each header.
#define SCENE_ITEMS_HEADER        0x4000

// The chest sprite's animations, shared by targets and treasure spots.
enum
{
    TREASURE_SPOT_CHEST_OPEN          = 2, // standing open
    TREASURE_SPOT_CHEST_OPENING       = 4, // its lid lifting
    TREASURE_SPOT_CHEST_CLOSING       = 5, // closing again on what nobody could
                                           // carry
    TREASURE_SPOT_CHEST_OPENING_EMPTY = 6, // its lid lifting on nothing inside
    TREASURE_SPOT_CHEST_MIMIC         = 7  // jumping up as a mimic
};

// A row of the scenes' encounter rules (SceneEncounterRules): a scene and
// entrance and, while a flag is clear, the encounter zones of its two kinds of
// ground.
typedef struct SCENE_ENCOUNTER_RULE
{
    Sint16 scene;
    Sint16 entrance;   // -1 for any
    Sint16 flags;      // -1 for none; the rule applies while the flag is clear
    Uint8  groundZone; // ordinary ground
    Uint8  secondZone; // MAP_METATILE_SECOND_ZONE metatiles
} SCENE_ENCOUNTER_RULE;

// Internal field-engine tables (field_engine_tables.c, encounter_rules.s,
// encounter_zones.c, music_rules.s, area_name_rules.s, return_rules.s,
// battle_background_rules.c, actor_scripts.c, scene_items.s).
extern const Uint8                FieldExamineCueMessageOffsets[];
extern const SCENE_ENCOUNTER_RULE SceneEncounterRules[];
extern const ENCOUNTER_ZONE       EncounterZones[];
extern const MAP_MUSIC_RULE       SceneMusicRules[];
extern const AREA_NAME_RULE       AreaNameRules[];
extern const Sint16               SceneReturnRules[];
extern const Sint32               SceneBattleBackgroundRules[];
extern const Sint16               EncounterBattleMusic[];
extern const Sint16               HeadingWipeSteps[80];
extern const Sint32               PairTable[2];
extern Sint16                     SceneItems[];

void                              fdClearRequests(void);
Sint32                            fdCountRequests(void);
Sint32     fdEncounterRollMapStep(Uint32 terrain, FIXED steps);
Sint32     fdEncounterRollWorldMap(Sint32 pos, FIXED steps);
void       fdEncounterSelectMapZones(Sint32 useRules);
const CUE *fdFindItemCue(Sint32 item);
Sint32     fdFlagEntriesGetValue(Sint32 flag);
Sint32     fdGetCollisionAheadOfLeader(void);
Sint32     fdGetCollisionUnderLeader(void);
void       fdSetRestartPoint(void);
void       fdUpdateHoverReady(void);
void       fdUpdateWalking(Uint32 layer, FIXED x, FIXED y, FIXED z);
void       fdEffectUpdateDustPuff(ACTOR *particle);
void       fdEffectSpawnDustPuff(ACTOR *src, Sint32 colorMode);
void       fdOverlayCallInit(void);
Sint32     fdEncounterCountStepsAndSelectFormation(Sint32 zone, FIXED steps);
Bool       fdPartyIsInFrontRow(Sint32 owner);
void       fdFadeOverlayDrawMarks(void);
void       fdBlankOverlayDrawMarks(void);
void       fdHeadingWipeTilePixel(Sint32 x, Sint32 y, Uint32 pixel);
void       fdItemDisplayUnused(void);
Bool       fdItemMatchesFilter(Sint32 filter, Sint32 itemId);
Bool       fdPlaceAtEntranceRow(Sint32 findEntrance);
Bool       fdPlaceAtEntrance(void);
void       fdScriptNoOperationHook(void);
void       fdInventoryNoOperationCallback(void);
void       fdInventoryReservedNoOperation(void);
void       fdActorWaitForAnimationEnd(Sint32 actorId, Sint32 animation);
const FIELD_PSYNERGY_REACH *fdGetPsynergyReach(Sint32 id);
void                        fdActorSnapToTerrain(void *actorPtr);
void                        fdActorShakeAngle(Uint32 actorId);
Sint32                      fdEngineReturnZero(void);
void fdCheckExitRegions(FIXED posX, FIXED posY, FIXED posZ);

#endif
