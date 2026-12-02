#ifndef ALCHEMY_SCENE_IDS_H
#define ALCHEMY_SCENE_IDS_H

// Scene numbers, named after their places, in the order of ScenesWork
// (field/scenes.s).
//
// Each SceneId is an absolute symbol whose value is the scene's row in the
// table; C names the number by its macro, SCENE_VALE for SceneIdVale, and the
// exit tables name a scene by its place (SCENE_EXIT).

extern char SceneIdTitle;
#define SCENE_TITLE ((Sint32)&SceneIdTitle)
// The File Screen, where the player chooses a file; the debug scene selector
// calls it "(Clear data)".
extern char SceneIdFileScreen;
#define SCENE_FILE_SCREEN ((Sint32)&SceneIdFileScreen)
extern char SceneIdWorldMap;
#define SCENE_WORLD_MAP ((Sint32)&SceneIdWorldMap)
// The World Map's map, the row of MapsWork named World (map/resources.s), which
// the field compares MainRoutineStateWork.mapId with.
extern char MapIndexWorld;
#define MAP_INDEX_WORLD ((Sint32)&MapIndexWorld)
// Vale on the stormy night of the prologue, which Camelot labels PLOGV00.
extern char SceneIdValePrologue;
#define SCENE_VALE_PROLOGUE ((Sint32)&SceneIdValePrologue)
extern char SceneIdVale;
#define SCENE_VALE ((Sint32)&SceneIdVale)
extern char SceneIdValePlaza;
#define SCENE_VALE_PLAZA ((Sint32)&SceneIdValePlaza)
extern char SceneIdValeKradensCottage;
#define SCENE_VALE_KRADENS_COTTAGE ((Sint32)&SceneIdValeKradensCottage)
// A rooms map drawn as cottages, all of them Vale's.
extern char SceneIdCottageRoomsA;
#define SCENE_COTTAGE_ROOMS_A ((Sint32)&SceneIdCottageRoomsA)
// A rooms map drawn as cottages, of more than one place.
extern char SceneIdCottageRoomsB;
#define SCENE_COTTAGE_ROOMS_B ((Sint32)&SceneIdCottageRoomsB)
extern char SceneIdSanctum;
#define SCENE_SANCTUM ((Sint32)&SceneIdSanctum)
extern char SceneIdValeEruption;
#define SCENE_VALE_ERUPTION ((Sint32)&SceneIdValeEruption)
extern char SceneIdSolSanctumLunaSolRooms;
#define SCENE_SOL_SANCTUM_LUNA_SOL_ROOMS                                       \
    ((Sint32)&SceneIdSolSanctumLunaSolRooms)
extern char SceneIdSolSanctumStatue;
#define SCENE_SOL_SANCTUM_STATUE ((Sint32)&SceneIdSolSanctumStatue)
extern char SceneIdSolSanctumPsynergyStone;
#define SCENE_SOL_SANCTUM_PSYNERGY_STONE                                       \
    ((Sint32)&SceneIdSolSanctumPsynergyStone)
extern char SceneIdSolSanctumMaze;
#define SCENE_SOL_SANCTUM_MAZE ((Sint32)&SceneIdSolSanctumMaze)
extern char SceneIdSolSanctumCorridor;
#define SCENE_SOL_SANCTUM_CORRIDOR ((Sint32)&SceneIdSolSanctumCorridor)
extern char SceneIdSolSanctumReliefs;
#define SCENE_SOL_SANCTUM_RELIEFS ((Sint32)&SceneIdSolSanctumReliefs)
extern char SceneIdSolSanctumElementalStarRoom;
#define SCENE_SOL_SANCTUM_ELEMENTAL_STAR_ROOM                                  \
    ((Sint32)&SceneIdSolSanctumElementalStarRoom)
