#ifndef ALCHEMY_FLAGS_H
#define ALCHEMY_FLAGS_H

// The game flags: 4096 bits saved with the game (GameFlagBytes) that the story,
// the scenes and the game's own systems set and test. They fall in ranges: the
// party, the summons and the Djinn from 0, the system flags from 0x100, a
// scene's own flags from 0x200 and an area's from 0x300, the shops' stock from
// 0x400, each enemy defeated from 0x600, and the story, The Broken Seal's
// transferred data and the treasure from 0x800 on. A scene names in its own
// file what its scene and area flags hold.

// Set while the party member whose actor id is `actor` (ACTOR_FELIX to
// ACTOR_PIERS, 0 to 3 for Isaac's party) is in the party.
#define FLAG_IN_PARTY(actor)                               (actor)

// Set once the summon tablet of `summon` (SUMMON_ZAGAN to SUMMON_IRIS) has
// taught it: a tablet's flag is its summon's number (SceneItems).
#define FLAG_SUMMON_TABLET(summon)                         (summon)

// The first of the 80 Djinn flags, DJINNI_FLINT's.
#define FLAG_DJINN_FIRST                                   0x30
// Set once the party has `djinni` (djinn_ids.h), whose DJINNI_ID counts from
// FLAG_DJINN_FIRST.
#define FLAG_DJINNI(djinni)                                (FLAG_DJINN_FIRST + (djinni))
// The first of the 80 hiding flags after the Djinn's own, DJINNI_FLINT's.
#define FLAG_DJINN_HIDING_FIRST                            0x80
// Set while `djinni` is hiding, its DJINNI_ID counting from
// FLAG_DJINN_HIDING_FIRST: fdDjinnResolvePending sets it after a lost or fled
// Djinni battle.
#define FLAG_DJINNI_HIDING(djinni)                         (FLAG_DJINN_HIDING_FIRST + (djinni))
// The last of the 96 flags from FLAG_DJINN_HIDING_FIRST that gmArrive clears on
// every arrival: the 80 hiding flags and the 16 after them.
#define FLAG_ARRIVAL_CLEARED_LAST                          0xdf

// Unused: The Broken Seal's flag for its prologue, while Isaac and Garet are
// children. Nothing in this game sets or reads it; the debug battle menu clears
// it.
#define FLAG_CHILDHOOD                                     0x20
// Unused: The Broken Seal's flag for the tunic young Isaac wears. Nothing in
// this game sets it; were it set, World Map actor placements would keep their
// full size (fdScriptSpawnActorTable).
#define FLAG_ISAAC_WEARS_TUNIC                             0x21

// Set as Isaac's party joins Felix's (gmPartyAddIsaacsParty); a file saved
// after it is "Post-Reunion Data" (MsgSavePostReunion).
#define FLAG_REUNION                                       0x22

// The first of the flags that mark each enemy defeated, by enemy id, 0x600 to
// 0x7ff (battle_internal.h's ENEMY_DEFEATED_FLAG): btEnemyRecordDefeat sets
// them, and the monster battles choose only defeated enemies.
#define FLAG_ENEMY_DEFEATED_FIRST                          0x600

// The Broken Seal's clear data, as "Transfer data from Golden Sun" brings it in
// by link or by password (gmDataTransferApply). Set once data was transferred
// by link.
#define FLAG_TRANSFERRED_BY_LINK                           0x2c
// Set once data was transferred by password.
#define FLAG_TRANSFERRED_BY_PASSWORD                       0x2d
// Set once data was transferred, either way.
#define FLAG_DATA_TRANSFERRED                              0x2f

// Set when the Clear scene's "Play on HARD level? (Monsters are stronger)" is
// answered yes (MsgPlayOnHardLevel): outside the monster battles each enemy is
// strengthened as a battle sets it up (btUnitStrengthen).
#define FLAG_HARD_LEVEL                                    0x2e
// The first of the 28 flags of The Broken Seal's Djinn, seven to an element in
// element order: set for each Djinni the transferred data held, or for each
// gmDataTransferGiveDefaultDjinn handed out.
#define FLAG_TRANSFERRED_DJINN_FIRST                       0x800
// The Broken Seal's Djinn of each element.
#define TRANSFERRED_DJINN_PER_ELEMENT                      7
// The six flags gmDataTransferApply copies from The Broken Seal's
// (DataTransferFlags), named for those.
#define FLAG_TRANSFERRED_DODONPA_LOCKED_UP                 0x820
#define FLAG_TRANSFERRED_WON_COLOSSO                       0x821
// The opposite of The Broken Seal's FLAG_HSU_RESCUED_WITHOUT_PARTY: set when
// that was clear, so Isaac saved Hsu himself, whom this game's text calls
// Ulmuch ("He helped Ulmuch. Ulmuch was trapped, but Isaac saved him."); only
// then does Feizhi come to Champa looking for Isaac.
#define FLAG_TRANSFERRED_ISAAC_SAVED_ULMUCH                0x822
#define FLAG_TRANSFERRED_VISITED_SICK_DORA                 0x824
#define FLAG_TRANSFERRED_VAULT_WARNED_OF_ESCAPED_THIEVES   0x825
// How many flags DataTransferFlags lists.
#define TRANSFERRED_FLAG_COUNT                             6
// Flags of The Broken Seal's save, by its own names and numbers:
// gmDataTransferApply reads them (DataTransferFlags), and the Clear scene sets
// them from a password (ClearImportedFlags).
#define FLAG_BROKEN_SEAL_VISITED_SICK_DORA                 0x81e
#define FLAG_BROKEN_SEAL_VAULT_WARNED_OF_ESCAPED_THIEVES   0x868
#define FLAG_BROKEN_SEAL_HSU_RESCUED_WITHOUT_PARTY         0x8b3
#define FLAG_BROKEN_SEAL_CROSSBONE_ISLE_DEADBEARD_DEFEATED 0x8d1
#define FLAG_BROKEN_SEAL_DODONPA_LOCKED_UP                 0x941
#define FLAG_BROKEN_SEAL_WON_COLOSSO                       0x951

