	.include "enums/area_ids.inc"
	.include "enums/game/main_routine_state.inc"

@ Every scene (SCENE), in the order that numbers them: a named row gives
@ SceneIdNAME its number, which C reads at link time (scene_ids.h). Each row is
@ the overlay the scene loads, by the name its row of the resource directory
@ gives it (OverlayIdNAME), its area (AREA_ID), its type (SCENE_TYPE)
@ and its map, by the name its row of MapsWork gives it (MapIndexNAME,
@ map/resources.s).
	.macro scene name, overlay:req, area:req, kind:req, map:req
	.ifnb \name
	.global SceneId\name
	.equiv SceneId\name, (. - ScenesWork) / 8
	.endif
	.2byte OverlayId\overlay
	.byte \area, \kind
	.2byte MapIndex\map, 0
	.endm

	.section .rodata
	.balign 4
	.global ScenesWork
ScenesWork:
	scene Title, Title, AREA_TITLE_SCREEN, SCENE_TYPE_OTHER, EmptyMap
	scene FileScreen, FileScreen, AREA_CLEAR_DATA, SCENE_TYPE_OTHER, EmptyMap
	scene WorldMap, WorldMap, AREA_WORLD_MAP, SCENE_TYPE_OTHER, World
	scene ValePrologue, ValePrologue, AREA_VALE, SCENE_TYPE_TOWN, ValePrologue
	scene Vale, Vale, AREA_VALE, SCENE_TYPE_TOWN, Vale
	scene ValePlaza, ValePlaza, AREA_VALE, SCENE_TYPE_TOWN, ValePlaza
	scene ValeKradensCottage, ValeKradensCottage, AREA_VALE, SCENE_TYPE_TOWN, ValeKradensCottage
	scene CottageRoomsA, CottageRoomsA, AREA_VALE, SCENE_TYPE_TOWN, CottageRoomsA
	scene CottageRoomsB, CottageRoomsB, AREA_VALE, SCENE_TYPE_TOWN, CottageRoomsB
	scene Sanctum, Sanctum, AREA_VALE, SCENE_TYPE_TOWN, Sanctum
	scene ValeEruption, ValeEruption, AREA_VALE, SCENE_TYPE_TOWN, ValeEruption
	scene SolSanctumLunaSolRooms, SolSanctumLunaSolRooms, AREA_SOL_SANCTUM, SCENE_TYPE_OTHER, SolSanctumLunaSolRooms
	scene SolSanctumStatue, SolSanctumStatue, AREA_SOL_SANCTUM, SCENE_TYPE_OTHER, SolSanctumStatue
	scene SolSanctumPsynergyStone, SolSanctumPsynergyStone, AREA_SOL_SANCTUM, SCENE_TYPE_OTHER, SolSanctumPsynergyStone
	scene SolSanctumMaze, SolSanctumMaze, AREA_SOL_SANCTUM, SCENE_TYPE_OTHER, SolSanctumMaze
	scene SolSanctumCorridor, SolSanctumCorridor, AREA_SOL_SANCTUM, SCENE_TYPE_OTHER, SolSanctumCorridor
	scene SolSanctumReliefs, SolSanctumEntrance, AREA_SOL_SANCTUM, SCENE_TYPE_OTHER, SolSanctumReliefs
	scene SolSanctumElementalStarRoom, SolSanctumElementalStarRoom, AREA_SOL_SANCTUM, SCENE_TYPE_OTHER, SolSanctumElementalStarRoom
	scene SolSanctumEruption, SolSanctumEruption, AREA_SOL_SANCTUM, SCENE_TYPE_OTHER, SolSanctumEruption
	scene SolEntrance, SolSanctumEntrance, AREA_SOL_SANCTUM, SCENE_TYPE_OTHER, SolEntrance
	scene Vault, Vault, AREA_VAULT, SCENE_TYPE_TOWN, Vault
	scene LogRoomsA, LogRoomsA, AREA_VAULT, SCENE_TYPE_TOWN, VaultLogRooms
	scene StoneRooms, StoneRooms, AREA_VAULT, SCENE_TYPE_TOWN, StoneRooms
	scene VaultRevisit, VaultRevisit, AREA_VAULT, SCENE_TYPE_TOWN, Vault
	scene LogRoomsB, LogRoomsB, AREA_VAULT, SCENE_TYPE_TOWN, VaultLogRooms
	scene GomaCaveEntrance, GomaCaveEntrance, AREA_GOMA_CAVE_ENTRANCE, SCENE_TYPE_OTHER, GomaCaveEntrance
	scene GomaCavePond, GomaCavePond, AREA_GOMA_CAVE, SCENE_TYPE_OTHER, GomaCavePond
	scene GomaCavePillar, GomaCavePillar, AREA_GOMA_CAVE, SCENE_TYPE_OTHER, GomaCavePillar
	scene GomaCaveStream, GomaCaveStream, AREA_GOMA_CAVE, SCENE_TYPE_OTHER, GomaCaveStream
	scene GomaCaveBridge, GomaCaveStream, AREA_GOMA_CAVE, SCENE_TYPE_OTHER, GomaCaveBridge
	scene Bilibin, Bilibin, AREA_BILIBIN, SCENE_TYPE_TOWN, Bilibin
	scene CottageRoomsC, CottageRoomsC, AREA_BILIBIN, SCENE_TYPE_TOWN, CottageRoomsC
	scene BilibinTreasury, Bilibin, AREA_BILIBIN, SCENE_TYPE_TOWN, BilibinTreasury
	scene McCoyPalace, McCoyPalace, AREA_MCCOYS_PALACE, SCENE_TYPE_TOWN, McCoyPalace
	scene McCoyPalaceGrounds, McCoyPalaceGrounds, AREA_MCCOYS_PALACE, SCENE_TYPE_TOWN, McCoyPalaceGrounds
	scene BilibinBarricade, Bilibin, AREA_BILIBIN_BARRICADE, SCENE_TYPE_OTHER, BilibinBarricade
	scene Kolima, Kolima, AREA_KOLIMA, SCENE_TYPE_TOWN, Kolima
	scene LogRoomsC, LogRoomsC, AREA_KOLIMA, SCENE_TYPE_TOWN, LogRoomsC
	scene KolimaTunnel, Kolima, AREA_KOLIMA, SCENE_TYPE_TOWN, KolimaTunnel
	scene KolimaBridge, Kolima, AREA_KOLIMA_BRIDGE, SCENE_TYPE_OTHER, KolimaBridge
	scene KolimaForestEntrance, KolimaForestEntrance, AREA_KOLIMA_FOREST, SCENE_TYPE_OTHER, KolimaForestEntrance
	scene KolimaForestGlade, KolimaForestGlade, AREA_KOLIMA_FOREST, SCENE_TYPE_OTHER, KolimaForestGlade
	scene KolimaForestCliff, KolimaForestCliff, AREA_KOLIMA_FOREST, SCENE_TYPE_OTHER, KolimaForestCliff
	scene KolimaForestFloodgate, KolimaForestFloodgate, AREA_KOLIMA_FOREST, SCENE_TYPE_OTHER, KolimaForestFloodgate
	scene KolimaForestTree, KolimaForestTree, AREA_KOLIMA_FOREST, SCENE_TYPE_OTHER, KolimaForestTree
	scene TreeRooms, TreeRooms, AREA_TRET_TREE, SCENE_TYPE_OTHER, TreeRooms
	scene TretTreeBranch, TretTreeBranch, AREA_TRET_TREE, SCENE_TYPE_OTHER, TretTreeBranch
	scene BilibinCaveIce, BilibinCave, AREA_BILIBIN_CAVE, SCENE_TYPE_OTHER, BilibinCaveIce
	scene BilibinCaveRapier, BilibinCave, AREA_BILIBIN_CAVE, SCENE_TYPE_OTHER, BilibinCaveRapier
	scene BilibinCaveEntrance, BilibinCave, AREA_BILIBIN_CAVE_ENTRANCE, SCENE_TYPE_OTHER, BilibinCaveEntrance
	scene Imil, Imil, AREA_IMIL, SCENE_TYPE_TOWN, Imil
	scene IceRooms, Imil, AREA_IMIL, SCENE_TYPE_TOWN, IceRooms
	scene ImilFallsCave, ImilFuchinFalls, AREA_IMIL_FALLS_CAVE, SCENE_TYPE_OTHER, ImilFallsCave
	scene MercuryLighthouseEntrance, MercuryLighthouseEntrance, AREA_MERCURY_LIGHTHOUSE, SCENE_TYPE_OTHER, MercuryLighthouseEntrance
	scene MercuryLighthouseLower, MercuryLighthouse, AREA_MERCURY_LIGHTHOUSE, SCENE_TYPE_OTHER, MercuryLighthouseLower
	scene MercuryLighthouseMiddle, MercuryLighthouse, AREA_MERCURY_LIGHTHOUSE, SCENE_TYPE_OTHER, MercuryLighthouseMiddle
	scene MercuryLighthouseUpper, MercuryLighthouse, AREA_MERCURY_LIGHTHOUSE, SCENE_TYPE_OTHER, MercuryLighthouseUpper
	scene MercuryLighthouseExterior, MercuryLighthouse, AREA_MERCURY_LIGHTHOUSE, SCENE_TYPE_OTHER, MercuryLighthouseExterior
	scene MercuryLighthouseAerie, MercuryLighthouseAerie, AREA_MERCURY_LIGHTHOUSE, SCENE_TYPE_OTHER, MercuryLighthouseAerie
	scene UnusedMercuryLighthouseAerieCopy, MercuryLighthouseAerie, AREA_MERCURY_LIGHTHOUSE, SCENE_TYPE_OTHER, MercuryLighthouseAerie
	scene FuchinTempleGrounds, FuchinTemple, AREA_FUCHIN_TEMPLE, SCENE_TYPE_TOWN, FuchinTempleGrounds
	scene LacquerRoomsA, FuchinTemple, AREA_FUCHIN_TEMPLE, SCENE_TYPE_TOWN, LacquerRoomsA
	scene FuchinFallsCaveEntrance, ImilFuchinFalls, AREA_FUCHIN_FALLS_CAVE, SCENE_TYPE_OTHER, FuchinFallsCaveEntrance
	scene FuchinFallsCaveZephyr, ImilFuchinFalls, AREA_FUCHIN_FALLS_CAVE, SCENE_TYPE_OTHER, FuchinFallsCaveZephyr
	scene FuchinFallsCaveDragonsEye, ImilFuchinFalls, AREA_FUCHIN_FALLS_CAVE, SCENE_TYPE_OTHER, FuchinFallsCaveDragonsEye
	scene FuchinFallsCaveArcticBlade, ImilFuchinFalls, AREA_FUCHIN_FALLS_CAVE, SCENE_TYPE_OTHER, FuchinFallsCaveArcticBlade
	scene FuchinFallsCaveOrbOfForce, ImilFuchinFalls, AREA_FUCHIN_FALLS_CAVE, SCENE_TYPE_OTHER, FuchinFallsCaveOrbOfForce
	scene FuchinFallsCaveDragonStatue, ImilFuchinFalls, AREA_FUCHIN_FALLS_CAVE, SCENE_TYPE_OTHER, FuchinFallsCaveDragonStatue
	scene MogallForestSign, MogallForest, AREA_MOGALL_FOREST, SCENE_TYPE_OTHER, MogallForestSign
	scene MogallForestQuartz, MogallForest, AREA_MOGALL_FOREST, SCENE_TYPE_OTHER, MogallForestQuartz
	scene MogallForestKillerApe, MogallForest, AREA_MOGALL_FOREST, SCENE_TYPE_OTHER, MogallForestKillerApe
	scene MogallForestSidePaths, MogallForest, AREA_MOGALL_FOREST, SCENE_TYPE_OTHER, MogallForestSidePaths
	scene Xian, Xian, AREA_XIAN, SCENE_TYPE_TOWN, Xian
	scene LacquerRoomsB, LacquerRoomsB, AREA_XIAN, SCENE_TYPE_TOWN, LacquerRoomsB
	scene AlpineCrossing, AlpineCrossingLamaTemple, AREA_ALPINE_CROSSING, SCENE_TYPE_OTHER, AlpineCrossing
	scene Altin, Altin, AREA_ALTIN, SCENE_TYPE_TOWN, Altin
	scene CottageRoomsD, Altin, AREA_ALTIN, SCENE_TYPE_TOWN, CottageRoomsD
	scene AltinPeakFirstWaterBeast, AltinPeak, AREA_ALTIN_PEAK, SCENE_TYPE_OTHER, AltinPeakFirstWaterBeast
	scene AltinPeakRailTunnel, AltinPeak, AREA_ALTIN_PEAK, SCENE_TYPE_OTHER, AltinPeakRailTunnel
	scene AltinPeakSecondWaterBeast, AltinPeak, AREA_ALTIN_PEAK, SCENE_TYPE_OTHER, AltinPeakSecondWaterBeast
	scene AltinPeakSouthEntrance, AltinPeak, AREA_ALTIN_PEAK, SCENE_TYPE_OTHER, AltinPeakSouthEntrance
	scene AltinPeakThirdWaterBeast, AltinPeak, AREA_ALTIN_PEAK, SCENE_TYPE_OTHER, AltinPeakThirdWaterBeast
	scene AltinPeakPool, AltinPeak, AREA_ALTIN_PEAK, SCENE_TYPE_OTHER, AltinPeakPool
	scene AltinPeakSpritz, AltinPeak, AREA_ALTIN_PEAK, SCENE_TYPE_OTHER, AltinPeakSpritz
	scene AltinPeakJunction, AltinPeak, AREA_ALTIN_PEAK, SCENE_TYPE_OTHER, AltinPeakJunction
	scene AltinPeakFallingRocks, AltinPeak, AREA_ALTIN_PEAK, SCENE_TYPE_OTHER, AltinPeakFallingRocks
	scene AltinPeakHydrosStatue, AltinPeak, AREA_ALTIN_PEAK, SCENE_TYPE_OTHER, AltinPeakHydrosStatue
	scene AltinPeakWestExit, AltinPeak, AREA_ALTIN_PEAK, SCENE_TYPE_OTHER, AltinPeakWestExit
	scene LamaTemple, AlpineCrossingLamaTemple, AREA_LAMA_TEMPLE, SCENE_TYPE_TOWN, LamaTemple
	scene LamakanDesertEast, LamakanDesert, AREA_LAMAKAN_DESERT, SCENE_TYPE_OTHER, LamakanDesertEast
	scene LamakanDesertSmog, LamakanDesert, AREA_LAMAKAN_DESERT, SCENE_TYPE_OTHER, LamakanDesertSmog
	scene LamakanDesertManticore, LamakanDesert, AREA_LAMAKAN_DESERT, SCENE_TYPE_OTHER, LamakanDesertManticore
	scene LamakanDesertCave, LamakanDesert, AREA_LAMAKAN_DESERT, SCENE_TYPE_OTHER, LamakanDesertCave
	scene ValeCaveMouth, ValeCave, AREA_VALE_CAVE_MOUTH, SCENE_TYPE_OTHER, ValeCaveMouth
	scene ValeCaveKite, ValeCave, AREA_VALE_CAVE, SCENE_TYPE_OTHER, ValeCaveKite
	scene ValeCaveLogs, ValeCave, AREA_VALE_CAVE, SCENE_TYPE_OTHER, ValeCaveLogs
	scene VaultCavePassage, VaultCave, AREA_VAULT_CAVE, SCENE_TYPE_OTHER, VaultCavePassage
	scene VaultCaveVambrace, VaultCave, AREA_VAULT_CAVE, SCENE_TYPE_OTHER, VaultCaveVambrace
	scene VaultCaveMouth, VaultCave, AREA_VAULT_CAVE, SCENE_TYPE_OTHER, VaultCaveMouth
	scene Kalay, Kalay, AREA_KALAY, SCENE_TYPE_TOWN, Kalay
	scene StuccoRoomsA, StuccoRoomsA, AREA_KALAY, SCENE_TYPE_TOWN, StuccoRoomsA
	scene KalaySanctum, StuccoRoomsA, AREA_KALAY, SCENE_TYPE_TOWN, KalaySanctum
	scene HammetPalaceGrounds, Kalay, AREA_HAMMET_PALACE, SCENE_TYPE_TOWN, HammetPalaceGrounds
	scene HammetPalace, HammetPalace, AREA_HAMMET_PALACE, SCENE_TYPE_TOWN, HammetPalace
	scene Lunpa, Lunpa, AREA_LUNPA, SCENE_TYPE_TOWN, Lunpa
	scene RockRooms, RockRooms, AREA_LUNPA, SCENE_TYPE_TOWN, RockRooms
	scene WestLunpaCave, WestLunpaCave, AREA_WEST_LUNPA_CAVE, SCENE_TYPE_OTHER, WestLunpaCave
	scene KalayDocks, KalayTolbiDocks, AREA_KALAY_DOCKS, SCENE_TYPE_TOWN, KalayDocks
	scene CottageRoomsE, KalayTolbiDocks, AREA_KALAY_DOCKS, SCENE_TYPE_TOWN, CottageRoomsE
	scene TolbiShipDeck, TolbiShipDeck, AREA_TOLBI_BOUND_SHIP, SCENE_TYPE_OTHER, TolbiShipDeck
	scene TolbiShipMast, TolbiShipMast, AREA_TOLBI_BOUND_SHIP, SCENE_TYPE_OTHER, TolbiShipMast
	scene ShipRooms, ShipRooms, AREA_TOLBI_BOUND_SHIP, SCENE_TYPE_OTHER, ShipRooms
	scene TolbiDocks, KalayTolbiDocks, AREA_TOLBI_DOCKS, SCENE_TYPE_TOWN, TolbiDocks
	scene CrossboneIsle, CrossboneIsle, AREA_CROSSBONE_ISLE_CAVE, SCENE_TYPE_OTHER, CrossboneIsle
	scene CrossboneIsleCaveEntrance, CrossboneIsle, AREA_CROSSBONE_ISLE_CAVE, SCENE_TYPE_OTHER, CrossboneIsleCave
	scene CrossboneIsleSteppingStones, CrossboneIsleSteppingStones, AREA_CROSSBONE_ISLE_CAVE, SCENE_TYPE_OTHER, CrossboneIsleSteppingStones
	scene CrossboneIsleIcePillars, CrossboneIsleSteppingStones, AREA_CROSSBONE_ISLE_CAVE, SCENE_TYPE_OTHER, CrossboneIsleIcePillars
	scene CrossboneIsleKeys, CrossboneIsleKeys, AREA_CROSSBONE_ISLE_CAVE, SCENE_TYPE_OTHER, CrossboneIsleKeys
	scene CrossboneIsleStatues, CrossboneIsleKeys, AREA_CROSSBONE_ISLE_CAVE, SCENE_TYPE_OTHER, CrossboneIsleStatues
	scene CrossboneIsleFloodgate, CrossboneIsleSteppingStones, AREA_CROSSBONE_ISLE_CAVE, SCENE_TYPE_OTHER, CrossboneIsleFloodgate
	scene CrossboneIsleBane, CrossboneIsleKeys, AREA_CROSSBONE_ISLE_CAVE, SCENE_TYPE_OTHER, CrossboneIsleBane
	scene CrossboneIsleStackedPillars, CrossboneIsleSteppingStones, AREA_CROSSBONE_ISLE_CAVE, SCENE_TYPE_OTHER, CrossboneIsleStackedPillars
	scene CrossboneIsleDragonStatue, CrossboneIsleSteppingStones, AREA_CROSSBONE_ISLE_CAVE, SCENE_TYPE_OTHER, CrossboneIsleDragonStatue
	scene CrossboneIsleFloatingLogs, CrossboneIsle, AREA_CROSSBONE_ISLE_CAVE, SCENE_TYPE_OTHER, CrossboneIsleFloatingLogs
	scene CrossboneIslePier, CrossboneIsle, AREA_CROSSBONE_ISLE_CAVE, SCENE_TYPE_OTHER, CrossboneIslePier
	scene PirateShip, CrossboneIsle, AREA_CROSSBONE_ISLE_CAVE, SCENE_TYPE_OTHER, PirateShip
	scene CrossboneIsleFirstFloor, CrossboneIsle, AREA_CROSSBONE_ISLE_CAVE, SCENE_TYPE_OTHER, CrossboneIsleCave
	scene CrossboneIsleSecondFloor, CrossboneIsle, AREA_CROSSBONE_ISLE_CAVE, SCENE_TYPE_OTHER, CrossboneIsleCave
	scene CrossboneIsleThirdFloor, CrossboneIsle, AREA_CROSSBONE_ISLE_CAVE, SCENE_TYPE_OTHER, CrossboneIsleCave
	scene CrossboneIsleFourthFloor, CrossboneIsle, AREA_CROSSBONE_ISLE_CAVE, SCENE_TYPE_OTHER, CrossboneIsleCave
	scene CrossboneIsleFifthFloor, CrossboneIsle, AREA_CROSSBONE_ISLE_CAVE, SCENE_TYPE_OTHER, CrossboneIsleCave
	scene CrossboneIsleSixthFloor, CrossboneIsle, AREA_CROSSBONE_ISLE_CAVE, SCENE_TYPE_OTHER, CrossboneIsleCave
	scene CrossboneIsleSeventhFloor, CrossboneIsle, AREA_CROSSBONE_ISLE_CAVE, SCENE_TYPE_OTHER, CrossboneIsleCave
	scene CrossboneIsleEighthFloor, CrossboneIsle, AREA_CROSSBONE_ISLE_CAVE, SCENE_TYPE_OTHER, CrossboneIsleCave
	scene CrossboneIsleNinthFloor, CrossboneIsle, AREA_CROSSBONE_ISLE_CAVE, SCENE_TYPE_OTHER, CrossboneIsleCave
	scene Tolbi, Tolbi, AREA_TOLBI, SCENE_TYPE_TOWN, Tolbi
	scene StuccoRoomsB, StuccoRoomsB, AREA_TOLBI, SCENE_TYPE_TOWN, StuccoRoomsB
	scene StuccoRoomsC, TolbiGames, AREA_TOLBI, SCENE_TYPE_TOWN, StuccoRoomsC
	scene BabiPalace, BabiPalace, AREA_BABI_PALACE, SCENE_TYPE_TOWN, BabiPalace
	scene BabiPalaceEntrance, BabiPalace, AREA_BABI_PALACE, SCENE_TYPE_TOWN, BabiPalaceEntrance
	scene Colosseum, ColosseumEntrance, AREA_COLOSSEUM, SCENE_TYPE_OTHER, Colosseum
	scene ColosseumTunnel, ColosseumEntrance, AREA_COLOSSEUM, SCENE_TYPE_OTHER, ColosseumTunnel
	scene ColosseumEntrance, ColosseumEntrance, AREA_COLOSSEUM, SCENE_TYPE_OTHER, ColosseumEntrance
	scene ColosseumAzartMatch, ColosseumAzartMatch, AREA_COLOSSEUM, SCENE_TYPE_OTHER, ColosseumAzartMatch
	scene ColosseumSatrageMatch, ColosseumSatrageMatch, AREA_COLOSSEUM, SCENE_TYPE_OTHER, ColosseumSatrageMatch
	scene ColosseumNavampaMatch, ColosseumNavampaMatch, AREA_COLOSSEUM, SCENE_TYPE_OTHER, ColosseumNavampaMatch
	scene AltmillerCaveEntrance, AltmillerCave, AREA_ALTMILLER_CAVE, SCENE_TYPE_OTHER, AltmillerCaveEntrance
	scene AltmillerCaveBabi, AltmillerCave, AREA_ALTMILLER_CAVE, SCENE_TYPE_OTHER, AltmillerCaveBabi
	scene AltmillerCaveVialChest, AltmillerCave, AREA_ALTMILLER_CAVE, SCENE_TYPE_OTHER, AltmillerCaveVialChest
	scene AltmillerCaveSquall, AltmillerCave, AREA_ALTMILLER_CAVE, SCENE_TYPE_OTHER, AltmillerCaveSquall
	scene AltmillerCaveCookieChest, AltmillerCave, AREA_ALTMILLER_CAVE, SCENE_TYPE_OTHER, AltmillerCaveCookieChest
	scene AltmillerCaveDraught, AltmillerCave, AREA_ALTMILLER_CAVE, SCENE_TYPE_OTHER, AltmillerCaveDraught
	scene GondowanPassage, GondowanCave, AREA_GONDOWAN_PASSAGE, SCENE_TYPE_OTHER, GondowanPassage
	scene KalayTunnelEntrance, Kalay, AREA_KALAY_TUNNEL_ENTRANCE, SCENE_TYPE_OTHER, KalayTunnelEntrance
	scene KalayTunnelCave, Kalay, AREA_KALAY_TUNNEL, SCENE_TYPE_OTHER, KalayTunnelCave
	scene KalayTunnelPassage, Kalay, AREA_KALAY_TUNNEL, SCENE_TYPE_OTHER, KalayTunnelPassage
	scene KalayTunnelTreasureRoom, Kalay, AREA_KALAY_TUNNEL, SCENE_TYPE_OTHER, KalayTunnelTreasureRoom
	scene GondowanCaveRiver, GondowanCave, AREA_GONDOWAN_CAVE, SCENE_TYPE_OTHER, GondowanCaveRiver
	scene GondowanCave, GondowanCave, AREA_GONDOWAN_CAVE, SCENE_TYPE_OTHER, GondowanCave
	scene LunpaFortressGates, Lunpa, AREA_LUNPA_FORTRESS_GATES, SCENE_TYPE_OTHER, LunpaFortressGates
	scene LunpaFortressGroundFloor, LunpaFortress, AREA_LUNPA_FORTRESS, SCENE_TYPE_OTHER, LunpaFortressGroundFloor
	scene LunpaFortressUpperFloor, LunpaFortress, AREA_LUNPA_FORTRESS, SCENE_TYPE_OTHER, LunpaFortressUpperFloor
	scene LunpaFortressCave, LunpaFortress, AREA_LUNPA_FORTRESS, SCENE_TYPE_OTHER, LunpaFortressCave
	scene LunpaFortressToadonpa, LunpaFortress, AREA_LUNPA_FORTRESS, SCENE_TYPE_OTHER, LunpaFortressToadonpa
	scene SuhallaDesertNorth, SuhallaDesert, AREA_SUHALLA_DESERT, SCENE_TYPE_OTHER, SuhallaDesertNorth
	scene SuhallaDesertSouth, SuhallaDesert, AREA_SUHALLA_DESERT, SCENE_TYPE_OTHER, SuhallaDesertSouth
	scene SuhallaDesertCaves, SuhallaDesert, AREA_SUHALLA_DESERT, SCENE_TYPE_OTHER, SuhallaDesertCaves
	scene Suhalla, Suhalla, AREA_SUHALLA, SCENE_TYPE_TOWN, Suhalla
	scene TimberRoomsA, TimberRoomsA, AREA_SUHALLA, SCENE_TYPE_TOWN, TimberRoomsA
	scene SuhallaGateCheckpoint, SuhallaGate, AREA_SUHALLA_GATE, SCENE_TYPE_OTHER, SuhallaGateCheckpoint
	scene SuhallaGateDew, SuhallaGate, AREA_SUHALLA_GATE, SCENE_TYPE_OTHER, SuhallaGateDew
	scene GatewayCave, SuhallaGate, AREA_SUHALLA_GATE, SCENE_TYPE_OTHER, GatewayCave
	scene TunnelRuinsGreatStatue, TunnelRuins, AREA_TUNNEL_RUINS, SCENE_TYPE_OTHER, TunnelRuinsGreatStatue
	scene TunnelRuinsLadyStatues, TunnelRuins, AREA_TUNNEL_RUINS, SCENE_TYPE_OTHER, TunnelRuinsLadyStatues
	scene BabiLighthouseStoneDoor, BabiLighthouse, AREA_BABI_LIGHTHOUSE, SCENE_TYPE_OTHER, BabiLighthouseStoneDoor
	scene BabiLighthouseLuff, BabiLighthouse, AREA_BABI_LIGHTHOUSE, SCENE_TYPE_OTHER, BabiLighthouseLuff
	scene BabiLighthouseEntry, BabiLighthouse, AREA_BABI_LIGHTHOUSE, SCENE_TYPE_OTHER, BabiLighthouseEntry
	scene RoadToBabiLighthouse, BabiLighthouse, AREA_BABI_LIGHTHOUSE, SCENE_TYPE_OTHER, RoadToBabiLighthouse
	scene Lalivero, Lalivero, AREA_LALIVERO, SCENE_TYPE_TOWN, Lalivero
	scene TimberRoomsB, TimberRoomsBc, AREA_LALIVERO, SCENE_TYPE_TOWN, TimberRoomsB
	scene TimberRoomsC, TimberRoomsBc, AREA_LALIVERO, SCENE_TYPE_TOWN, TimberRoomsC
	scene VenusLighthouseEntry, VenusLighthouse, AREA_VENUS_LIGHTHOUSE_ENTRY, SCENE_TYPE_OTHER, VenusEntrance
	scene VenusLighthouseGroundFloor, VenusLighthouse, AREA_VENUS_LIGHTHOUSE_ENTRY, SCENE_TYPE_OTHER, VenusLighthouseGroundFloor
	scene VenusLighthouseFirstFloor, VenusLighthouse, AREA_VENUS_LIGHTHOUSE, SCENE_TYPE_OTHER, VenusLighthouseFirstFloor
	scene VenusLighthouseSecondFloor, VenusLighthouse, AREA_VENUS_LIGHTHOUSE, SCENE_TYPE_OTHER, VenusLighthouseSecondFloor
	scene VenusLighthouseThirdFloor, VenusLighthouse, AREA_VENUS_LIGHTHOUSE, SCENE_TYPE_OTHER, VenusLighthouseThirdFloor
	scene VenusLighthouseFourthFloor, VenusLighthouse, AREA_VENUS_LIGHTHOUSE, SCENE_TYPE_OTHER, VenusLighthouseFourthFloor
	scene VenusLighthouseAerie, VenusLighthouseAerie, AREA_VENUS_LIGHTHOUSE, SCENE_TYPE_OTHER, VenusLighthouseAerie
	scene LemurianShip, LemurianShip, AREA_LEMURIAN_SHIP, SCENE_TYPE_TOWN, LemurianShip
	scene TolbiSpring, TolbiGames, AREA_TOLBI_SPRING, SCENE_TYPE_TOWN, TolbiSpring
	scene BattleArena, BattleArena, AREA_BATTLE_ARENA, SCENE_TYPE_TOWN, BattleArena
	scene Test0, TestScenes, AREA_TEST_0, SCENE_TYPE_OTHER, Test0
	scene Test1, TestScenes, AREA_TEST_1, SCENE_TYPE_OTHER, Test1
	scene Test2, TestScenes, AREA_TEST_2, SCENE_TYPE_OTHER, Test2
	scene Test3, TestScenes, AREA_TEST_3, SCENE_TYPE_OTHER, Test3
	scene Test4, TestScenes, AREA_TEST_4, SCENE_TYPE_OTHER, Test4
	scene Test5, TestScenes, AREA_TEST_5, SCENE_TYPE_OTHER, Test5
	scene Test6, TestScenes, AREA_TEST_6, SCENE_TYPE_OTHER, Test6
	scene Test7, TestScenes, AREA_TEST_7, SCENE_TYPE_OTHER, Test7
	scene IncreaseItemAndLevel, IncreaseItemAndLevel, AREA_INCREASE_ITEM_AND_LEVEL, SCENE_TYPE_OTHER, EmptyMap
	scene MenuTest, MenuTest, AREA_MENU_TEST, SCENE_TYPE_OTHER, EmptyMap