extern char SceneIdSolSanctumEruption;
#define SCENE_SOL_SANCTUM_ERUPTION ((Sint32)&SceneIdSolSanctumEruption)
extern char SceneIdSolEntrance;
#define SCENE_SOL_ENTRANCE ((Sint32)&SceneIdSolEntrance)
extern char SceneIdVault;
#define SCENE_VAULT ((Sint32)&SceneIdVault)
// A rooms map drawn in logs, all of them Vault's.
extern char SceneIdLogRoomsA;
#define SCENE_LOG_ROOMS_A ((Sint32)&SceneIdLogRoomsA)
// A rooms map of more than one place, drawn in stone.
extern char SceneIdStoneRooms;
#define SCENE_STONE_ROOMS ((Sint32)&SceneIdStoneRooms)
extern char SceneIdVaultRevisit;
#define SCENE_VAULT_REVISIT ((Sint32)&SceneIdVaultRevisit)
// A rooms map drawn in logs, all of them Vault's.
extern char SceneIdLogRoomsB;
#define SCENE_LOG_ROOMS_B ((Sint32)&SceneIdLogRoomsB)
extern char SceneIdGomaCaveEntrance;
#define SCENE_GOMA_CAVE_ENTRANCE ((Sint32)&SceneIdGomaCaveEntrance)
extern char SceneIdGomaCavePond;
#define SCENE_GOMA_CAVE_POND ((Sint32)&SceneIdGomaCavePond)
extern char SceneIdGomaCavePillar;
#define SCENE_GOMA_CAVE_PILLAR ((Sint32)&SceneIdGomaCavePillar)
extern char SceneIdGomaCaveStream;
#define SCENE_GOMA_CAVE_STREAM ((Sint32)&SceneIdGomaCaveStream)
extern char SceneIdGomaCaveBridge;
#define SCENE_GOMA_CAVE_BRIDGE ((Sint32)&SceneIdGomaCaveBridge)
extern char SceneIdBilibin;
#define SCENE_BILIBIN ((Sint32)&SceneIdBilibin)
// A rooms map drawn as cottages, all of them Bilibin's.
extern char SceneIdCottageRoomsC;
#define SCENE_COTTAGE_ROOMS_C ((Sint32)&SceneIdCottageRoomsC)
extern char SceneIdBilibinTreasury;
#define SCENE_BILIBIN_TREASURY ((Sint32)&SceneIdBilibinTreasury)
extern char SceneIdMcCoyPalace;
#define SCENE_MC_COY_PALACE ((Sint32)&SceneIdMcCoyPalace)
extern char SceneIdMcCoyPalaceGrounds;
#define SCENE_MC_COY_PALACE_GROUNDS ((Sint32)&SceneIdMcCoyPalaceGrounds)
extern char SceneIdBilibinBarricade;
#define SCENE_BILIBIN_BARRICADE ((Sint32)&SceneIdBilibinBarricade)
extern char SceneIdKolima;
#define SCENE_KOLIMA ((Sint32)&SceneIdKolima)
// A rooms map drawn in logs, all of them Kolima's.
extern char SceneIdLogRoomsC;
#define SCENE_LOG_ROOMS_C ((Sint32)&SceneIdLogRoomsC)
extern char SceneIdKolimaTunnel;
#define SCENE_KOLIMA_TUNNEL ((Sint32)&SceneIdKolimaTunnel)
extern char SceneIdKolimaBridge;
#define SCENE_KOLIMA_BRIDGE ((Sint32)&SceneIdKolimaBridge)
extern char SceneIdKolimaForestEntrance;
#define SCENE_KOLIMA_FOREST_ENTRANCE ((Sint32)&SceneIdKolimaForestEntrance)
extern char SceneIdKolimaForestGlade;
#define SCENE_KOLIMA_FOREST_GLADE ((Sint32)&SceneIdKolimaForestGlade)
extern char SceneIdKolimaForestCliff;
#define SCENE_KOLIMA_FOREST_CLIFF ((Sint32)&SceneIdKolimaForestCliff)
extern char SceneIdKolimaForestFloodgate;
#define SCENE_KOLIMA_FOREST_FLOODGATE ((Sint32)&SceneIdKolimaForestFloodgate)
extern char SceneIdKolimaForestTree;
#define SCENE_KOLIMA_FOREST_TREE ((Sint32)&SceneIdKolimaForestTree)
// A rooms map drawn inside a tree.
extern char SceneIdTreeRooms;
#define SCENE_TREE_ROOMS ((Sint32)&SceneIdTreeRooms)
extern char SceneIdTretTreeBranch;
#define SCENE_TRET_TREE_BRANCH ((Sint32)&SceneIdTretTreeBranch)
extern char SceneIdBilibinCaveIce;
#define SCENE_BILIBIN_CAVE_ICE ((Sint32)&SceneIdBilibinCaveIce)
extern char SceneIdBilibinCaveRapier;
#define SCENE_BILIBIN_CAVE_RAPIER ((Sint32)&SceneIdBilibinCaveRapier)
extern char SceneIdBilibinCaveEntrance;
#define SCENE_BILIBIN_CAVE_ENTRANCE ((Sint32)&SceneIdBilibinCaveEntrance)
extern char SceneIdImil;
#define SCENE_IMIL ((Sint32)&SceneIdImil)
// A rooms map drawn in ice, all of them Imil's.
extern char SceneIdIceRooms;
#define SCENE_ICE_ROOMS ((Sint32)&SceneIdIceRooms)
extern char SceneIdImilFallsCave;
#define SCENE_IMIL_FALLS_CAVE ((Sint32)&SceneIdImilFallsCave)
extern char SceneIdMercuryLighthouseEntrance;
#define SCENE_MERCURY_LIGHTHOUSE_ENTRANCE                                      \
    ((Sint32)&SceneIdMercuryLighthouseEntrance)