// The system flags: what the field, battles and menus keep about their own
// working, shared with the scenes that set or test them, rather than the
// story's progress.
#define FLAG_SYSTEM_FIRST                                  0x100
// The last of the 256 system flags.
#define FLAG_SYSTEM_LAST                                   0x1ff
// The next scene change is silent: the scene loader clears it in place of
// playing its sound, once.
#define FLAG_SKIP_SCENE_CHANGE_SOUND                       0x101
// Set as a battle starts, cleared as a field scene starts.
#define FLAG_IN_BATTLE                                     0x103
// Set while the field engine handles its requests, and cleared while the party
// walks (fdEngineRun).
#define FLAG_FIELD_HANDLING_REQUESTS                       0x104
// Set while the field menu is open; scenes hold their moving actors still.
#define FLAG_MENU_OPEN                                     0x106
// While set, opening the field menu or pressing a shortcut raises the scene's
// menu cue instead.
#define FLAG_MENUS_RAISE_CUE                               0x107
// Set while a field Psynergy's tint holds the palettes, from
// fdStartColorTransition until fdStartPaletteTransition.
#define FLAG_PSYNERGY_TINTED                               0x108
// The next field scene starts where the party was, as after a battle: the
// scene's flags are not reset, the actors come back from their snapshot, and
// the music saved in MainRoutineStateWork.returnMusic resumes if there is one
// (a random battle clears it, so the scene's own music plays). fdEngineRun
// clears it once the scene starts.
#define FLAG_KEEP_PARTY_POSITION                           0x109
// Sunshine the blacksmith forges for the party: Yallam sets it while the party
// carries a rusty weapon or a forging material, and keeps it while he works or
// his wife holds what he made.
#define FLAG_FORGE_OPEN                                    0x10f
// Each lighthouse's scenes set its flag on every arrival, and gmArrive clears
// all four when the party enters another area, so a flag is set only while the
// party is inside.
#define FLAG_IN_VENUS_LIGHTHOUSE                           0x110
#define FLAG_IN_MERCURY_LIGHTHOUSE                         0x111
#define FLAG_IN_MARS_LIGHTHOUSE                            0x112
#define FLAG_IN_JUPITER_LIGHTHOUSE                         0x113
// The next scene keeps the music that is playing; main_routine.c clears
// FLAG_KEEP_MUSIC_ONCE as it does, and leaves FLAG_KEEP_MUSIC_HELD set.
#define FLAG_KEEP_MUSIC_ONCE                               0x11a
// As FLAG_KEEP_MUSIC_ONCE, for as long as it is set.
#define FLAG_KEEP_MUSIC_HELD                               0x11b
// The current scene is not the World Map.
#define FLAG_WORLD_MAP_LEFT                                0x11c
// The leader stands in the corner of the World Map that the map screen leaves
// out (fdMapScreenGetLeaderPoint): "This place doesn't seem to appear on the
// map..."
#define FLAG_LEADER_OFF_MAP_SCREEN                         0x11e
// The leader left through an EXIT_STYLE_STAIRS_UP exit; the next scene plays
// the leader's arrival, unless its setup clears this first.
#define FLAG_ARRIVAL_STAIRS_UP                             0x120
// As FLAG_ARRIVAL_STAIRS_UP, for an EXIT_STYLE_STAIRS_DOWN exit.
#define FLAG_ARRIVAL_STAIRS_DOWN                           0x121
// The leader falls into the next scene from above, as after jumping down a
// ledge into it.
#define FLAG_ARRIVE_FALLING                                0x122
// The party is in a town; the scene loader sets and clears it.
#define FLAG_IN_TOWN                                       0x123
// The scene shows its area's name once it is on screen; entering a new area
// sets it.
#define FLAG_SHOW_AREA_NAME                                0x12f
// The file was loaded to restart at its last Sanctum.
#define FLAG_SAVE_RESTARTED_AT_SANCTUM                     0x13e
// The file was recovered at its last Sanctum.
#define FLAG_SAVE_RECOVERED_AT_SANCTUM                     0x13f
// Play the kind's usual cast: the caster's glow, animation and sound
// (fdPsynergyStartCast). fdUsePsynergy sets it for each use and clears it when
// the after cue plays its own cast.
#define FLAG_PLAY_PSYNERGY_CAST                            0x140
// Aim the field Psynergy at the actor ahead rather than run the kind's
// untargeted body; fdUsePsynergy keeps it set only when a cue applies to what
// the leader faces.
#define FLAG_PSYNERGY_TARGET                               0x141
// Set before the party acts on the field; still set afterwards, nothing came of
// it and the game says so. A script that acts clears it.
#define FLAG_NOTHING_HAPPENS                               0x142
// The item just used is removed afterwards.
#define FLAG_ITEM_USED_UP                                  0x143
// Retreat is blocked, whether cast or used from an item; the scenes that forbid
// Retreat set it.
#define FLAG_RETREAT_BLOCKED                               0x144
// The Psynergy comes from an item.
#define FLAG_PSYNERGY_FROM_ITEM                            0x145
// While set, the keys that end Sand do nothing (fdSandCheckEndKeys): Ankohl
// Ruins sets it as the great face's raft passes rows 31 to 35, and clears it at
// row 37; gmArrive clears it on every arrival.
#define FLAG_SAND_CANNOT_END                               0x146
// Set while the flying ship hovers on the World Map: Hover cast aboard it sets
// it, the ship takes off and the World Map announces "Hover"
// (scWorldMapSetUpFlyingShip); taking off with the dash keys clears it.
#define FLAG_SHIP_HOVERING                                 0x147
// While set, a field Psynergy fades toward FieldPsynergyCastColors[n]
// (PSYNERGY_TINT) in place of its own tint; of several set, the highest n wins
// (fdPsynergyFadeToCastColor).
#define FLAG_PSYNERGY_TINT(n)                              (0x148 + (n))
// Set while Start is pressed in the Psynergy menu, which ends its waits.
#define FLAG_MENU_START_PRESSED                            0x150
// Set while the item menu's info window holds a message mnItemMenuShowMessage
// left there; the item and Psynergy menus then leave the window be once and
// clear it, in place of drawing the selection's description.
#define FLAG_INFO_WINDOW_HOLDS_MESSAGE                     0x151
// Holds the field's palette blend still while a menu is open.
#define FLAG_PALETTE_BLEND_HELD                            0x152
// Encounters are rolled even where FLAG_NO_ENCOUNTERS,
// FLAG_NO_ENCOUNTERS_IN_AREA, a zone of 0 or Cloak would stop them
// (fdEncounterCountStepsAndSelectFormation).
#define FLAG_IGNORE_ENCOUNTER_CHECKS                       0x15f
// No random encounters while set (fdEncounterCountStepsAndSelectFormation).
#define FLAG_NO_ENCOUNTERS                                 0x160
// No random battles until the party enters another area; gmArrive clears it
// with a new area.
#define FLAG_NO_ENCOUNTERS_IN_AREA                         0x161
// Set before every debug battle.
#define FLAG_DEBUG_BATTLE                                  0x162
// In debug mode, steps on the field are not processed.
#define FLAG_DEBUG_STEPS_OFF                               0x163
// Holds the field's weather still, its particles and its next burst, while a
// menu is open.
#define FLAG_WEATHER_HELD                                  0x166
// Set while the Lure Cap is worn: random encounters come twice as fast.
#define FLAG_LURE_CAP                                      0x167
// Auto battle: every living unit, party and enemies, makes a plain attack each
// turn with no command menu; the debug battle menu sets it.
#define FLAG_AUTO_BATTLE                                   0x16a
// Set while the commands are chosen.
#define FLAG_CHOOSING_COMMANDS                             0x16b
// The next battle is a link battle.
#define FLAG_LINK_BATTLE                                   0x16c
// In debug mode, with it set, holding R as an action is planned defeats every
// enemy, and R with Select the party (btActionRunBuild).
#define FLAG_DEBUG_BATTLE_KEYS                             0x16d
// The Djinn lesson: its battle and the parts of it the Djinn menu plays.
#define FLAG_DJINN_LESSON                                  0x16e
// With FLAG_DJINN_LESSON set, this and FLAG_DJINN_LESSON_PART_B choose the part
// of the lesson the Djinn menu plays.
#define FLAG_DJINN_LESSON_PART_A                           0x16f
#define FLAG_DJINN_LESSON_PART_B                           0x171
// The next layout keeps the palette and tiles already loaded, once
// (fdMapGridLoadMap).
#define FLAG_KEEP_LAYER_GRAPHICS                           0x170
// A linked battle has been arranged in the Battle Arena, with FLAG_LINK_BATTLE:
// only the first three party members take part.
#define FLAG_LINK_BATTLE_ARRANGED                          0x172
// A battle against monsters with formations matched to the party's level, and
// no spoils.
#define FLAG_MONSTER_BATTLE                                0x173
// Lets the monster battles choose enemies above level 3 the party has never
// defeated.
#define FLAG_MONSTER_BATTLE_ANY_ENEMY                      0x174
// Set when Up is held as Echo's Djinn lesson begins on the World Map: the
// lesson then takes its second set of messages, opening "You look like you
// already know a little about us, huh?" (MsgDjinnGiveTutorialB and its kin).
#define FLAG_ALREADY_KNOWS_DJINN                           0x175
// Set while the party sails the ship on the World Map: world_map.c sets it as
// the party boards, and the main routine keeps it while an actor other than the
// leader is the one scripts control (MAIN_ROUTINE_STATE.ownerOverride). The
// World Map takes MUS_TO_THE_OPEN_SEA while it is set.
#define FLAG_SAILING                                       0x176
// While set, the save screen refuses to save with "Cannot save here".
#define FLAG_CANNOT_SAVE_HERE                              0x17c
// While set, the save screen refuses to save with "This is no place for that!":
// the scenes set it while the party rides a moving platform, lift or raft.
#define FLAG_NO_PLACE_TO_SAVE                              0x17d
// Set when the cleared game's link lobby goes to the Battle Arena: there the
// Pause menu offers only Change settings; gmArrive clears it.
#define FLAG_IN_BATTLE_ARENA                               0x17e
// With it set, holding B on the World Map moves the party at 4 pixels a tick.
// Nothing in the game sets it.
#define FLAG_FAST_WALK                                     0x17f

