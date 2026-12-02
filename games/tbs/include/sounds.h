#ifndef ALCHEMY_SOUNDS_H
#define ALCHEMY_SOUNDS_H

// Sound ids, one for each row of SongTable (sound/song_table.s) in order: MUS_
// ids are music and jingles, SE_ ids sound effects, as their sequences in
// sound/songs are named. A row of the empty song, an empty cell in the table,
// which plays nothing, has no name, and the next named row's number is written
// after it.
//
// Music takes the title of its track where the two are matched
// (MUS_A_LONG_JOURNEY), as Miketendo64's track guide lists them, and otherwise
// the place or moment the player knows it from (MUS_DUNGEON). A sound effect is
// named for what it sounds like or the moment it marks. A sound that no code or
// table in the game plays has UNUSED in its name: only the sound test
// (sySoundTestRun), which nothing calls, can start it.
//
// Three rows are controls, not sounds. sySoundPlay tests SOUND_FADE_OUT_BGM and
// SOUND_FADE_OUT_ACTION_SE first, then the ranges: from SOUND_SE_FIRST on the
// player its SongTable row names, from SOUND_JINGLE_FIRST the jingles, and
// below that the music, where SOUND_KEEP_BGM is the third control
// (sound_driver_symbols.h).

typedef enum SND_ID
{
    MUS_VILLAGE_THEME,         // Field music of Vale, of Vault, and of Altin
                               // once FLAG_HYDROS_STATUES_DEFEATED is set.
    MUS_TOWN_THEME,            // Field music of Lunpa, the Lunpa Fortress Gates
                               // and the Vault jail; of Bilibin, the Bilibin
                               // Barricade, Kolima, Kolima Bridge, Kolima
                               // Forest and the Tret Tree once
                               // FLAG_KOLIMA_CURSE_LIFTED is set; of Tolbi and
                               // the Colosseum entrance after the Colosso
                               // (FLAG_COLOSSO_OVER); and of Lalivero once
                               // FLAG_VENUS_LIGHTHOUSE_PARTY_RETURNED is set.
                               // It also plays as Tret is restored.
    MUS_AN_UNSETTLING_FEELING, // Field music of Bilibin, the Bilibin Barricade,
                               // Kolima, Kolima Bridge, the Kolima tunnel, Imil
                               // and Lalivero, and of Vale and the Sanctum once
                               // Mt. Aleph has erupted
                               // (FLAG_SOL_SANCTUM_ERUPTED). It also plays as
                               // the Wise One gives the party its mission.
    MUS_PALACE_THEME,          // Field music of McCoy's Palace, Hammet Palace,
                               // the Colosseum's halls and Vale's inn from one
                               // entrance; the debug link test plays it too
                               // (sySerialTestRun).
    MUS_SINKING_INTO_SORROW,   // Field music of the Tret Tree and of Altin.
    MUS_TEMPLE_THEME,          // Field music of Fuchin Temple, Xian and Lama
                               // Temple.
    MUS_PORT_TOWN_THEME,       // Field music of Kalay, the Kalay docks and the
                               // Tolbi docks.
    MUS_TRIAL_ROAD,            // Field music at the start of each Colosso
                               // match, and as Tret is restored.
    MUS_COLOSSEUM,             // Field music of the Colosso matches, and as
                               // Donpa judges Dodonpa in the Lunpa Fortress.
    MUS_TRY_YOUR_LUCK,         // The world map's music during the Djinn lesson
                               // (FLAG_DJINN_LESSON) and as Flint is met; it
                               // also plays as the Vault thieves are chased, as
                               // the tour group leaves Kalay, and in Lucky Dice
                               // and Lucky Wheels.
    MUS_TOLBI,                 // Field music of Tolbi before the Colosso;
                               // afterwards Tolbi plays MUS_TOWN_THEME.
    SOUND_FADE_OUT_BGM = 17,   // Not a sound: fades the music out over 112
                               // frames, once.
    SOUND_KEEP_BGM,            // Not a sound: keeps the music that is playing.
    MUS_SILENCE,               // a sound with no tracks: silence
    MUS_SOL_SANCTUM,           // Field music of Sol Sanctum until the eruption
                               // (FLAG_SOL_SANCTUM_ERUPTED).
    MUS_FOREST_THEME,          // Field music of Kolima Forest, Mogall Forest,
                               // and of the Tret Tree once FLAG_TRET_DEFEATED
                               // is set; it also plays as Kolima is cursed, as
                               // Kraden finds the heart of Sol Sanctum, and
                               // after the battle with Tret.
    MUS_ELEMENTAL_STARS,       // Field music of Sol Sanctum's Elemental Star
                               // room, Mercury Lighthouse's aerie, the Lemurian
                               // ship, Venus Lighthouse's aerie once its second
                               // battle has begun
                               // (FLAG_AERIE_SECOND_BATTLE_BEGUN in
                               // venus_lighthouse_aerie.c), and the world map
                               // reached from one of its entrances.
    MUS_DUNGEON_THEME,         // Field music of Altin Peak and the Lunpa
                               // Fortress, and of Vale once the stormy night's
                               // monster is fought
                               // (FLAG_VALE_STORM_MONSTER_FOUGHT); it also
                               // plays as the Wise One rescues the party in Sol
                               // Sanctum and after Saturos and Menardi's
                               // defeat.
    MUS_CAVE_THEME,            // Field music of the caves: Goma Cave, Bilibin
                               // Cave, Imil Falls Cave, Vale Cave, Vault Cave,
                               // West Lunpa Cave, the Kalay Tunnel, Gondowan
                               // Cave and the Suhalla Gate.
    MUS_DESERT_THEME,          // Field music of the deserts: Lamakan Desert and
                               // Suhalla Desert.
    MUS_REMOTE_VILLAGE,        // Field music of Suhalla, and of Imil once
                               // Saturos is beaten at Mercury Lighthouse
                               // (FLAG_SATUROS_BEATEN_AT_MERCURY).
    MUS_MERCURY_LIGHTHOUSE,    // Field music of Mercury Lighthouse and the
                               // Venus Lighthouse entry.
    MUS_DUNGEON,               // Field music of Fuchin Falls Cave, Crossbone
                               // Isle's cave, Babi Lighthouse and the Tunnel
                               // Ruins' rooms of lady statues; it also plays on
                               // the Tolbi-bound ship as the party discusses
                               // launching without an anchor.
    MUS_THE_SLEEPING_TREASURE_OF_ALTMILLER_CAVE, // Field music of Altmiller
                                                 // Cave, the Tunnel Ruins, and
                                                 // the Tolbi-bound ship once
                                                 // its monsters are sighted
                                                 // (FLAG_TOLBI_SHIP_MONSTERS_SIGHTED);
                                                 // it also plays as Alex
                                                 // appears at Mercury
                                                 // Lighthouse, in the fight
                                                 // with Tret, on the ship's
                                                 // mast, and as Saturos and
                                                 // Menardi are confronted at
                                                 // Venus Lighthouse.
    MUS_BABIS_THEME,                     // Plays as Babi is restored in
                                         // Altmiller Cave and invites the party
                                         // to Tolbi, and as he meets it after
                                         // the Colosso; also as Iodem, Babi's
                                         // general, questions the wounded
                                         // soldiers in Suhalla, and as the
                                         // field music of Venus Lighthouse's
                                         // aerie once its first battle has
                                         // begun (FLAG_AERIE_FIRST_BATTLE_BEGUN
                                         // in venus_lighthouse_aerie.c).
    MUS_UNUSED = 40,                     // Unused: nothing in the game plays
                                         // it; TRACKS_ALL names it among the
                                         // songs of nine or more tracks. Its
                                         // tune is The Lost Age's title music.
    MUS_SET_SAIL_ON_THE_KARAGOL_SEA,     // Field music of the Tolbi-bound ship,
                                         // and of the world map reached from
                                         // seven of its entrances.
    MUS_A_LONG_JOURNEY,                  // Field music of the world map, and of
                                         // Goma Cave's entrance, the Bilibin
                                         // Cave entrance, the Alpine Crossing,
                                         // Crossbone Isle, the Gondowan Passage
                                         // and the Kalay Tunnel entrance; it
                                         // also plays after Flint is met.
    MUS_VENUS_LIGHTHOUSE,                // Field music of Venus Lighthouse, but
                                         // for its entry and its aerie.
    MUS_BATTLE = 50,                     // The music of every battle
                                         // EncounterBattleMusic lists no other
                                         // music for.
    MUS_SWORN_ENEMIES_STAND_IN_YOUR_WAY, // Battle music EncounterBattleMusic
                                         // gives the Mystery Man and Mystery
                                         // Woman who catch Isaac in Vale's
                                         // plaza
                                         // (ENCOUNTER_ZONE_SCRIPTED_VALE_VAULT,
                                         // slot 4) and Saturos at Mercury
                                         // Lighthouse's aerie
                                         // (ENCOUNTER_ZONE_SCRIPTED_TRET_MERCURY,
                                         // slot 2); btRun plays it, then
                                         // MUS_COLOSSEUM_FINALS, for a battle
                                         // with no music of its own.
    MUS_BATTLING_A_POWERFUL_FOE,         // Battle music EncounterBattleMusic
                                         // gives the guardians and bosses:
                                         // Tret, the Killer Ape, the Hydros
                                         // Statue, the Manticore, the Kraken,
                                         // Toadonpa, the Storm and Tempest
                                         // Lizards, and the monsters guarding
                                         // Crossbone Isle's floors; it also
                                         // plays as Dodonpa pulls the lever
                                         // that springs the trap in the Lunpa
                                         // Fortress.
    MUS_BATTLE_WITH_SATUROS_AND_MENARDI, // Battle music EncounterBattleMusic
                                         // gives Saturos and Menardi's first
                                         // battle at Venus Lighthouse's aerie
                                         // (ENCOUNTER_ZONE_SCRIPTED, slot 1)
                                         // and Deadbeard
                                         // (ENCOUNTER_ZONE_CROSSBONE_ISLE_LAST_GUARDS,
                                         // slot 5).
    MUS_BATTLE_WITH_THE_FUSION_DRAGON,     // Battle music of the Fusion Dragon,
                                           // the aerie's second battle
                                           // (ENCOUNTER_ZONE_SCRIPTED, slot 0);
                                           // it also plays as Saturos and
                                           // Menardi fuse at Venus Lighthouse's
                                           // aerie.
    MUS_TEST_YOUR_SKILLS,                  // Plays as the boulder chases the
                                           // party down Altin Peak, and after a
                                           // link battle's own music (btRun).
    MUS_VICTORY = 58,                      // Plays when a battle is won
                                           // (btRun), except during the Djinn
                                           // lesson (FLAG_DJINN_LESSON).
    MUS_DEFEATED,                          // Plays when the whole party falls:
                                           // defeated in battle, before "goes
                                           // down in defeat" or "party has been
                                           // defeated", or felled on the field
                                           // by poison or hazardous ground.
    MUS_WIND_ADEPTS,                       // Plays as Ivan is met in Vault, and
                                           // as the party finds Ivan's master
                                           // Hammet in the Lunpa Fortress.
    MUS_CHANCE_MEETING_WITH_SWORN_ENEMIES, // Ominous music that plays outside
                                           // battle as villains appear: Saturos
                                           // and Menardi in Vale's plaza, at
                                           // Kraden's cottage, in the Elemental
                                           // Star room and at the aeries of
                                           // Mercury Lighthouse and Venus
                                           // Lighthouse; the thieves in the
                                           // loft of Vault's inn; and Dodonpa
                                           // in the Lunpa Fortress, as he comes
                                           // to free Toadonpa on the party.
    MUS_SHEBA_HANGS_ON,      // Plays as Sheba hangs from the edge of Venus
                             // Lighthouse's aerie, from Felix's cry until it
                             // fades as she slips
                             // (scVenusLighthouseAerieTryToPreventFall).
    MUS_MOUNT_ALEPH_ERUPTS,  // Field music of Sol Sanctum once Mt. Aleph has
                             // erupted (FLAG_SOL_SANCTUM_ERUPTED) and of the
                             // eruption script; it also plays as the
                             // Tolbi-bound ship rocks and as Saturos and
                             // Menardi combine.
    MUS_THE_PASSAGE_OF_TIME, // The Title's music as the intro holds the title,
                             // without its prompt, after the prologue and
                             // before Vale three years later (the title's
                             // scInit).
    MUS_THE_BROKEN_SEAL_ENDING = 67, // The ending's music: the Lemurian ship
                                     // sailing away (scLemurianShipSetSail) and
                                     // the staff credits that follow (the
                                     // title's scInit).
    MUS_MAIN_THEME_TITLE       = 70, // The title intro's music at power-on,
                                     // when a save file exists, with its "Press
                                     // Start" prompt (the title's scInit).
    MUS_EMPTY,                       // A row of the song table that holds the
                                     // empty song (dummy_song_header), so
                                     // nothing plays; only the debug battle
                                     // message viewer starts it, to silence the
                                     // music.
    MUS_FELIXS_RESOLVE,              // Plays once Felix has leapt after Sheba
                                     // from Venus Lighthouse's aerie, as the
                                     // party watches and resolves to escape
                                     // (scVenusLighthouseAeriePlayShebasFall).
    MUS_SETTING_OFF = 74,            // The File Screen's music, and the field
                                     // music of the Sanctum.
    MUS_TO_BE_CONTINUED,             // The music of the Golden Sun logo shown
                                     // after Jenna and Kraden's closing script
                                     // on the world map, until a key is pressed
                                     // (the title's entrance 10).
    MUS_COLOSSEUM_FINALS,            // Battle music EncounterBattleMusic gives
                                     // the battles that end the Colosso finals'
                                     // matches (ENCOUNTER_ZONE_COLOSSO); btRun
                                     // plays it after
                                     // MUS_SWORN_ENEMIES_STAND_IN_YOUR_WAY for
                                     // a battle with no music of its own.
    MUS_PUZZLE_SOLVED = 80,          // The jingle as a puzzle is solved:
                                     // Altmiller Cave's rock turned, the
                                     // Lemurian ship raised, the Vault Cave
                                     // switches, and the West Lunpa Cave gate
                                     // frozen open.
    MUS_A_NEW_ALLY,                  // The jingle as a Djinni or a new party
                                     // member joins the party, Flint included.
    MUS_RECOVERING_AFTER_COMBAT,     // The jingle of Revive, used from the menu
                                     // or bought at a Sanctum.
    MUS_TREASURE_FOUND,              // The jingle as an item is found or given,
                                     // Psynergy learned, a Colosso prize taken,
                                     // the Hermes' Water bottle filled, or an
                                     // Elemental Star taken.
    MUS_POISON_CURED,                // The jingle of Cure Poison, used from the
                                     // menu or bought at a Sanctum, and of
                                     // Ply's field effect on its target.
    MUS_SAVED,                       // The jingle as a save is written, or a
                                     // link battle's results are saved.
    MUS_OVERNIGHT_AT_THE_INN,        // The jingle of the inn as the party
                                     // sleeps (mnInnPlaySleep); also a lost
                                     // Colosso match, and the Sanctum as the
                                     // party is asked to take on the quest.
    MUS_CURSE_LIFTED,                // The jingle of a Sanctum's Remove Curse.
    MUS_EXORCISED,                   // The jingle of a Sanctum's Repel Evil.
    MUS_LEVEL_UP,                    // The jingle as a party member levels up
                                     // after a battle, and as a Colosso round
                                     // begins.
    MUS_LUCKY = 91,                  // The smallest prize jingle: two pairs in
                                     // Lucky Dice, a Tolbi Spring prize under
                                     // 5,000 coins, and one level from the
                                     // debug level editor; also an item or
                                     // Psynergy used from the menu whose effect
                                     // has no jingle of its own, such as the
                                     // stat items (mnAbilityPlayUseSound). The
                                     // row before it is the empty song:
                                     // scColossoShowMatchResult plays this one
                                     // minus 1 plus the match's result, which
                                     // lands there for a result of 0.
    MUS_VERY_LUCKY,                  // The middle prize jingle: three pairs in
                                     // Lucky Dice, a Tolbi Spring prize of
                                     // 5,000 coins or more, and a cleared
                                     // Colosseum trial.
    MUS_SUPER_LUCKY,                 // The largest prize jingle: four of a kind
                                     // in Lucky Dice, a Lucky Wheels win, a
                                     // Tolbi Spring prize over 19,999 coins,
                                     // and five levels from the debug level
                                     // editor.
    MUS_UNUSED_SILENCE_JINGLE = 95,  // Unused: a song of no tracks, as
                                     // MUS_SILENCE is, on the jingles' player;
                                     // nothing plays it.
    SE_BELL                   = 100, // The Vault bell rung, and three times as
                                     // a shop repairs an item.
    SE_SHOP_PURCHASE,                // An item bought in a shop, artifacts
                                     // included.
    SE_SHOP_SELL,                    // An item sold to a shop (mnShopSellItem).
    SE_CURSE,                        // A cursed item equipped from the menu or
                                     // in a shop; it also plays as Hydros is
                                     // beaten on Altin Peak, and in the
                                     // lobbed-shell battle effects.
    SE_LAUNCH,                       // Unused: nothing plays it here. The Lost
                                     // Age plays the same sequence as something
                                     // is launched, such as a rolling block
                                     // (fdActorLaunchAhead), and in several
                                     // battle effects.
    SE_COIN_PAYOUT,                  // Unused: nothing plays it here. The Lost
                                     // Age plays the same sequence as Super
                                     // Lucky Dice's winnings are counted into
                                     // the party's coins.
    SE_DRIP,                         // Each water drop landing in Vault Cave;
                                     // also the curse's sparkles meeting Mia's
                                     // Psynergy at Kolima and Kolima Forest's
                                     // barrier, and the villagers trying to
                                     // save Felix from the river on the stormy
                                     // night. It sounds like a short high
                                     // plink, a tone near 1.8 kHz gone in a
                                     // tenth of a second.
    SE_TREMOR,                       // Plays with a light shake of the screen:
                                     // as the Wise One holds Sol Sanctum's
                                     // breaking floor together, during the
                                     // boulder chase on Altin Peak, as a
                                     // Colosseum trial is cleared, as Psynergy
                                     // is shown at the gate to Mt. Aleph, and
                                     // as the ground shakes under Hammet's
                                     // caravan on the world map. It sounds like
                                     // a low rumble held until it is stopped.
    SE_TRIPLE_TONE_LOW,              // The low triple tone: Halt freezing an
                                     // actor, and the link session countdown.
    SE_TRIPLE_TONE_HIGH,             // The high triple tone: Halt ending.
    SE_CHIME,                        // The lit bulb a field view shows as it
                                     // finds a target (EMOTE_LIGHT_BULB); also
                                     // the title splash screen, a code entered
                                     // on the File Screen, Altmiller Cave's
                                     // lights appearing, and a battle command
                                     // chosen.
    SE_MENU_CURSOR_MOVE,             // The cursor moving in a menu or list.
    SE_MENU_CONFIRM,                 // A menu choice confirmed.
    SE_MENU_CANCEL,                  // A menu closed or a choice cancelled.
    SE_MENU_ERROR,                   // A choice that can't be made: not enough
                                     // PP, no target, a pushed or lifted thing
                                     // that won't move.
    SE_ICE,                          // Ice forming: Frost on the field, and the
                                     // Ice and Frost battle effects.
    SE_TOLBI_SPRING_TOSS_PROMPT,     // Tolbi Spring: the Toss prompt appearing,
                                     // before each toss.
    SE_ITEM_REMOVE,                  // The Remove command in the item menu
                                     // (mnItemMenuChooseCommand).
    SE_FOOTSTEP,                     // Footsteps at the Mercury Lighthouse
                                     // entrance, and the leader spraying sand
                                     // in Lamakan Desert.
    SE_UNUSED_FOOTSTEP_LOW,          // Unused: SE_FOOTSTEP's two notes far
                                     // lower on its voice; nothing plays it.
    SE_UNUSED_STATIC_CRACKLE,
    SE_SCUFFLE,                      // The guards throwing the leader out of
                                     // Lunpa.
    SE_DJINNI_FLEES,                 // Unused: nothing plays it here. The Lost
                                     // Age plays the same sequence as Gasp
                                     // flees the party on the Trial Road.
    SE_MAP_EXIT,                     // Leaving a scene through an ordinary
                                     // exit.
    SE_CHEST_OPEN,                   // Played as a chest's lid lifts
                                     // (fdTreasureSpotOpenChest); also a
                                     // Psynergy target reacting, the Fuchin
                                     // Temple students' lessons, the Vault
                                     // mayor's urn, and the training tree in
                                     // Xian.
    SE_CHEST_CLOSE,                  // Played as a chest's lid comes down again
                                     // when its item can't be carried
                                     // (fdTreasureSpotCloseChest); also a
                                     // switch flipped on Altin Peak, the
                                     // boulder lifted on the Alpine Crossing,
                                     // Hammet's return to Kalay, and McCoy's
                                     // reward.
    SE_RECOVERY,                     // HP recovered: healing in battle and from
                                     // the menu, a Djinni's heal, a hot spring
                                     // or well searched, Growth on the field,
                                     // the Psynergy Stone, and the Sanctum's
                                     // services.
    SE_LANDING_THUD,                 // A heavy landing: the leader thrown out
                                     // of Lunpa, or hopping down a step in the
                                     // Tunnel Ruins.
    SE_STAIRS_UP,                    // Climbing stairs: an EXIT_STYLE_STAIRS_UP
                                     // exit, and the stairs up in Vale's inn
                                     // and Isaac's house.
    SE_STAIRS_DOWN,                  // Going down stairs: an
                                     // EXIT_STYLE_STAIRS_DOWN exit, and the
                                     // stairs down in Vale's inn and Isaac's
                                     // house.
    SE_PSYNERGY_START,               // Carry, Cloak, Force, Lift, Mind Read and
                                     // Ply beginning on the field, and a
                                     // Psynergy shortcut set in the menu.
    SE_PSYNERGY_SPARKLE,             // The sparkles of Psynergy taking hold on
                                     // the field: Carry, Growth, Move, Ply,
                                     // Retreat and Reveal; also the Thor summon
                                     // and Mia's Ply at Mercury Lighthouse.
    SE_WATER,                        // Catch and Douse on the field, the Fuchin
                                     // Temple grotto, Xian's student, and the
                                     // Boreas, Ice, Douse, Frost, Thorn, Spire
                                     // and Froth battle animations.
    SE_IMPACT,                       // A blow landing: an enemy's ordinary hit,
                                     // field damage of 10 or less, and poison
                                     // on the field; the lighter twin of
                                     // SE_HEAVY_IMPACT, heard in most attacking
                                     // Psynergy.
    SE_HEAVY_IMPACT,                 // A heavy blow landing: damage over 10 on
                                     // the field, the heavy-hitting classes'
                                     // blows, and the summons and strongest
                                     // Psynergy.
    SE_CLICK,                        // The leader's step blocked, a lifted
                                     // thing steered, and each fifth of a turn
                                     // of Altmiller Cave's spinning lights.
    SE_WHOOSH,                       // Plays as a Djinni hops into battle, with
                                     // Whirlwind on the field, as pillars move
                                     // on Crossbone Isle, during the spinning
                                     // leap in Gondowan Cave, and in the Fire,
                                     // Flare, Frost, Mars, Cybele, Kirin and
                                     // other battle effects.
    SE_KIRIN,                        // Plays in the Kirin summon only, 46 ticks
                                     // after its shake begins.
    SE_ITEM_BREAK,                   // An item breaking, and a lifted, pushed
                                     // or caught thing shattering; also the
                                     // Bolt and Ray battle effects, rumbling at
                                     // Sol Sanctum's entrance, and Venus
                                     // Lighthouse's aerie.
    SE_DJINNI_SET,                   // A Djinni set in the Djinn menu, and a
                                     // Djinni recovering to Set as the party
                                     // walks (fdUpdateWalking).
    SE_SPIN,                         // A Djinni spinning up as it joins or is
                                     // caught, before it leaps or shrinks away
                                     // (fdDjinnRunJupiterJoinEffect,
                                     // fdDjinnRunMarsJoinEffect,
                                     // fdDjinnRunVenusJoinEffect); also Avoid's
                                     // arcs on the field, the Lemurian ship
                                     // rising, and the Thor and Procne summons.
    SE_RUMBLE,                       // A rumble, mostly as the screen shakes
                                     // (fdMapGridSetShake): Sol Sanctum's rooms
                                     // after the eruption, the stumps in Goma
                                     // Cave, the Lunpa Fortress trap, Mercury
                                     // Lighthouse's waterfall passage, the
                                     // boulders of the stormy night, the wagons
                                     // setting off from Kalay and Hammet's
                                     // caravan, and the Quake, Gaia, Judgment
                                     // and other battle effects.
    SE_SWIRL,                        // Light swirling into its target as stats
                                     // rise (btEffectRunStatBoost), and in the
                                     // Bind, Drain, Haunt, Sleep, Judgment and
                                     // Neptune battle effects; also a statue
                                     // searched in Venus Lighthouse.
    SE_CRACK,                        // The picture breaking up as stats fall
                                     // (btEffectRunStatReduction), and the
                                     // Break, Vine, Spider Web and Curse battle
                                     // effects; also a Venus Djinni's sparks
                                     // landing and Vale's roof mended. It
                                     // sounds like a sharp noise crack trailing
                                     // into a low buzz for half a second.
    SE_CLATTER,                      // The rocks of Altin Peak's boulder, the
                                     // crates moved in the Lunpa Fortress, the
                                     // Elemental Stars bagged, and the
                                     // Eruption, Nereid and Prism battle
                                     // animations.
    SE_CRASH,                        // Each rock and the boulder crashing down
                                     // on the stormy night, and with SE_CLATTER
                                     // as Altin Peak's boulder breaks; also the
                                     // Lemurian ship's flash, the Lunpa
                                     // Fortress trap, the Mars Star taken, Mt.
                                     // Aleph's eruption, and the Boreas, Gaia,
                                     // Judgment, Ragnarok, Thor and other
                                     // summons.
    SE_ENEMY_CRY,                    // An enemy falling, for defeat-sound kind
                                     // 0, which most enemies have, the Djinn
                                     // included: each kind's sound is
                                     // SE_ENEMY_CRY plus it
                                     // (btSpriteGetDefeatSound). A mimic chest
                                     // leaping up and the monsters on the
                                     // Tolbi-bound ship use it too.
    SE_BEAST_CRY,                    // An enemy falling, for defeat-sound kind
                                     // 1, the beasts' (rats, harpies,
                                     // gargoyles, gryphons, golems, hounds and
                                     // the like); also a battle starting on the
                                     // field (fdStartEncounterTransition), a
                                     // water beast scared off in Altin, the
                                     // apes in Mogall Forest, and monsters
                                     // attacking the Tolbi-bound ship.
    SE_BOSS_ROAR,                    // An enemy falling, for defeat-sound kind
                                     // 2, the Lizard King's; also the boulder
                                     // and Hydros on Altin Peak, the Manticore
                                     // in Lamakan Desert, the Killer Ape in
                                     // Mogall Forest, and Tolbi Spring's prize.
    SE_MONSTER_ROAR,                 // An enemy falling, for defeat-sound kind
                                     // 3, the Mimic's; also the Kraken rising
                                     // as the party leaps into its battle on
                                     // the Tolbi-bound ship.
    SE_UNUSED_DEFEAT_CRY,            // Unused: the sound of defeat-sound kind
                                     // 4, which no row of BattleSprites gives.
    SE_LIGHT_APPEAR,                 // Altmiller Cave's lights growing in, one
                                     // by one, and a Venus Djinni caught.
    SE_JUMP,                         // An actor jumps: fdActorJump plays the
                                     // high jump above 5 pixels a tick.
    SE_HIGH_JUMP,                    // A high jump: fdActorJump above 5 pixels
                                     // a tick, Djinn leaping, and the leaps on
                                     // Altin Peak, at the Kalay docks and in
                                     // the Elemental Star room.
    SE_CAST,                         // The sound of a cast, in battle and on
                                     // the field.
    SE_SWITCH,                       // Babi Lighthouse's truth door switch,
                                     // Vault Cave's switch, Hammet found in the
                                     // Lunpa Fortress, and the passengers at
                                     // the Kalay docks.
    SE_SWITCH_MECHANISM,             // The mechanism Vault Cave's switch
                                     // starts, after SE_SWITCH; also the
                                     // Cybele, Judgment and Ramses battle
                                     // effects.
    SE_GATE_MOVE,                    // A gate or door sliding: Babi
                                     // Lighthouse's truth door, Crossbone
                                     // Isle's red and blue doors, the Lunpa
                                     // Fortress doors, West Lunpa Cave's gates,
                                     // and the Cybele and Judgment battle
                                     // effects.
    SE_DOOR_OPEN,                    // A door opening as the leader goes
                                     // through.
    SE_DOOR_CLOSE,                   // The door behind the leader as an exit's
                                     // arrival plays (fdEntrancePlayArrival),
                                     // and a door shutting in Lalivero; also
                                     // the Fuchin Temple, the Kalay docks,
                                     // Altin Peak's cart, and the lady statues
                                     // moved in the Tunnel Ruins.
    SE_UNUSED_NOISE_SWELL,
    SE_RATTLE,                       // Plays as Felix is unmasked, as Tret
                                     // rejects the Hermes' Water, as Levitation
                                     // is shown at the gate to Mt. Aleph, as
                                     // Vale's roof is mended, at Venus
                                     // Lighthouse's switches, and as Saturos
                                     // and Menardi combine. It sounds like a
                                     // quick rattle: three short noise taps,
                                     // low, faint and high, then middling, over
                                     // a seventh of a second.
    SE_WAVE,                         // Venus Lighthouse's tile waves, and the
                                     // Mercury, Judgment and Neptune battle
                                     // animations.
    SE_RUSH,                         // Whirlwind on the field, the Lemurian
                                     // ship rising, and the rumble in Vault
                                     // Cave. It sounds like a steady rushing
                                     // noise held until it is stopped.
    SE_SCATTER,                      // The light particles a joining Jupiter
                                     // Djinni scatters, and the Neptune,
                                     // Nereid, Titan Blade and Froth battle
                                     // effects.
    SE_BIRD_WINGS,                   // Unused: nothing plays it here. The Lost
                                     // Age plays the same sequence as the birds
                                     // land on Venus Lighthouse's entrance and
                                     // fly off.
    SE_UNUSED_AMBIENT_WIND_LOW,      // Unused: SE_AMBIENT_WIND's note seven
                                     // semitones lower on the same noise voice,
                                     // at full volume; nothing plays it.
    SE_MAP_TRANSITION,               // A map transition effect.
    SE_UNLOCK,                       // Unused: nothing plays it here. The Lost
                                     // Age plays the same sequence three times
                                     // as the Ruin Key opens the Madra
                                     // Catacombs.
    SE_AMBIENT_WIND,                 // XXX (no evidence): whether this is wind,
                                     // as none of the three scenes has the
                                     // water SE_AMBIENT_WATER plays beside; the
                                     // sequence alone can't tell wind from
                                     // water, and no recording in reach carries
                                     // sound. The ambient sound a scene queues
                                     // in Lama Temple, Xian and the Manticore's
                                     // part of Lamakan Desert (fdQueueMusic).
                                     // It sounds like a steady quiet hiss, a
                                     // little darker and softer than
                                     // SE_AMBIENT_WATER on the same noise
                                     // voice.
    SE_AMBIENT_WATER,                // The ambient sound a scene queues
                                     // (fdQueueMusic) with the rain's ground
                                     // particles (fdWeatherStartRain) and
                                     // Altin's water-spitting beasts, and in
                                     // Fuchin Temple, Vale, Kalay's tunnel,
                                     // Mercury and Venus Lighthouse and the
                                     // Goma Cave entrance.
    SE_THUNDER,                      // Thunder: lightning on the field
                                     // (fdWeatherUpdateLightning), the flash in
                                     // Sol Sanctum's Luna room as the script
                                     // opens on Kraden, the flash of a Lucky
                                     // Wheels win, and the Jupiter battle
                                     // effect.
    SE_THUNDER_LOUD,                 // The louder thunderclap lightning on the
                                     // field plays in place of SE_THUNDER
                                     // (FIELD_BLEND_STATE's loud).
    SE_NOTE_LOW,                     // The lowest of three rising notes, one
                                     // for each bounce of a Djinni beginning to
                                     // join or be caught, before SE_NOTE_MID
                                     // and SE_NOTE_HIGH
                                     // (fdDjinnRunMarsJoinEffect); also the
                                     // choice sound of the item and Psynergy
                                     // menus.
    SE_NOTE_MID,                     // The middle of the three rising notes;
                                     // also the Use command in the item and
                                     // Psynergy menus, and Avoid on the field.
    SE_NOTE_HIGH,                    // The highest of the three rising notes;
                                     // also a Djinni returning to Set in
                                     // battle, HP or PP recovered or elemental
                                     // power raised at a turn's end, a Djinni
                                     // put on standby in the Djinn menu, and an
                                     // item given by the debug item browser.
    SE_KOLIMA_BRIDGE_HOP,            // The villager at Kolima's post jumping to
                                     // it, as the drawbridge is lowered
                                     // (scKolimaLowerBridge).
    SE_THUNDER_CARD,                 // Unused: nothing plays it here. The Lost
                                     // Age plays the same sequence as the
                                     // Thunder card strikes in Legend's element
                                     // cards.
    SE_GATHERING_POWER,              // Unused: nothing plays it here. The Lost
                                     // Age plays the same sequence as power
                                     // gathers round the leader lighting
                                     // Jupiter Lighthouse, and round Alex.
    SE_WIND_FUNNEL,                  // Unused: nothing plays it here. The Lost
                                     // Age plays the same sequence as the wind
                                     // funnel battle effect forms.
    SE_SETTLE,                       // The Tunnel Ruins' balance settling, and
                                     // Venus Lighthouse's floating pillars
                                     // lowering.
    SE_BOOM,                         // Sol Sanctum's door opening, and the
                                     // Kraken shaking the Tolbi-bound ship.
    SE_GEM_SET,                      // A gem set into its socket as a way
                                     // opens: the Dragon's Eye in Fuchin Falls
                                     // Cave's dragon and the Small Jewels at
                                     // Sol Sanctum's entrance.
    SE_STONE_RUMBLE,                 // Altin Peak's statue waking and the
                                     // boulder chase, Crossbone Isle's doors
                                     // opening, and the jewels set at Sol
                                     // Sanctum's entrance.
    SE_CART_TURN,                    // Altin Peak's cart turning or moving
                                     // forward.
    SE_PUSH,                         // The leader pushing what stands ahead a
                                     // cell on: a statue, pillar, crate or
                                     // torch walked into in Bilibin, Bilibin
                                     // Cave, Goma Cave, Kalay, Sol Sanctum, the
                                     // Tunnel Ruins, Venus Lighthouse and Altin
                                     // Peak, and the scenes' pushed actors
                                     // (scPushedActorAdvancePair).
    SE_SOL_SANCTUM_LIGHT_UP,         // Sol Sanctum lighting up as its statues
                                     // are placed: a seal opening
                                     // (scSolSanctumStatueOpenSeal), and the
                                     // left and right beams shining on the
                                     // centre statue.
    SE_FALLING_LIGHT,                // Sol Sanctum's falling lights, and Venus
                                     // Lighthouse's aerie flashing white as the
                                     // beacon rises.
    SE_THUMP,                        // A door sliding open: Lama Temple, the
                                     // Sanctums of Altin and Bilibin, Vault,
                                     // Babi Lighthouse and Goma Cave; also
                                     // Venus Lighthouse's pillars set down,
                                     // landings in dust, Kolima's drawbridge
                                     // coming down and the pursuers dodged on
                                     // Crossbone Isle. It sounds like a low
                                     // buzzing thud that dies away over a
                                     // second.
    SE_STONE_GRIND,                  // Stone moving: Crossbone Isle's pillars,
                                     // a stump pushed in Goma Cave, Mercury
                                     // Lighthouse's pillars, and Sol Sanctum's
                                     // centre statue.
    SE_WARP,                         // Saturos and Alex warping at Mercury
                                     // Lighthouse's aerie and in the Elemental
                                     // Star room, the party rising to that
                                     // room, Hydros beaten, and Altmiller
                                     // Cave's rock turned.
    SE_TABLET_RISE_HIGH,             // Unused: nothing plays it here. The Lost
                                     // Age plays the same sequence as Gaia
                                     // Rock's altar faces part, at Zagan's tick
                                     // 32 and in Megiddo's dive.
    SE_SHRIEK,                       // Unused: nothing plays it here. The Lost
                                     // Age plays the same sequence for Shriek's
                                     // and Harpy's cry.
    SE_DOLL_PLACED,                  // Unused: nothing plays it here. The Lost
                                     // Age plays the same sequence as a doll is
                                     // placed on one of Gaia Rock's altars.
    SE_TABLET_RISE,                  // Unused: nothing plays it here. The Lost
                                     // Age plays the same sequence as a
                                     // Psynergy Stone's tablet rises while
                                     // Reveal, Parch, Sand or Blaze is learned.
    SE_SPARKS,                       // Unused: nothing plays it here. The Lost
                                     // Age plays the same sequence for the
                                     // sparks that circle the leader as Reveal,
                                     // Parch, Sand or Blaze is learned.
    SE_WISE_ONE_QUEST,               // The Wise One's quest asked in the
                                     // Sanctum.
    SE_GABOMBA_VOICE,                // Unused: nothing plays it here. The Lost
                                     // Age plays the same sequence as the Great
                                     // Gabomba speaks to Kibombo's witch
                                     // doctor.
    SE_KOLIMA_BRIDGE_POST,           // The villager reaching Kolima's post,
                                     // after SE_KOLIMA_BRIDGE_HOP, before the
                                     // drawbridge comes down.
    SE_WATER_COLUMN,                 // Unused: nothing plays it here. The Lost
                                     // Age plays the same sequence as a water
                                     // column rises in battle.
    SE_SPARKLE_FALL,                 // The curse's sparkles at Kolima and
                                     // Kolima Forest, Tret rejecting the party,
                                     // and Sol Sanctum's statue opening its
                                     // central hole.
    SE_ASCEND,                       // The party rising to the Elemental Star
                                     // room, and an actor raised and shrunk in
                                     // the eruption.
    SE_FLAME_FLARE,                  // On the stormy night, as Isaac and Dora
                                     // hurry to the plaza, a flame flares up
                                     // and rises away as smoke
                                     // (CottageRoomsBFlameRisesScript).
    SE_UNUSED_NOISE_PUFF,
    SE_DUST_PUFF,                    // Landing in dust at Babi Lighthouse, the
                                     // Mercury Lighthouse entrance and Venus
                                     // Lighthouse; the Tret Tree's leaves and
                                     // rooms; and the water drops striking
                                     // Vault Cave's pillars.
    SE_UNUSED_AMBIENT_STREAM_HIGH,   // Unused: SE_AMBIENT_STREAM's notes ten
                                     // semitones higher, louder, on another
                                     // voice and not held; nothing plays it.
    SE_CURSE_FALL,                   // Kolima and Kolima Forest cursed as the
                                     // party watches, and a leaf stepped on in
                                     // the Tret Tree.
    SE_BANE_ESCAPE = 208,            // Played as Bane gets away a second time
                                     // on Crossbone Isle.
    SE_MERCURY_LIGHTHOUSE_DOOR_OPEN, // Mercury Lighthouse's door opening, as
                                     // the light turns white after Mia casts
                                     // Ply on it.
    SE_HIDDEN_PASSAGE_OPEN,          // A hidden way opening: Frost on Bilibin
                                     // Cave's puddles, and Lunpa's hidden
                                     // switch.
    SE_MERCURY_LIGHTHOUSE_MECHANISM, // Mercury Lighthouse's stone doors,
                                     // fountain and stair pillars moving.
    SE_POWER_UP,                     // Plays as a Djinni returns to Set or
                                     // elemental power rises in battle and the
                                     // unit takes its casting pose, as field
                                     // Psynergy is cast where it shows, with
                                     // Frost on its target, and in the
                                     // Annihilation, Atalanta, Gaia, Procne,
                                     // Ragnarok, Titan Blade and other battle
                                     // effects.
    SE_HEAVY_STOP,                   // A pushed log or pillar coming to rest,
                                     // after SE_STOP_ACTION_SE cuts
                                     // SE_HEAVY_MOVE: the Colosso matches,
                                     // Kolima Forest's floodgate, Vale Cave,
                                     // and the scenes' pushed actors
                                     // (scPushedActorRoll).
    SE_RISING_CHIMES,                // The elemental arcs rising in the
                                     // eruption, and the Tolbi-bound ship
                                     // casting off. It sounds like bright
                                     // chimes rising in three steps over high
                                     // square-wave blips.
    SE_SPLASH_SMALL,                 // Hopping across Mercury Lighthouse's
                                     // pool, and the crates sinking in the
                                     // Lunpa Fortress.
    SE_BURST,                        // Mercury Lighthouse's randomized bursts,
                                     // Tolbi Spring's rising coins, and the
                                     // crates dropping into holes in Vale Cave.
                                     // It sounds like a short burst of noise
                                     // that trails off into a faint hiss for
                                     // about two seconds.
    SE_FLOOR_SWITCH,                 // Mercury Lighthouse's floor switches and
                                     // gates, the Colosso's moving walkway, and
                                     // an actor jumping down a ledge.
    SE_UNUSED_STATIC_BURST,
    SE_GUSH,                         // Mercury Lighthouse's fountain, and the
                                     // storm carrying the party off in Suhalla
                                     // Desert and dropping it on the world map.
                                     // It sounds like a rushing noise that
                                     // swells in and fades over about three
                                     // seconds.
    SE_SHIMMER,                      // Frost on its target, Retreat spinning,
                                     // Bilibin Cave's puddles, Fuchin Temple's
                                     // Reveal lesson, Mia in Imil and at
                                     // Mercury Lighthouse, the curse on Kolima,
                                     // and the Elemental Stars taken by Alex.
    SE_RISE_WITH_SPARKS,     // An actor lifted into a passage of Mercury
                             // Lighthouse amid sparks
                             // (scMercuryLighthouseRaiseActorWithSparks).
    SE_WHIRLWIND,            // Unused: nothing plays it here. The Lost Age
                             // plays the same sequence as the whirlwinds of
                             // Air's Rock appear.
    SE_LIFT,                 // The lifts of Mercury Lighthouse and its aerie,
                             // as they carry the party.
    SE_UNUSED_WARBLE_TONE,
    SE_CLOUD_BILLOWS,        // Unused: nothing plays it here. The Lost Age
                             // plays the same sequence as Moloch's white cloud
                             // billows up from the ground.
    SE_LOG_PUSH,             // A pusher and its log moving together: the
                             // Colosso, Crossbone Isle and Donpa's judgment in
                             // the Lunpa Fortress.
    SE_TOPPLE,               // A tree toppling in Fuchin Temple, and the
                             // obstacle Force knocks down over the Colosso's
                             // Board Walk.
    SE_SPARKLING_PASSAGE,    // Arriving and leaving through Mercury
                             // Lighthouse's passages, Venus Lighthouse's
                             // sparkling passage, and Xian's water carrier.
    SE_SPLASH,               // A splash as Altin's water beasts hop and land,
                             // in Altin and on Altin Peak.
    SE_WATER_DRAIN,          // Altin Peak's pools emptied, a water switch
                             // flipped at Crossbone Isle and Kolima Forest's
                             // floodgate, and Kalay's tunnel.
    SE_WATER_LEVEL,          // The water level changing at Crossbone Isle and
                             // at Kolima Forest's floodgate.
    SE_CRUNCH,               // The water rising or draining at Crossbone Isle
                             // and Kolima Forest's floodgate, and Altin Peak's
                             // cart stopping. It sounds like a quick crunch: a
                             // run of bright noise taps over a third of a
                             // second.
    SE_CART_ROLL,            // Altin Peak's cart rolling, on player 3: as it
                             // sets off, after each turn and as a countdown
                             // runs out; SE_STOP_ACTION_SE cuts it.
    SE_RUN_BACK,             // Dora and Isaac turning to run back as Kyle heads
                             // down, on the stormy night.
    SE_GUST,                 // Unused: nothing plays it here. The Lost Age
                             // plays the same sequence as Air's Rock blows its
                             // gusts.
    SE_COLOSSO_COUNTDOWN,    // Each of the countdown's 3, 2 and 1 before a
                             // Colosso round, before SE_COLOSSO_GO.
    SE_COLOSSO_GO,           // The Go! that starts a Colosso round, after
                             // SE_COLOSSO_COUNTDOWN's three.
    SE_PUSH_STEP,            // A thing pushed one cell: the Colosso matches and
                             // Vault Cave's pillar.
    SE_HEAVY_MOVE,           // A pushed log, pillar or wall moving, on player 3
                             // until SE_STOP_ACTION_SE cuts it: the Colosso,
                             // Kolima Forest's floodgate, Vale Cave, Venus
                             // Lighthouse's sliding walls and the scenes'
                             // pushed actors; SE_HEAVY_STOP follows.
    SE_LOG_FALL,             // A log pushed over: Kolima Forest, Mogall Forest,
                             // Vale Cave, the Colosso, Crossbone Isle, and
                             // monsters attacking the Tolbi-bound ship.
    SE_WATER_MOVE,           // Something moving in water, on player 3 until
                             // SOUND_FADE_OUT_ACTION_SE fades it: the logs
                             // floated across Fuchin Falls Cave, the riding log
                             // in Vale Cave, the leader sinking in Mercury
                             // Lighthouse's pool and bathing in a Lamakan
                             // Desert oasis.
    SE_UNUSED_CURSE_RUMBLE,  // Unused: two notes held until stopped on the
                             // Curse sample, doubled on noise voice 28 and on
                             // the Rumble sample; nothing plays it, in either
                             // game.
    SE_LEMURIAN_SHIP_LIFT,   // Unused: nothing plays it here. The Lost Age
                             // plays the same sequence as a lift of the
                             // Lemurian Ship is stepped on.
    SE_SANDSTORM,            // Suhalla Desert's sandstorms rising, and the
                             // sandstorm catching the party on the world map.
    SE_AMBIENT_STREAM,       // Unused: nothing plays it here. The Lost Age
                             // holds the same notes, on another voice, while a
                             // room's air or water streams, as in Air's Rock's
                             // inner rooms.
    SE_GLITTER,              // A spring searched, Retreat, the curse dust at
                             // Kolima, Tret restored, Mercury Lighthouse's Ply,
                             // Fuchin Temple's Reveal lesson, and the eruption
                             // in Sol Sanctum.
    SE_COLOSSO_LETTERING,    // The lettering of a Colosso match's round and
                             // result, and of a Colosseum trial failed or
                             // cleared.
    SE_GABOMBA_STATUE_ARROW, // Unused: nothing plays it here. The Lost Age
                             // plays the same sequence as an arrow of the
                             // Gabomba Statue is raised or lowered.
    SE_UNUSED_FALLING_HISS,
    SE_UNUSED_BLACK_CRYSTAL_SET_LOW, // Unused: SE_BLACK_CRYSTAL_SET seven
                                     // semitones lower; nothing plays it.
    SE_BLACK_CRYSTAL_SET,            // Unused: nothing plays it here. The Lost
                                     // Age plays the same sequence as the Black
                                     // Crystal is set on the Lemurian Ship.
    SE_COLOSSO_WARRIOR_APPEAR,       // A Colosso warrior fading in
                                     // (scColossoFadeInWarrior).
    SE_UNUSED_COLOSSO_WARRIOR_ROAR,  // Unused: SE_COLOSSO_WARRIOR_APPEAR's
                                     // rising note on noise voice 20, doubled
                                     // an octave lower on the Roar sample;
                                     // nothing plays it, in either game.
    // The voice blips of a message: an actor's voice is SE_VOICE_FIRST plus its
    // sprite's value (fdSpeakerGetVoice), and every few letters typed play it
    // plus the letter code's low two bits (mnMessageType), so a voice is four
    // blips, _A to _D, each a little lower. SpeakerDefinitions gives each
    // sprite one of eight voices; the first is the animals': the dog, the cat,
    // the bird and the pink winged monster.
    SE_VOICE_ANIMAL_A = 256,
    SE_VOICE_ANIMAL_B,
    SE_VOICE_ANIMAL_C,
    SE_VOICE_ANIMAL_D,
    // The girls' voice: Jenna as a child and the girls of the towns.
    SE_VOICE_GIRL_A,
    SE_VOICE_GIRL_B,
    SE_VOICE_GIRL_C,
    SE_VOICE_GIRL_D,
    // The boys' voice: Isaac and Garet as children and the boys of the towns.
    SE_VOICE_BOY_A,
    SE_VOICE_BOY_B,
    SE_VOICE_BOY_C,
    SE_VOICE_BOY_D,
    // The young women's voice: Mia, Jenna, Sheba, Feizhi and the young women of
    // the towns.
    SE_VOICE_YOUNG_WOMAN_A,
    SE_VOICE_YOUNG_WOMAN_B,
    SE_VOICE_YOUNG_WOMAN_C,
    SE_VOICE_YOUNG_WOMAN_D,
    // The young men's voice: Isaac, Garet and Ivan, Felix as a child, Hsu, the
    // Djinn and the young men of the towns.
    SE_VOICE_YOUNG_MAN_A,
    SE_VOICE_YOUNG_MAN_B,
    SE_VOICE_YOUNG_MAN_C,
    SE_VOICE_YOUNG_MAN_D,
    // The women's voice: Dora, Menardi, Layana, Laurel, Hama and the women and
    // old women of the towns.
    SE_VOICE_WOMAN_A,
    SE_VOICE_WOMAN_B,
    SE_VOICE_WOMAN_C,
    SE_VOICE_WOMAN_D,
    // The old men's voice: Kraden, Hammet, Nyunpa, Tret, Bunza, the Kraken and
    // the old men of the towns.
    SE_VOICE_OLD_MAN_A,
    SE_VOICE_OLD_MAN_B,
    SE_VOICE_OLD_MAN_C,
    SE_VOICE_OLD_MAN_D,
    // The men's voice: Felix, Saturos, Alex, Donpa, Kaja, Dodonpa, Babi, Kyle,
    // Iodem, McCoy, the soldiers and the men of the towns.
    SE_VOICE_MAN_A,
    SE_VOICE_MAN_B,
    SE_VOICE_MAN_C,
    SE_VOICE_MAN_D,
    SE_STOP_ACTION_SE,              // A sound with no tracks on player 3, which
                                    // stops the loop playing there: every scene
                                    // change (unless
                                    // FLAG_SKIP_SCENE_CHANGE_SOUND), a rolling
                                    // log or cart stopping, a battle starting
                                    // on the field.
    SOUND_FADE_OUT_ACTION_SE,       // Not a sound: fades player 3 out over 48
                                    // frames, so this row of the song table
                                    // never plays.
    SE_UNUSED_TAKE_FLIGHT_HIGH,     // Unused: SE_TAKE_FLIGHT higher, its first
                                    // track six semitones up with one note
                                    // fewer and its second four up; nothing
                                    // plays it.
    SE_TAKE_FLIGHT,                 // Unused: nothing plays it here. The Lost
                                    // Age plays the same sequence as an actor
                                    // takes flight.
    SE_ERUPTION_COLUMNS,            // The pair of upright effects spawned in
                                    // the eruption at Sol Sanctum
                                    // (scSolSanctumEruptionSpawnEffectPair).
    SE_UNUSED_ERUPTION_COLUMNS_LOW, // Unused: SE_ERUPTION_COLUMNS four
                                    // semitones lower; nothing plays it.
    SE_STOP_EXIT_SE      = 298,     // A sound with no tracks on player 5, which
                                    // stops what plays there, as a map's exit
                                    // and stairs sounds do; played before each
                                    // queued scene sound (fdQueueMusic).
    SE_TOLBI_SPRING_TOSS = 300,     // Tolbi Spring: a coin or medal on its way,
                                    // 50 ticks into the toss
                                    // (scTolbiSpringRunToss).
    SE_TOLBI_SPRING_OBSTACLE_HIT,   // Tolbi Spring: a tossed coin meeting one
                                    // of the moving obstacles.
    SE_LUCKY_DICE_THROW,            // Lucky Dice: the dice thrown with A.
    SE_LUCKY_DICE_NUMBER,           // Lucky Dice: each of the four numbers
                                    // revealed, five ticks apart.
    SE_LUCKY_WHEELS_SPIN,           // Lucky Wheels: the wheels starting to
                                    // spin.
    SE_LUCKY_WHEELS_HOLD,           // Lucky Wheels: a wheel held or released.
    SE_LUCKY_WHEELS_STOP_PROMPT,    // Lucky Wheels: 16 ticks after the wheels
                                    // start, as the stop prompt shows.
    SE_LUCKY_WHEELS_STOP,           // Lucky Wheels: a wheel stopped.
    SE_MATERIALIZE,                 // Plays on player 3 as the Wise One appears
                                    // in the Sanctum, as the eruption's pale
                                    // tint fades in, and as the leader rises on
                                    // Venus Lighthouse's platforms.
    SE_STAR_BOUNCE,                 // The Venus Star bouncing three times as
                                    // Saturos throws it into the beacon at
                                    // Venus Lighthouse's aerie.
    SE_FALL,                        // Unused: nothing plays it here. The Lost
                                    // Age plays the same sequence as the leader
                                    // drops down a ledge or through a hole.
    SE_UNUSED_SPARKLING_LETTERING   // Unused: a chord held until stopped on the
                                    // Colosso lettering's sample, under rising
                                    // runs on noise voice 23 and on voice 56, a
                                    // plain square wave here where The Lost Age
                                    // has the Sparks sample, and a note of
                                    // Psynergy sparkle; nothing plays it, in
                                    // either game.
} SND_ID;

// The first voice: the first blip of the animals'.
#define SE_VOICE_FIRST SE_VOICE_ANIMAL_A

#endif