extern char SceneIdMercuryLighthouseLower;
#define SCENE_MERCURY_LIGHTHOUSE_LOWER ((Sint32)&SceneIdMercuryLighthouseLower)
extern char SceneIdMercuryLighthouseMiddle;
#define SCENE_MERCURY_LIGHTHOUSE_MIDDLE                                        \
    ((Sint32)&SceneIdMercuryLighthouseMiddle)
extern char SceneIdMercuryLighthouseUpper;
#define SCENE_MERCURY_LIGHTHOUSE_UPPER ((Sint32)&SceneIdMercuryLighthouseUpper)
extern char SceneIdMercuryLighthouseExterior;
#define SCENE_MERCURY_LIGHTHOUSE_EXTERIOR                                      \
    ((Sint32)&SceneIdMercuryLighthouseExterior)
extern char SceneIdMercuryLighthouseAerie;
#define SCENE_MERCURY_LIGHTHOUSE_AERIE ((Sint32)&SceneIdMercuryLighthouseAerie)
extern char SceneIdUnusedMercuryLighthouseAerieCopy;
#define SCENE_UNUSED_MERCURY_LIGHTHOUSE_AERIE_COPY                             \
    ((Sint32)&SceneIdUnusedMercuryLighthouseAerieCopy)
extern char SceneIdFuchinTempleGrounds;
#define SCENE_FUCHIN_TEMPLE_GROUNDS ((Sint32)&SceneIdFuchinTempleGrounds)
// A rooms map drawn in red lacquer, of more than one place.
extern char SceneIdLacquerRoomsA;
#define SCENE_LACQUER_ROOMS_A ((Sint32)&SceneIdLacquerRoomsA)
extern char SceneIdFuchinFallsCaveEntrance;
#define SCENE_FUCHIN_FALLS_CAVE_ENTRANCE                                       \
    ((Sint32)&SceneIdFuchinFallsCaveEntrance)
extern char SceneIdFuchinFallsCaveZephyr;
#define SCENE_FUCHIN_FALLS_CAVE_ZEPHYR ((Sint32)&SceneIdFuchinFallsCaveZephyr)
extern char SceneIdFuchinFallsCaveDragonsEye;
#define SCENE_FUCHIN_FALLS_CAVE_DRAGONS_EYE                                    \
    ((Sint32)&SceneIdFuchinFallsCaveDragonsEye)
extern char SceneIdFuchinFallsCaveArcticBlade;
#define SCENE_FUCHIN_FALLS_CAVE_ARCTIC_BLADE                                   \
    ((Sint32)&SceneIdFuchinFallsCaveArcticBlade)
extern char SceneIdFuchinFallsCaveOrbOfForce;
#define SCENE_FUCHIN_FALLS_CAVE_ORB_OF_FORCE                                   \
    ((Sint32)&SceneIdFuchinFallsCaveOrbOfForce)
extern char SceneIdFuchinFallsCaveDragonStatue;
#define SCENE_FUCHIN_FALLS_CAVE_DRAGON_STATUE                                  \
    ((Sint32)&SceneIdFuchinFallsCaveDragonStatue)
extern char SceneIdMogallForestSign;
#define SCENE_MOGALL_FOREST_SIGN ((Sint32)&SceneIdMogallForestSign)
extern char SceneIdMogallForestQuartz;
#define SCENE_MOGALL_FOREST_QUARTZ ((Sint32)&SceneIdMogallForestQuartz)
extern char SceneIdMogallForestKillerApe;
#define SCENE_MOGALL_FOREST_KILLER_APE ((Sint32)&SceneIdMogallForestKillerApe)
extern char SceneIdMogallForestSidePaths;
#define SCENE_MOGALL_FOREST_SIDE_PATHS ((Sint32)&SceneIdMogallForestSidePaths)
extern char SceneIdXian;
#define SCENE_XIAN ((Sint32)&SceneIdXian)
// A rooms map drawn in red lacquer, all of them Xian's.
extern char SceneIdLacquerRoomsB;
#define SCENE_LACQUER_ROOMS_B ((Sint32)&SceneIdLacquerRoomsB)
extern char SceneIdAlpineCrossing;
#define SCENE_ALPINE_CROSSING ((Sint32)&SceneIdAlpineCrossing)
extern char SceneIdAltin;
#define SCENE_ALTIN ((Sint32)&SceneIdAltin)
// A rooms map drawn as cottages, all of them Altin's.
extern char SceneIdCottageRoomsD;
#define SCENE_COTTAGE_ROOMS_D ((Sint32)&SceneIdCottageRoomsD)
extern char SceneIdAltinPeakFirstWaterBeast;
#define SCENE_ALTIN_PEAK_FIRST_WATER_BEAST                                     \
    ((Sint32)&SceneIdAltinPeakFirstWaterBeast)