// A scene's own flags, cleared on every ordinary entry (gmArrive): puzzles
// reset when the party walks back in.
#define FLAG_SCENE_TEMP_FIRST                              0x200
// Scene flag n, from 0x00 to 0xff: a scene says beside its uses what each one
// holds there.
#define FLAG_SCENE_TEMP(n)                                 (FLAG_SCENE_TEMP_FIRST + (n))
// The last of the scene's 256 flags.
#define FLAG_SCENE_TEMP_LAST                               0x2ff
// An area's flags, kept while the party moves between the scenes of one area
// and cleared when it enters another. Each area uses the numbers for its own,
// so the scenes name them.
#define FLAG_AREA_TEMP_FIRST                               0x300
// Area flag n, from 0x00 to 0xff: a scene says beside its uses what each one
// holds there.
#define FLAG_AREA_TEMP(n)                                  (FLAG_AREA_TEMP_FIRST + (n))
// The last of the area's 256 flags.
#define FLAG_AREA_TEMP_LAST                                0x3ff
// Set by the battle when a linked battle broke off (btRun), so the link lobby
// reports the link lost instead of a win. It is the lowest bit of the byte the
// lobby counts a monster series' victories in
// (FLAG_LINK_LOBBY_MONSTER_VICTORIES).
#define FLAG_LINK_BATTLE_BROKE                             0x3e8
// Two of the area flags' bytes, read and written eight flags at a time. The
// number of party members the linked opponent sent, stored by the link lobby.
#define FLAG_LINK_PARTY_COUNT                              0x3f0
// The Battle Arena's monster series: the level bonus battle_formation.c adds to
// each next monster's level, which the lobby raises as the series is won and
// sets to -1 between series.
#define FLAG_MONSTER_BATTLE_WINS                           0x3f8