extern char SceneIdAltinPeakRailTunnel;
#define SCENE_ALTIN_PEAK_RAIL_TUNNEL ((Sint32)&SceneIdAltinPeakRailTunnel)
extern char SceneIdAltinPeakSecondWaterBeast;
#define SCENE_ALTIN_PEAK_SECOND_WATER_BEAST                                    \
    ((Sint32)&SceneIdAltinPeakSecondWaterBeast)
extern char SceneIdAltinPeakSouthEntrance;
#define SCENE_ALTIN_PEAK_SOUTH_ENTRANCE ((Sint32)&SceneIdAltinPeakSouthEntrance)
extern char SceneIdAltinPeakThirdWaterBeast;
#define SCENE_ALTIN_PEAK_THIRD_WATER_BEAST                                     \
    ((Sint32)&SceneIdAltinPeakThirdWaterBeast)
extern char SceneIdAltinPeakPool;
#define SCENE_ALTIN_PEAK_POOL ((Sint32)&SceneIdAltinPeakPool)
extern char SceneIdAltinPeakSpritz;
#define SCENE_ALTIN_PEAK_SPRITZ ((Sint32)&SceneIdAltinPeakSpritz)
extern char SceneIdAltinPeakJunction;
#define SCENE_ALTIN_PEAK_JUNCTION ((Sint32)&SceneIdAltinPeakJunction)
extern char SceneIdAltinPeakFallingRocks;
#define SCENE_ALTIN_PEAK_FALLING_ROCKS ((Sint32)&SceneIdAltinPeakFallingRocks)
extern char SceneIdAltinPeakHydrosStatue;
#define SCENE_ALTIN_PEAK_HYDROS_STATUE ((Sint32)&SceneIdAltinPeakHydrosStatue)
extern char SceneIdAltinPeakWestExit;
#define SCENE_ALTIN_PEAK_WEST_EXIT ((Sint32)&SceneIdAltinPeakWestExit)
extern char SceneIdLamaTemple;
#define SCENE_LAMA_TEMPLE ((Sint32)&SceneIdLamaTemple)
extern char SceneIdLamakanDesertEast;
#define SCENE_LAMAKAN_DESERT_EAST ((Sint32)&SceneIdLamakanDesertEast)
extern char SceneIdLamakanDesertSmog;
#define SCENE_LAMAKAN_DESERT_SMOG ((Sint32)&SceneIdLamakanDesertSmog)
extern char SceneIdLamakanDesertManticore;
#define SCENE_LAMAKAN_DESERT_MANTICORE ((Sint32)&SceneIdLamakanDesertManticore)
extern char SceneIdLamakanDesertCave;
#define SCENE_LAMAKAN_DESERT_CAVE ((Sint32)&SceneIdLamakanDesertCave)
extern char SceneIdValeCaveMouth;
#define SCENE_VALE_CAVE_MOUTH ((Sint32)&SceneIdValeCaveMouth)
extern char SceneIdValeCaveKite;
#define SCENE_VALE_CAVE_KITE ((Sint32)&SceneIdValeCaveKite)
extern char SceneIdValeCaveLogs;
#define SCENE_VALE_CAVE_LOGS ((Sint32)&SceneIdValeCaveLogs)
extern char SceneIdVaultCavePassage;
#define SCENE_VAULT_CAVE_PASSAGE ((Sint32)&SceneIdVaultCavePassage)
extern char SceneIdVaultCaveVambrace;
#define SCENE_VAULT_CAVE_VAMBRACE ((Sint32)&SceneIdVaultCaveVambrace)
extern char SceneIdVaultCaveMouth;
#define SCENE_VAULT_CAVE_MOUTH ((Sint32)&SceneIdVaultCaveMouth)
extern char SceneIdKalay;
#define SCENE_KALAY ((Sint32)&SceneIdKalay)
// A rooms map drawn in stucco, all of them Kalay's.
extern char SceneIdStuccoRoomsA;
#define SCENE_STUCCO_ROOMS_A ((Sint32)&SceneIdStuccoRoomsA)
extern char SceneIdKalaySanctum;
#define SCENE_KALAY_SANCTUM ((Sint32)&SceneIdKalaySanctum)
extern char SceneIdHammetPalaceGrounds;
#define SCENE_HAMMET_PALACE_GROUNDS ((Sint32)&SceneIdHammetPalaceGrounds)
extern char SceneIdHammetPalace;
#define SCENE_HAMMET_PALACE ((Sint32)&SceneIdHammetPalace)
extern char SceneIdLunpa;
#define SCENE_LUNPA ((Sint32)&SceneIdLunpa)
// A rooms map cut into rock, of more than one place.
extern char SceneIdRockRooms;
#define SCENE_ROCK_ROOMS ((Sint32)&SceneIdRockRooms)
extern char SceneIdWestLunpaCave;
#define SCENE_WEST_LUNPA_CAVE ((Sint32)&SceneIdWestLunpaCave)
extern char SceneIdKalayDocks;
#define SCENE_KALAY_DOCKS ((Sint32)&SceneIdKalayDocks)
// A rooms map drawn as cottages, of more than one place.
extern char SceneIdCottageRoomsE;
#define SCENE_COTTAGE_ROOMS_E ((Sint32)&SceneIdCottageRoomsE)
extern char SceneIdTolbiShipDeck;
#define SCENE_TOLBI_SHIP_DECK ((Sint32)&SceneIdTolbiShipDeck)
extern char SceneIdTolbiShipMast;
#define SCENE_TOLBI_SHIP_MAST ((Sint32)&SceneIdTolbiShipMast)
// A rooms map drawn as a ship's cabins.
extern char SceneIdShipRooms;
#define SCENE_SHIP_ROOMS ((Sint32)&SceneIdShipRooms)
extern char SceneIdTolbiDocks;
#define SCENE_TOLBI_DOCKS ((Sint32)&SceneIdTolbiDocks)
extern char SceneIdCrossboneIsle;
#define SCENE_CROSSBONE_ISLE ((Sint32)&SceneIdCrossboneIsle)
extern char SceneIdCrossboneIsleCaveEntrance;
#define SCENE_CROSSBONE_ISLE_CAVE_ENTRANCE                                     \
    ((Sint32)&SceneIdCrossboneIsleCaveEntrance)