// Set as Madra's gate guards let the party through (scMadraInspectPartyAtGate,
// "You there! Hold your ground!"); then the worker no longer blocks the hole
// into the catacombs and Daila skips Alex's script.
#define FLAG_MADRA_GATE_INSPECTED                          0x910
// Set at the end of the jail scene where Piers wards off his interrogator with
// Frost (scMadraRoomsShinAngersPiers); then the two witnesses of the ice stand
// outside the jail and the lady can grant passage to Osenia.
#define FLAG_PIERS_INTERROGATED                            0x911
// Set as the lady grants passage over the drawbridge ("Then I hereby grant my
// permission to these four travelers!"); the drawbridge guards let the party by
// once it is set.
#define FLAG_OSENIA_PASSAGE_GRANTED                        0x913
// Set as Madra's mayor gives Felix the Cyclone Chip, the reward he promised for
// the help with the boat.
#define FLAG_MADRA_CYCLONE_CHIP_GIVEN                      0x918
// Set while the Trial Road holds the party's equipment, from the race's start
// (gmInventorySnapshotSave) to its end (gmInventorySnapshotRestore), as the
// chests take the items the party puts in them ("place items in these chests");
// the Trial Road's music rule and its cues test it.
#define FLAG_TRIAL_ROAD_HOLDS_EQUIPMENT                    0x9ff
// The ten items of the Trial Road's stages (SCENE_TRIAL_ROAD_STAGES in
// scene_items.s), set as each is taken; gmInventorySnapshotSave clears them as
// a race starts, so that every race finds them again.
#define FLAG_TRIAL_ROAD_STAGE_ITEM_FIRST                   0xe50
#define FLAG_TRIAL_ROAD_STAGE_ITEM_LAST                    0xe59
// Set once Sheba's Whirlwind has made the sand vanish from the purple rock in
// Shaman Village, Moapa's first test ("The sand vanished!").
#define FLAG_SHAMAN_VILLAGE_SAND_CLEARED                   0x94c
// Set as Moapa comes out of his cabin in Shaman Village to meet the party.
#define FLAG_SHAMAN_VILLAGE_MOAPA_MET                      0x94f
// Set once the party has shown Moapa the Shaman's Rod.
#define FLAG_SHAMAN_VILLAGE_SHAMANS_ROD_SHOWN              0x9e1
// Set as the party comes back from beating Moapa on the Trial Road; Shaman
// Village's inn and sanctum serve the party from then on.
#define FLAG_MOAPA_BEATEN                                  0x9fe

// Set once the old werewolf of Garoh's inn has asked the party whether they
// learned Reveal; he then only sighs about his wasted years.
#define FLAG_GAROH_ASKED_ABOUT_REVEAL                      0x91a
// Set as the party wakes at Garoh's inn after the night with Maha
// (scGarohRoomsWakeAtInn): from then on it is day in Garoh and its people no
// longer hide that they are werewolves.
#define FLAG_GAROH_SECRET_SHARED                           0x91b

// Set while it is night in Garoh: its scenes fade the palette to night and play
// a howl every 1,024 ticks, and its inn shows its night layers. The party walks
// into the night as it climbs to the village, and the morning after the night
// with Maha (FLAG_GAROH_SECRET_SHARED) clears it.
#define FLAG_GAROH_NIGHT                                   0x310

// Set as Briggs sails from Alhafra in the boat he bought with the Ankohl
// jewels, leaving the party on the shore; from then on Champa is fed and talks
// of his return.
#define FLAG_BRIGGS_SAILED_FROM_ALHAFRA                    0x97f