extern char SceneIdCrossboneIsleSteppingStones;
#define SCENE_CROSSBONE_ISLE_STEPPING_STONES                                   \
    ((Sint32)&SceneIdCrossboneIsleSteppingStones)
extern char SceneIdCrossboneIsleIcePillars;
#define SCENE_CROSSBONE_ISLE_ICE_PILLARS                                       \
    ((Sint32)&SceneIdCrossboneIsleIcePillars)
extern char SceneIdCrossboneIsleKeys;
#define SCENE_CROSSBONE_ISLE_KEYS ((Sint32)&SceneIdCrossboneIsleKeys)
extern char SceneIdCrossboneIsleStatues;
#define SCENE_CROSSBONE_ISLE_STATUES ((Sint32)&SceneIdCrossboneIsleStatues)
extern char SceneIdCrossboneIsleFloodgate;
#define SCENE_CROSSBONE_ISLE_FLOODGATE ((Sint32)&SceneIdCrossboneIsleFloodgate)
extern char SceneIdCrossboneIsleBane;
#define SCENE_CROSSBONE_ISLE_BANE ((Sint32)&SceneIdCrossboneIsleBane)
extern char SceneIdCrossboneIsleStackedPillars;
#define SCENE_CROSSBONE_ISLE_STACKED_PILLARS                                   \
    ((Sint32)&SceneIdCrossboneIsleStackedPillars)
extern char SceneIdCrossboneIsleDragonStatue;
#define SCENE_CROSSBONE_ISLE_DRAGON_STATUE                                     \
    ((Sint32)&SceneIdCrossboneIsleDragonStatue)
extern char SceneIdCrossboneIsleFloatingLogs;
#define SCENE_CROSSBONE_ISLE_FLOATING_LOGS                                     \
    ((Sint32)&SceneIdCrossboneIsleFloatingLogs)
extern char SceneIdCrossboneIslePier;
#define SCENE_CROSSBONE_ISLE_PIER ((Sint32)&SceneIdCrossboneIslePier)
extern char SceneIdPirateShip;
#define SCENE_PIRATE_SHIP ((Sint32)&SceneIdPirateShip)
extern char SceneIdCrossboneIsleFirstFloor;
#define SCENE_CROSSBONE_ISLE_FIRST_FLOOR                                       \
    ((Sint32)&SceneIdCrossboneIsleFirstFloor)