// The first of four flags, one for each patch of overgrowth in the Apojii
// Islands' cave that Whirlwind has blown away, by its placed actor id.
#define FLAG_APOJII_CAVE_FOLIAGE_FIRST                     0x8e9
#define FLAG_APOJII_CAVE_FOLIAGE_BLOWN(actor)                                  \
    (FLAG_APOJII_CAVE_FOLIAGE_FIRST - ACTOR_FIRST_PLACED + (actor))

// Set as the mayor of Madra arrives on the ship at Alhafra's eastern harbour,
// or once the party has fought Briggs there.
#define FLAG_MAYOR_ARRIVED_AT_THE_SHIP                 0x8aa
// Set as Briggs is caught on the boat he bought at Alhafra; the town then
// thanks the party and talks of pirates.
#define FLAG_BRIGGS_CAUGHT                             0x8ab
// Set as Chaucha and Eoleo leave the jail after visiting Briggs.
#define FLAG_FAMILY_VISITED_BRIGGS                     0x8bd
// Set as Felix comes upon the four Kibombo warriors in their hideout in the
// Gondowan Cliffs; back in Madra, Felix is asked "It was them, wasn't it?"
#define FLAG_KIBOMBO_WARRIORS_FOUND                    0x98f
// Set as the crew sights Menardi's ship from the Lemurian ship's deck
// (scLemurianShipDeckSightMenardisShip), at once there if the message of the
// Gabomba was carried first, or as Karst leaves Madra after coming to find the
// party there; the deck's sighting then runs no more.
#define FLAG_MENARDIS_SHIP_SEEN                        0x980
// Set as Piers tells Felix in Madra that they will sail for the Eastern Sea in
// his ship, or as the party reaches his ship from the Lemurian ship's deck;
// Kraden's farewell in Madra is shorter after it.
#define FLAG_PIERS_SETTING_SAIL                        0x981
// Set once the party has said its farewells in Madra and gathered to leave;
// Karst then comes into the town, and the deck's departure runs no more.
#define FLAG_MADRA_FAREWELL_SAID                       0x989
// Set once Burst has broken the last block on the Alhafran boat's mast, so the
// mast is ready for repairs; the town then wonders whether Briggs was a pirate
// at all.
#define FLAG_ALHAFRA_MAST_CLEARED                      0x8a7
// Set as Alex greets the party at Alhafra's inn.
#define FLAG_ALHAFRA_MET_ALEX                          0x8b2
// Set as Alex meets the party again by Obaba's cliff in Champa ("I see you've
// caught up with me again", MsgChampaISeeYouveCaughtUp); Alhafra's inn is
// without him from then on ("That cute boy next door left already").
#define FLAG_CHAMPA_MET_ALEX                           0x971
// Set as the party from Madra, its mayor among them, reaches Alhafra across the
// Yampi Desert.
#define FLAG_ALHAFRA_MADRANS_ARRIVED                   0x8b3
// Set as Alhafra's sailboat leaves its harbour, with
// FLAG_BRIGGS_SAILED_FROM_ALHAFRA; the town then mourns its only ship.
#define FLAG_ALHAFRA_SHIP_GONE                         0x90f
// Set as Alhafra's inn tells that someone named Isaac picked Crossbone Isle
// clean, which it tells only while FLAG_ISAAC_CLEARED_CROSSBONE_ISLE is set.
#define FLAG_ALHAFRA_HEARD_OF_CROSSBONE_ISLE           0x903
// Copied from The Broken Seal's FLAG_CROSSBONE_ISLE_DEADBEARD_DEFEATED by
// gmDataTransferApply: Isaac beat Deadbeard on the Pirate Ship. Alhafra's inn
// tells of Isaac picking Crossbone Isle clean only while it is set.
#define FLAG_ISAAC_CLEARED_CROSSBONE_ISLE              0x823

// Set as the Great Serpent of Mikage is slain in Gaia Rock; Izumo then
// celebrates and takes its tables for after.
#define FLAG_SERPENT_SLAIN                             0x927
// Set once Izumo has recognized the party as the warriors who slew the serpent
// (scIzumoRoomsRecognizeTheHeroes).
#define FLAG_IZUMO_RECOGNIZED_THE_HEROES               0x928
// Set once the party has given Lady Uzume the dancing doll of Mt. Mikage
// (scIzumoRoomsGiveUzumeTheDoll).
#define FLAG_UZUME_HAS_THE_DOLL                        0x92c

// Set as the party throws the boy Tavi the rope at the Shrine of the Sea God;
// Daila's houses then take their later tables.
#define FLAG_TAVI_RESCUED                              0x873

// Set as Move sends the stump on the Gondowan Cliffs leaping into the stream,
// where it stands as a step.
#define FLAG_GONDOWAN_CLIFFS_STUMP_IN_WATER            0x884
// Set as Whirlwind blows away the weeds before the cave of Kibombo warriors.
#define FLAG_GONDOWAN_CLIFFS_WEEDS_BLOWN               0x885
// Set as Scoop digs up the geyser in the yellow sand.
#define FLAG_GONDOWAN_CLIFFS_GEYSER_DUG                0x886
// Set once the leader takes the Lemurian Ship's tiller: the ship can sail, the
// world map marks its mooring and the party comes back to it there.
#define FLAG_SHIP_CAN_SAIL                             0x8de
// Set as Grind breaks up the rock that blocks the way south.
#define FLAG_GONDOWAN_CLIFFS_ROCK_GROUND               0x8e6

// Set once the pillar inside Jupiter Lighthouse's main gates stands on the
// button beside them: the gates stay open.
#define FLAG_JUPITER_LIGHTHOUSE_GATES_PILLAR_PLACED    0xa01

// The Gabomba ceremony at Kibombo: FLAG_GABOMBA_CEREMONY_UNDER_WAY is set as it
// begins (the music rules play its music while set) and cleared once the
// message is carried; the others are set as each step happens.
#define FLAG_GABOMBA_CEREMONY_UNDER_WAY                0x8f2
#define FLAG_GABOMBA_RESPONDED                         0x8fb
#define FLAG_GABOMBA_CEREMONY_ENDED                    0x8ef
#define FLAG_AKAFUBU_OFFERED_HELP                      0x8fd
// Set as Felix carries the message of the Gabomba to Akafubu after the ceremony
// at the Gabomba Statue; Madra, Alhafra and the Kibombo then speak of the raids
// and the Black Crystal.
#define FLAG_GABOMBA_MESSAGE_CARRIED                   0x8ff
// Set as Felix's party first meets Piers in Kibombo (scKibomboMeetPiers);
// Jenna, Sheba and Kraden then stand at Gondowan Cliffs' hideout.
#define FLAG_KIBOMBO_PIERS_MET                         0x8f3
// Set as the Gabomba's charges drive the party back from the statue, cleared as
// Akafubu ends the ceremony; while it is set the music rules choose silence for
// their groups 31 and 32 (music_rules.s).
#define FLAG_GABOMBA_MUSIC_SILENCED                    0x8f7
// Set as the ceremony sends the party back to Kibombo; the Gabomba Statue's
// eyes room reads it once and clears it.
#define FLAG_GABOMBA_BACK_FROM_CEREMONY                0x8fc
// Where Retreat takes the party from the Gabomba Statue's lower rooms: set as
// it comes in to the entrance from outside (FLAG_GABOMBA_RETREAT_TO_ENTRANCE)
// or to the idol's chamber by its third entrance
// (FLAG_GABOMBA_RETREAT_TO_IDOL), each clearing the other.
#define FLAG_GABOMBA_RETREAT_TO_ENTRANCE               0xa27
#define FLAG_GABOMBA_RETREAT_TO_IDOL                   0xa28
// Set while Kibombo is shown at its ceremony night (scKibomboInitCeremony),
// cleared by day and once the message is carried: the houses' and the statue's
// exits lead to KibomboCeremony while it is set.
#define FLAG_KIBOMBO_AT_CEREMONY                       0x86b

// Set as the party sets out on the ship Hamma gave wings to at Atteka Inlet:
// from then on the ship flies, with no encounters at sea.
#define FLAG_SHIP_FLIES                                0x8df
// Set once the winged ship has first taken off from the World Map
// (scWorldMapTakeOff).
#define FLAG_SHIP_TOOK_OFF                             0xa78

// Set once the pillar on the floor below Jupiter Lighthouse's aerie stands on
// the button by its door: the door stays open, a shortcut.
#define FLAG_JUPITER_LIGHTHOUSE_SHORTCUT_PILLAR_PLACED 0xa19

// Set as Hover cast on the raised platform in Jupiter Lighthouse wakes the
// lighthouse: its hover platforms and blocks rise in every room.
#define FLAG_JUPITER_LIGHTHOUSE_ACTIVATED              0xa00

// Set as the left tower's archer statue shoots its arrow at the left angel on
// Jupiter Lighthouse's aerie, which starts to lift its half of the lid.
#define FLAG_JUPITER_LIGHTHOUSE_LEFT_ANGEL_SHOT        0xa0a
// The same for the right tower's archer and the right angel.
#define FLAG_JUPITER_LIGHTHOUSE_RIGHT_ANGEL_SHOT       0xa0b
// Set once both angels are shot and the lid is off the well on Jupiter
// Lighthouse's aerie, where Isaac's party is found.
#define FLAG_JUPITER_LIGHTHOUSE_LID_LIFTED             0xa1f
// Set as the party comes out by the aerie to watch Karst and Agatio fight Isaac
// and Ivan; cleared once the two have fallen.
#define FLAG_JUPITER_LIGHTHOUSE_FIGHT_WATCHED          0xa24
// Set as Alex stops the party on its way to the fight and heals it; while set
// there are no encounters and Retreat is blocked.
#define FLAG_JUPITER_LIGHTHOUSE_ALEX_HEALED_THE_PARTY  0xa25
// Set once Isaac and Ivan have fallen to Karst and Agatio and gone up to the
// aerie, where the two wait for Felix.
#define FLAG_ISAAC_AND_IVAN_FELL                       0xa23
// Set as the Jupiter Star lights the beacon; Contigo's people speak of it.
#define FLAG_JUPITER_BEACON_LIT                        0xa21
// Set in the Mars Lighthouse's aerie as the talk after the Doom Dragon's battle
// ends, just before the voice asks for the Mars Star; Prox's people say "only
// Mars Lighthouse still needs lighting" while it is clear and thank the party
// for lighting the beacon once it is set.
#define FLAG_MARS_BEACON_LIT                           0xa3d
// Set as the party leaves the Mercury Lighthouse at the end: the beacon's fire
// burns at the aerie from then on.
#define FLAG_MARS_BEACON_BURNING                       0xa3c
// Set in the dragon hall once the Mars Star is set in the statue's face: the
// lighthouse turns to fire and its ice is gone, and battles there take the
// dragon hall's backdrop A in place of B.
#define FLAG_MARS_LIGHTHOUSE_THAWED                    0xa30
// Set as the party, back in Prox, overhears the two warriors who could not find
// Felix's parents to set them free, as Puelle ordered.
#define FLAG_HEARD_OF_PARENTS                          0x9c0
// Set once Puelle has told the clan he is going to the lighthouse and they have
// begged him to let them go in his stead.
#define FLAG_CLAN_SPOKE_OF_LIGHTHOUSE                  0x9c1
// Set once the party has met Puelle, the chieftain of Prox.
#define FLAG_MET_PUELLE                                0x9c2
// Set after the ending, once the clan in Prox's houses has thanked the party
// for lighting the fires of the lighthouse beacon.
#define FLAG_THANKED_FOR_BEACON                        0x9c5
// Set at the end of the reunion in Contigo, where the two parties hear what
// happened on Mt. Aleph; the shipwrights at Atteka Inlet then wait with the
// wings.
#define FLAG_REUNION_AT_CONTIGO                        0x9d0