extern char SceneIdCrossboneIsleSecondFloor;
#define SCENE_CROSSBONE_ISLE_SECOND_FLOOR                                      \
    ((Sint32)&SceneIdCrossboneIsleSecondFloor)
extern char SceneIdCrossboneIsleThirdFloor;
#define SCENE_CROSSBONE_ISLE_THIRD_FLOOR                                       \
    ((Sint32)&SceneIdCrossboneIsleThirdFloor)
extern char SceneIdCrossboneIsleFourthFloor;
#define SCENE_CROSSBONE_ISLE_FOURTH_FLOOR                                      \
    ((Sint32)&SceneIdCrossboneIsleFourthFloor)
extern char SceneIdCrossboneIsleFifthFloor;
#define SCENE_CROSSBONE_ISLE_FIFTH_FLOOR                                       \
    ((Sint32)&SceneIdCrossboneIsleFifthFloor)
extern char SceneIdCrossboneIsleSixthFloor;
#define SCENE_CROSSBONE_ISLE_SIXTH_FLOOR                                       \
    ((Sint32)&SceneIdCrossboneIsleSixthFloor)
extern char SceneIdCrossboneIsleSeventhFloor;
#define SCENE_CROSSBONE_ISLE_SEVENTH_FLOOR                                     \
    ((Sint32)&SceneIdCrossboneIsleSeventhFloor)
extern char SceneIdCrossboneIsleEighthFloor;
#define SCENE_CROSSBONE_ISLE_EIGHTH_FLOOR                                      \
    ((Sint32)&SceneIdCrossboneIsleEighthFloor)
extern char SceneIdCrossboneIsleNinthFloor;
#define SCENE_CROSSBONE_ISLE_NINTH_FLOOR                                       \
    ((Sint32)&SceneIdCrossboneIsleNinthFloor)
extern char SceneIdTolbi;
#define SCENE_TOLBI ((Sint32)&SceneIdTolbi)
// A rooms map drawn in stucco, all of them Tolbi's.
extern char SceneIdStuccoRoomsB;
#define SCENE_STUCCO_ROOMS_B ((Sint32)&SceneIdStuccoRoomsB)
// A rooms map drawn in stucco, both of them Tolbi's.
extern char SceneIdStuccoRoomsC;
#define SCENE_STUCCO_ROOMS_C ((Sint32)&SceneIdStuccoRoomsC)
extern char SceneIdBabiPalace;
#define SCENE_BABI_PALACE ((Sint32)&SceneIdBabiPalace)
extern char SceneIdBabiPalaceEntrance;
#define SCENE_BABI_PALACE_ENTRANCE ((Sint32)&SceneIdBabiPalaceEntrance)
extern char SceneIdColosseum;
#define SCENE_COLOSSEUM ((Sint32)&SceneIdColosseum)
extern char SceneIdColosseumTunnel;
#define SCENE_COLOSSEUM_TUNNEL ((Sint32)&SceneIdColosseumTunnel)
extern char SceneIdColosseumEntrance;
#define SCENE_COLOSSEUM_ENTRANCE ((Sint32)&SceneIdColosseumEntrance)
extern char SceneIdColosseumAzartMatch;
#define SCENE_COLOSSEUM_AZART_MATCH ((Sint32)&SceneIdColosseumAzartMatch)
extern char SceneIdColosseumSatrageMatch;
#define SCENE_COLOSSEUM_SATRAGE_MATCH ((Sint32)&SceneIdColosseumSatrageMatch)
extern char SceneIdColosseumNavampaMatch;
#define SCENE_COLOSSEUM_NAVAMPA_MATCH ((Sint32)&SceneIdColosseumNavampaMatch)
extern char SceneIdAltmillerCaveEntrance;
#define SCENE_ALTMILLER_CAVE_ENTRANCE ((Sint32)&SceneIdAltmillerCaveEntrance)
extern char SceneIdAltmillerCaveBabi;
#define SCENE_ALTMILLER_CAVE_BABI ((Sint32)&SceneIdAltmillerCaveBabi)
extern char SceneIdAltmillerCaveVialChest;
#define SCENE_ALTMILLER_CAVE_VIAL_CHEST ((Sint32)&SceneIdAltmillerCaveVialChest)
extern char SceneIdAltmillerCaveSquall;
#define SCENE_ALTMILLER_CAVE_SQUALL ((Sint32)&SceneIdAltmillerCaveSquall)
extern char SceneIdAltmillerCaveCookieChest;
#define SCENE_ALTMILLER_CAVE_COOKIE_CHEST                                      \
    ((Sint32)&SceneIdAltmillerCaveCookieChest)