// Set once Felix has woken on Idejima's shore.
#define FLAG_IDEJIMA_FELIX_WOKE                        0x844
// Set as Kraden, Jenna and Sheba, each in turn, join Felix on Idejima.
#define FLAG_IDEJIMA_KRADEN_JOINED                     0x863
#define FLAG_IDEJIMA_JENNA_JOINED                      0x864
#define FLAG_IDEJIMA_SHEBA_JOINED                      0x865
// Set once the party has wondered where Alex has gone.
#define FLAG_IDEJIMA_ASKED_WHERE_ALEX_WENT             0x867

// Set once the villager at Daila's west edge has asked whether the party has
// been there before.
#define FLAG_DAILA_ASKED_IF_BEEN_BEFORE                0x843
// Set as Alex leaves Daila for Madra.
#define FLAG_DAILA_MET_ALEX                            0x84b
// Daila's area flag: set as Scoop digs up the Psy Crystal under its puddle, and
// cleared once the party enters another area. That the crystal was taken is
// kept by its SceneItems row's flag, 0xf5e.
#define FLAG_DAILA_PSY_CRYSTAL_DUG                     FLAG_AREA_TEMP(0x00)
// Set once the healer of Daila's Sanctum has sent the party to Master Poi;
// after that the Sanctum serves them across its counter.
#define FLAG_DAILA_HEALER_SENT_TO_POI                  0x847
// Set once the party has taken the Sea God's Tear from Daila's sanctuary.
#define FLAG_SEA_GODS_TEAR_TAKEN                       0xa20
// Set once the party has taken what Cyclone uncovers in Izumo's bushes: an
// Antidote at each of the first two spots, a Lucky Medal at the third.
#define FLAG_IZUMO_FIRST_ANTIDOTE                      0xf9f
#define FLAG_IZUMO_SECOND_ANTIDOTE                     0xfa0
#define FLAG_IZUMO_LUCKY_MEDAL                         0xfa1
// Set once the party has taken the Mint Cyclone uncovers in the grass before
// Jupiter Lighthouse.
#define FLAG_JUPITER_LIGHTHOUSE_MINT                   0xfe2
// Set once the party has taken the Burst Brooch in Tundaria Tower; after that,
// searching the crystal round the Center Prong opens the field menu.
#define FLAG_TUNDARIA_TOWER_BURST_BROOCH               0x949
// Set once the party has taken the Center Prong from Tundaria Tower.
#define FLAG_CENTER_PRONG_TAKEN                        0x945
// Set once the party has found the Cloud Brand in Gaia Rock.
#define FLAG_CLOUD_BRAND_FOUND                         0xe41
// Set once the party has taken the Dancing Idol from Gaia Rock's altar.
#define FLAG_DANCING_IDOL_TAKEN                        0xf74
// Set once the party has taken the Mint Cyclone uncovers in the bushes by the
// Gabomba Catacombs' statue.
#define FLAG_GABOMBA_CATACOMBS_MINT_TAKEN              0xf53
// Set once the party has taken the Tomegathericon from the seated idol of the
// Gabomba Catacombs.
#define FLAG_TOMEGATHERICON_TAKEN                      0xf93
// Set once the party has taken the Bramble Seed in Contigo's bushes.
#define FLAG_CONTIGO_BRAMBLE_SEED_TAKEN                0xfc7
// Set once the party has caught Kalt Island's Apple.
#define FLAG_KALT_ISLAND_APPLE_TAKEN                   0xf5d
// Set once the party has dug up the Hard Nut at Lemuria's fifth soft spot.
#define FLAG_LEMURIA_HARD_NUT_DUG                      0xfbb
// Set once the party has dug up the Golem Core under Loho's rock.
#define FLAG_LOHO_GOLEM_CORE_DUG                       0xff7

// The flag a row of the stock table adds to: that shop's artifacts are in
// stock, for the shop counter's Artifacts list.
#define FLAG_SHOP_ARTIFACTS_STOCKED                    0x400

// The Mad Plants hidden in bushes, one flag each, set once it is beaten, in the
// order of their battles in ENCOUNTER_ZONE_MAD_PLANTS: the Gabomba Catacombs'
// (0), Taopo Swamp's, Gaia Rock's, Jupiter Lighthouse's and Trial Road's (4).
#define FLAG_MAD_PLANT_FIRST                           0x9b5
#define FLAG_MAD_PLANT(n)                              (FLAG_MAD_PLANT_FIRST + (n))