extern char SceneIdAltmillerCaveDraught;
#define SCENE_ALTMILLER_CAVE_DRAUGHT ((Sint32)&SceneIdAltmillerCaveDraught)
extern char SceneIdGondowanPassage;
#define SCENE_GONDOWAN_PASSAGE ((Sint32)&SceneIdGondowanPassage)
extern char SceneIdKalayTunnelEntrance;
#define SCENE_KALAY_TUNNEL_ENTRANCE ((Sint32)&SceneIdKalayTunnelEntrance)
extern char SceneIdKalayTunnelCave;
#define SCENE_KALAY_TUNNEL_CAVE ((Sint32)&SceneIdKalayTunnelCave)
extern char SceneIdKalayTunnelPassage;
#define SCENE_KALAY_TUNNEL_PASSAGE ((Sint32)&SceneIdKalayTunnelPassage)
extern char SceneIdKalayTunnelTreasureRoom;
#define SCENE_KALAY_TUNNEL_TREASURE_ROOM                                       \
    ((Sint32)&SceneIdKalayTunnelTreasureRoom)
extern char SceneIdGondowanCaveRiver;
#define SCENE_GONDOWAN_CAVE_RIVER ((Sint32)&SceneIdGondowanCaveRiver)
extern char SceneIdGondowanCave;
#define SCENE_GONDOWAN_CAVE ((Sint32)&SceneIdGondowanCave)
extern char SceneIdLunpaFortressGates;
#define SCENE_LUNPA_FORTRESS_GATES ((Sint32)&SceneIdLunpaFortressGates)
extern char SceneIdLunpaFortressGroundFloor;
#define SCENE_LUNPA_FORTRESS_GROUND_FLOOR                                      \
    ((Sint32)&SceneIdLunpaFortressGroundFloor)
extern char SceneIdLunpaFortressUpperFloor;
#define SCENE_LUNPA_FORTRESS_UPPER_FLOOR                                       \
    ((Sint32)&SceneIdLunpaFortressUpperFloor)
extern char SceneIdLunpaFortressCave;
#define SCENE_LUNPA_FORTRESS_CAVE ((Sint32)&SceneIdLunpaFortressCave)
extern char SceneIdLunpaFortressToadonpa;
#define SCENE_LUNPA_FORTRESS_TOADONPA ((Sint32)&SceneIdLunpaFortressToadonpa)
extern char SceneIdSuhallaDesertNorth;
#define SCENE_SUHALLA_DESERT_NORTH ((Sint32)&SceneIdSuhallaDesertNorth)
extern char SceneIdSuhallaDesertSouth;
#define SCENE_SUHALLA_DESERT_SOUTH ((Sint32)&SceneIdSuhallaDesertSouth)
extern char SceneIdSuhallaDesertCaves;
#define SCENE_SUHALLA_DESERT_CAVES ((Sint32)&SceneIdSuhallaDesertCaves)
extern char SceneIdSuhalla;
#define SCENE_SUHALLA ((Sint32)&SceneIdSuhalla)
// A rooms map drawn in timber, all of them Suhalla's.
extern char SceneIdTimberRoomsA;
#define SCENE_TIMBER_ROOMS_A ((Sint32)&SceneIdTimberRoomsA)
extern char SceneIdSuhallaGateCheckpoint;
#define SCENE_SUHALLA_GATE_CHECKPOINT ((Sint32)&SceneIdSuhallaGateCheckpoint)
extern char SceneIdSuhallaGateDew;
#define SCENE_SUHALLA_GATE_DEW ((Sint32)&SceneIdSuhallaGateDew)
extern char SceneIdGatewayCave;
#define SCENE_GATEWAY_CAVE ((Sint32)&SceneIdGatewayCave)
extern char SceneIdTunnelRuinsGreatStatue;
#define SCENE_TUNNEL_RUINS_GREAT_STATUE ((Sint32)&SceneIdTunnelRuinsGreatStatue)
extern char SceneIdTunnelRuinsLadyStatues;
#define SCENE_TUNNEL_RUINS_LADY_STATUES ((Sint32)&SceneIdTunnelRuinsLadyStatues)
extern char SceneIdBabiLighthouseStoneDoor;
#define SCENE_BABI_LIGHTHOUSE_STONE_DOOR                                       \
    ((Sint32)&SceneIdBabiLighthouseStoneDoor)