// Set as the World Map delivers Loho's cannon to the ship
// (scWorldMapDeliverLohoCannon), and by the Northern Reaches' entrance 90;
// Loho, Atteka Inlet and the Lemurian dock then place the cannon aboard.
#define FLAG_SHIP_CARRIES_CANNON                       0x90a
// Set as Loho's cannon, loaded with the Magma Ball, breaches the ancient wall
// (scLohoFireCannon); the miners then give the party the cannon, and the next
// arrival on the World Map at Loho delivers it to the ship.
#define FLAG_LOHO_WALL_BREACHED                        0xa5f
// Set as the first Lucky Medal to land in the middle of Lemuria's spring wins
// the summon Eclipse (scLemuriaSpringGivePrize).
#define FLAG_LEMURIA_SPRING_ECLIPSE_WON                0x90b
// Set as the ship reaches Lemuria's harbour (Lemuria's entrance).
#define FLAG_LEMURIA_REACHED                           0x907
// Set while the party last came by Lemuria's other way in: leaving Lemuria's
// entrance by its fifth exit, or coming into Ancient Lemuria by its entrances
// 1, 4 or 5; Lemuria's dock then leads there.
#define FLAG_LEMURIA_OTHER_WAY_IN                      0x960
// Set as Piers, now in the party, comes back aboard: "At last, I'm back on my
// ship."; the cabin door then opens.
#define FLAG_PIERS_BACK_ON_HIS_SHIP                    0x985
// Set as Kraden, tired of waiting on the deck, goes to find a ship the party
// can use.
#define FLAG_KRADEN_WENT_TO_FIND_A_SHIP                0x988
// Set as the parties, reunited at Atteka Inlet (or Contigo), set out on the
// winged ship.
#define FLAG_SET_OUT_WITH_WINGS                        0x9b2
// Set once the Serpent is slain, as Susa by Gaia Rock's cave mouth asks whether
// Felix will tell Kushinada (scGaiaRockSusaAsksAboutTheSerpent), or as the
// party leaves Gaia Rock for the World Map; his talk then asks again and his
// Mind Read is "Kushinada's safe... She's safe!".
#define FLAG_SUSA_ASKED_ABOUT_THE_SERPENT              0x9ab
// Set as Jenna says "They're waiting for us. Let's go to Contigo." on the World
// Map, once the Jupiter beacon is lit.
#define FLAG_JENNA_POINTED_TO_CONTIGO                  0x9b3
// Set as the ship comes into Atteka Inlet's harbour, cleared on landing at
// Lemuria: while it is set the Lemurian Ship blocks retreat and its first exit
// leads to Atteka Inlet rather than Lemuria's dock.
#define FLAG_SHIP_AT_ATTEKA_INLET                      0x9b4
// Set as the Sea of Time calms after Poseidon is beaten (scSeaOfTimeOpen); the
// way to Lemuria follows it, and Naribwe's fortune teller then sees "None in
// the eastern world can stand against the power you possess."
#define FLAG_SEA_OF_TIME_OPENED                        0x940
// Set in Eastern Alhafra once its workers have told the mayor; Naribwe's
// fortune teller then sends the party to the village on the eastern shore.
#define FLAG_WORKERS_TOLD_MAYOR                        0x905
// Set as Piers leaves the party to visit his mother's grave
// (scLemuriaRoomsLeavePiersToMourn); Lemuria reads it too.
#define FLAG_PIERS_AT_MOTHERS_GRAVE                    0x966
// Set as Lunpa comes to meet the party at the foot of his stairs
// (scLemuriaRoomsMeetLunpa); Lemuria reads it too.
#define FLAG_MET_LUNPA                                 0x969
// Set as the guard takes Felix in to King Hydros and his council; Lemuria's
// palace door is then locked while the senate meets.
#define FLAG_MET_KING_HYDROS                           0x96a
// Set with FLAG_MET_KING_HYDROS; Lemuria's entrance clears it when Sheba asks
// Piers his age.
#define FLAG_SHEBA_TO_ASK_PIERS_AGE                    0x96b
// Which of its three ways in from the World Map the party last took into the
// Yampi Desert, by the entrance, sand slides and south exit rooms
// (yampi_desert.c); outside the Japanese edition, Retreat from the cave below
// the sand slides room leads back there.
#define FLAG_YAMPI_DESERT_ENTERED_BY_ENTRANCE          0xa29
#define FLAG_YAMPI_DESERT_ENTERED_BY_SAND_SLIDES       0xa2a
#define FLAG_YAMPI_DESERT_ENTERED_BY_SOUTH_EXIT        0xa2b
// Yallam's hidden Nut, uncovered with Cyclone.
#define FLAG_YALLAM_NUT                                0xf60
// Yallam's hidden Antidote, uncovered with Cyclone.
#define FLAG_YALLAM_ANTIDOTE                           0xf62
// Set in Madra as Karst comes in (scMadraMeetKarst) once
// FLAG_TRANSFERRED_VAULT_WARNED_OF_ESCAPED_THIEVES (or the flag after it, which
// nothing sets) is; the bandit and his two thieves from Vault then wait on the
// World Map, and their battle clears it.
#define FLAG_BANDIT_ON_WORLD_MAP                       0xa76
// Set while the Golden Boots are shown on the World Map
// (scWorldMapShowGoldenBoots), cleared as they are picked up.
#define FLAG_GOLDEN_BOOTS_ON_MAP                       0xa77
// Unused: nothing sets it but the debug flag editor. In the Japanese release,
// while it is set, every line of a message but its last is spread across the
// window (mnTextMeasureDecoded keeps each line's character count); clear, the
// count is read from what the stack held.
#define FLAG_SPREAD_LINES                              0xc00

#endif