extern char SceneIdBabiLighthouseLuff;
#define SCENE_BABI_LIGHTHOUSE_LUFF ((Sint32)&SceneIdBabiLighthouseLuff)
extern char SceneIdBabiLighthouseEntry;
#define SCENE_BABI_LIGHTHOUSE_ENTRY ((Sint32)&SceneIdBabiLighthouseEntry)
extern char SceneIdRoadToBabiLighthouse;
#define SCENE_ROAD_TO_BABI_LIGHTHOUSE ((Sint32)&SceneIdRoadToBabiLighthouse)
extern char SceneIdLalivero;
#define SCENE_LALIVERO ((Sint32)&SceneIdLalivero)
// The first of Lalivero's two rooms maps, drawn in timber.
extern char SceneIdTimberRoomsB;
#define SCENE_TIMBER_ROOMS_B ((Sint32)&SceneIdTimberRoomsB)
// The second of Lalivero's two rooms maps, drawn in timber.
extern char SceneIdTimberRoomsC;
#define SCENE_TIMBER_ROOMS_C ((Sint32)&SceneIdTimberRoomsC)
extern char SceneIdVenusLighthouseEntry;
#define SCENE_VENUS_LIGHTHOUSE_ENTRY ((Sint32)&SceneIdVenusLighthouseEntry)
extern char SceneIdVenusLighthouseGroundFloor;
#define SCENE_VENUS_LIGHTHOUSE_GROUND_FLOOR                                    \
    ((Sint32)&SceneIdVenusLighthouseGroundFloor)
extern char SceneIdVenusLighthouseFirstFloor;
#define SCENE_VENUS_LIGHTHOUSE_FIRST_FLOOR                                     \
    ((Sint32)&SceneIdVenusLighthouseFirstFloor)
extern char SceneIdVenusLighthouseSecondFloor;
#define SCENE_VENUS_LIGHTHOUSE_SECOND_FLOOR                                    \
    ((Sint32)&SceneIdVenusLighthouseSecondFloor)
extern char SceneIdVenusLighthouseThirdFloor;
#define SCENE_VENUS_LIGHTHOUSE_THIRD_FLOOR                                     \
    ((Sint32)&SceneIdVenusLighthouseThirdFloor)
extern char SceneIdVenusLighthouseFourthFloor;
#define SCENE_VENUS_LIGHTHOUSE_FOURTH_FLOOR                                    \
    ((Sint32)&SceneIdVenusLighthouseFourthFloor)
extern char SceneIdVenusLighthouseAerie;
#define SCENE_VENUS_LIGHTHOUSE_AERIE ((Sint32)&SceneIdVenusLighthouseAerie)
extern char SceneIdLemurianShip;
#define SCENE_LEMURIAN_SHIP ((Sint32)&SceneIdLemurianShip)
extern char SceneIdTolbiSpring;
#define SCENE_TOLBI_SPRING ((Sint32)&SceneIdTolbiSpring)
extern char SceneIdBattleArena;
#define SCENE_BATTLE_ARENA ((Sint32)&SceneIdBattleArena)
// The debug rooms, which only the debug scene selector reaches. Test 0 to Test
// 7 are one room (debug/test_scenes.c), where talking to Flint, Fizz, Forge or
// Gust gives that Djinni.
extern char SceneIdTest0;
#define SCENE_TEST_0 ((Sint32)&SceneIdTest0)
extern char SceneIdTest1;
#define SCENE_TEST_1 ((Sint32)&SceneIdTest1)
extern char SceneIdTest2;
#define SCENE_TEST_2 ((Sint32)&SceneIdTest2)
extern char SceneIdTest3;
#define SCENE_TEST_3 ((Sint32)&SceneIdTest3)
extern char SceneIdTest4;
#define SCENE_TEST_4 ((Sint32)&SceneIdTest4)
extern char SceneIdTest5;
#define SCENE_TEST_5 ((Sint32)&SceneIdTest5)
extern char SceneIdTest6;
#define SCENE_TEST_6 ((Sint32)&SceneIdTest6)
extern char SceneIdTest7;
#define SCENE_TEST_7 ((Sint32)&SceneIdTest7)
// Increase item and level, whose actors raise the party's levels and give any
// item (debug/level.c).
extern char SceneIdIncreaseItemAndLevel;
#define SCENE_INCREASE_ITEM_AND_LEVEL ((Sint32)&SceneIdIncreaseItemAndLevel)
// Menu test, whose actors each test the menus, the shops or the bags
// (debug/test.c).
extern char SceneIdMenuTest;
#define SCENE_MENU_TEST ((Sint32)&SceneIdMenuTest)

#endif
