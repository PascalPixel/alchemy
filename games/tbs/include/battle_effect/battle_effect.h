#ifndef ALCHEMY_BATTLE_EFFECT_H
#define ALCHEMY_BATTLE_EFFECT_H

// The battle effects: the effect kinds an ability plays, and the runners in
// src/battle_effect/ that draw them over the battle, part by part.

#include "types.h"
#include "fixed_math.h"
#include "battle/battle_effect_state.h"
#include "battle/blitter.h"
#include "battle_effect/battle_effect_ids.h"
#include "graphics/render_placement.h"

struct BATTLE_EFFECT_PARM;
struct SCREEN_POINT;
struct PARTICLE;

// The battle-effect module's functions in the order of its stub table
// (src/battle_effect/stubs.s).
Sint32       btEffectBuildBlitter(Sint32 slot,
                                  Sint32 widthShift,
                                  Sint32 heightShift,
                                  Sint32 flags,
                                  Uint32 mode);
void         btEffectRunByIdRange(BATTLE_EFFECT_PARM *args);
void         btEffectRunSummon(BATTLE_EFFECT_PARM *args);
void         btEffectRunFromTable(BATTLE_EFFECT_PARM *args);
void         btEffectRunElementPillar(BATTLE_EFFECT_PARM *args);
void         btEffectRunShatteringOpening(BATTLE_EFFECT_PARM *args);
void         btEffectRunElementBurst(BATTLE_EFFECT_PARM *args);
void         btEffectStartElementStreaks(Sint32 element);
void         btEffectEndElementStreaks(void);

// An effect handler: plays one effect over the battle, tick by tick, and
// returns when it is over.
typedef void (*BATTLE_EFFECT_HANDLER)(BATTLE_EFFECT_PARM *args);

// An effect's variant: the strength of the ability that plays it, from bits 12
// and 13 of its row of AbilityBattleEffects. Most abilities come in threes that
// share an effect, such as Quake, Earthquake and Quake Sphere, and a double or
// triple blow adds one or two. A runner that sets its own variants names them
// beside it.
typedef enum EFFECT_VARIANT
{
    EFFECT_VARIANT_BASIC,    // Quake, Douse, Ply
    EFFECT_VARIANT_STRONGER, // Earthquake, Drench, Ply Well
    EFFECT_VARIANT_STRONGEST // Quake Sphere, Deluge, Pure Ply
} EFFECT_VARIANT;

// The handlers by kind less one (battle_effect_table.c); btEffectRunFromTable
// calls the one an effect's kind selects.
extern BATTLE_EFFECT_HANDLER BattleEffectHandlers[];

// What btEffectBuildCenteredIndexList (unused) reads: a value to find in a
// list, and how many indices either side of it to keep.
typedef struct
{
    Sint32 unused[3];           // no code names it
    Sint32 currentValue;        // the value looked for in values
    Sint32 indexRadius;         // indices kept either side of where it sits
    Sint32 entryLimit;          // indices from this up are dropped
    Sint32 unusedAfterLimit[3]; // no code names it
    Sint16 values[1];           // indexRadius * 2 + 1 values, searched in order
} BATTLE_EFFECT_INDEX_WINDOW;

// The map cell buffer (MapGridMetatileBuffer), which the effects borrow, has
// two views here: RamMapGridMetatileBuffer as bytes, at its fixed address, and
// PARTICLES as particles. The effects use these two, not MapGridMetatileBuffer
// itself.
#define PARTICLES           ((PARTICLE *)RamMapGridMetatileBuffer)
// The particles PARTICLES holds.
#define PARTICLE_POOL_COUNT 1024

// Clips overflow on all four sides.
#define EFFECT_CLIP_BOUNDS  (BLITTER_CLIP_X | BLITTER_CLIP_Y)

// The whole pixels of a stored 16.16 value, read as its upper halfword, as the
// impact burst, Neptune and the spark groups' ring flashes read them. UB: the
// Sint32 is read through an Sint16.
#if FIX_TYPE_PUNNING
#    define FIXED_INTEGER_PART(v) ((Sint32)(v) >> 16)
#else
#    define FIXED_INTEGER_PART(v) (((Sint16 *)&(v))[1])
#endif

// An {x, y} position or velocity in 16.16 pixels, kept by the summons Nereid,
// Procne, Tiamat and Ramses and by Dragon Cloud's trail.
typedef struct VECTOR2
{
    FIXED x; // 16.16 pixels in every effect that uses it
    FIXED y; // 16.16 pixels
} VECTOR2;

// A blitter pair: [0] built in HEAP_SLOT_RAM_CODE and [1] in
// HEAP_SLOT_RAM_CODE_PAIRED (btEffectBuildCanvasBlitters fills one). Many
// effects keep this pair in their stack frame.
typedef DRAW_RECTANGLE BLITTER_PAIR[2];

// The heap slots read as blitters: EFFECT_BLITTERS[HEAP_SLOT_RAM_CODE] and
// EFFECT_BLITTERS[HEAP_SLOT_RAM_CODE_PAIRED].
#define EFFECT_BLITTERS ((DRAW_RECTANGLE *)HeapSlots)

// The functions the parts of battle_effect.c define, part by part in include
// order.

// battle_effect_display.c
void btEffectConfigureEffectDisplay(void);
void btEffectAdvanceScrollOnInterval(void);
void btEffectAdvanceBg2OnInterval(void);
void btEffectArmWin0HBlankDMA(void);

// battle_effect_falling.c
void btEffectRunIce(BATTLE_EFFECT_PARM *args);
void btEffectRunDouse(BATTLE_EFFECT_PARM *args);

// battle_effect_streaks.c
void btEffectRunSonicWave(BATTLE_EFFECT_PARM *args);
void btEffectRunShriek(BATTLE_EFFECT_PARM *args);
void btEffectRunBansheeHowl(BATTLE_EFFECT_PARM *args);
void btEffectRunWarCry(BATTLE_EFFECT_PARM *args);
void btEffectRunWickedHowl(BATTLE_EFFECT_PARM *args);
void btEffectRunLimeStreaks(BATTLE_EFFECT_PARM *args);
void btEffectRunStreakVolley(BATTLE_EFFECT_PARM *args, Sint32 mode);
void btEffectRunSleepStar(BATTLE_EFFECT_PARM *args);
void btEffectRunSoothingStar(BATTLE_EFFECT_PARM *args);
void btEffectRunMoteFountain(BATTLE_EFFECT_PARM *args, Sint32 mode);

// battle_effect_target_strike.c
void btEffectRunNumbingSting(BATTLE_EFFECT_PARM *args);
void btEffectRunCannibalFang(BATTLE_EFFECT_PARM *args);
void btEffectRunPoisonousBite(BATTLE_EFFECT_PARM *args);
void btEffectRunRabidFang(BATTLE_EFFECT_PARM *args);
void btEffectRunElectricBite(BATTLE_EFFECT_PARM *args);
void btEffectRunPoisonTail(BATTLE_EFFECT_PARM *args);
void btEffectRunVampiricFang(BATTLE_EFFECT_PARM *args);
void btEffectRunDoubleFang(BATTLE_EFFECT_PARM *args);
void btEffectRunMortalBlow(BATTLE_EFFECT_PARM *args);
void btEffectRunTwinBeaks(BATTLE_EFFECT_PARM *args);
void btEffectRunAcidBite(BATTLE_EFFECT_PARM *args);
void btEffectRunDrainFang(BATTLE_EFFECT_PARM *args);
void btEffectRunTargetStrike(BATTLE_EFFECT_PARM *args, Sint32 mode);

// battle_effect_death_plunge.c
void btEffectRunDeathPlunge(BATTLE_EFFECT_PARM *args);

// battle_effect_element_pillar.c
void btEffectRunBladeRain(BATTLE_EFFECT_PARM *args);
void btEffectDrawStreaks(void);

// battle_effect_spider_web.c
void btEffectRunPoisonBeat(BATTLE_EFFECT_PARM *args);
void btEffectRunSpinningBeat(BATTLE_EFFECT_PARM *args);
void btEffectRunSwirlSwipe(BATTLE_EFFECT_PARM *args, Sint32 mode);
void btEffectRunSpiderWeb(BATTLE_EFFECT_PARM *args);

// battle_effect_canvas.c
void btEffectWipeCanvas(Sint32 direction, Sint32 fill);
void btEffectTransferCanvas(void);
void btEffectTransferFullScreenImage(void);
void btEffectApplyWindowBlendRegisters(void);
void btEffectApplyBg2Reference(void);
void btEffectDarkenBackgroundStep(void);
void btEffectClearTintTimers(void);
void btEffectCountDownBattlerTints(void);
void btEffectStartCanvasLayer(Sint32 bgControl);
void btEffectOpenCanvasLayer(Sint32 bgControl);
void btEffectStartTiledCanvas(Sint32 bgControl);
void btEffectEndCanvasLayer(void);
void btEffectHideBg1AndRestoreBackdrop(void);
void btEffectSetupCanvasTileMap(void);
void btEffectDrawClippedCanvasLine(
    Sint32 x0, Sint32 y0, Sint32 x1, Sint32 y1, Sint32 color);

// battle_effect_planet_diver.c
void btEffectRunPlanetDiver(BATTLE_EFFECT_PARM *args);

// battle_effect_haunt.c
void btEffectRunHaunt(BATTLE_EFFECT_PARM *args);
void btEffectRunUnusedOrbitingSpirals(BATTLE_EFFECT_PARM *args);

// battle_effect_gathering_lights.c
void btEffectRunDemonNight(BATTLE_EFFECT_PARM *args);
void btEffectRunRumble(BATTLE_EFFECT_PARM *args);
void btEffectRunHaunting(BATTLE_EFFECT_PARM *args);
void btEffectRunGatheringLights(BATTLE_EFFECT_PARM *args, Sint32 mode);

// battle_effect_mirrored_wall.c
void btEffectBuildCanvasBlitters(Sint32 flip, BLITTER_PAIR out);
void btEffectRunBerserk(BATTLE_EFFECT_PARM *args);
void btEffectRunSpasm(BATTLE_EFFECT_PARM *args);
void btEffectRunRecovery(BATTLE_EFFECT_PARM *args);
void btEffectRunMirroredWall(BATTLE_EFFECT_PARM *args, Sint32 mode);

// battle_effect_djinn_beams.c
void btEffectRunRevive(BATTLE_EFFECT_PARM *args);
void btEffectRunDew(BATTLE_EFFECT_PARM *args);
void btEffectRunDjinnBeams(BATTLE_EFFECT_PARM *args, Sint32 element);

// battle_effect_lobbed_shells.c
void btEffectRunMadSpatter(BATTLE_EFFECT_PARM *args);
void btEffectRunDecompose(BATTLE_EFFECT_PARM *args);
void btEffectRunBoneChiller(BATTLE_EFFECT_PARM *args);
void btEffectRunStickyGoo(BATTLE_EFFECT_PARM *args);
void btEffectRunPoisonInk(BATTLE_EFFECT_PARM *args);
void btEffectRunStickyPoison(BATTLE_EFFECT_PARM *args);
void btEffectRunRottenBlood(BATTLE_EFFECT_PARM *args);
void btEffectRunLobbedShells(BATTLE_EFFECT_PARM *args, Sint32 mode);

// battle_effect_condemn.c
void btEffectRunCondemn(BATTLE_EFFECT_PARM *args);

// battle_effect_bind.c
void btEffectConvertBackgroundToBlueRamp(void);
void btEffectRunBind(BATTLE_EFFECT_PARM *args);
void btEffectRunUnusedTriangleStrike(BATTLE_EFFECT_PARM *args);

// battle_effect_stars.c
void btEffectRunAstralBlast(BATTLE_EFFECT_PARM *args);
void btEffectRunShiningStar(BATTLE_EFFECT_PARM *args);

// battle_effect_procne.c
void btEffectRunProcne(BATTLE_EFFECT_PARM *args);

// battle_effect_tiamat.c
void btEffectRunDragonDriver(BATTLE_EFFECT_PARM *args);
void btEffectRunTiamat(BATTLE_EFFECT_PARM *args);
void btEffectRunDragonFire(BATTLE_EFFECT_PARM *args, Sint32 mode);

// battle_effect_nereid.c
void btEffectRunNereid(BATTLE_EFFECT_PARM *args);

// battle_effect_vortices.c
void btEffectRunFroth(BATTLE_EFFECT_PARM *args);
void btEffectRunWhirlwind(BATTLE_EFFECT_PARM *args);

// battle_effect_prism.c
void btEffectRunPrism(BATTLE_EFFECT_PARM *args);
void btEffectUpdatePhasePalette(Sint32 frame,
                                Sint32 redPhase,
                                Sint32 greenPhase,
                                Sint32 bluePhase);

// battle_effect_plasma.c
void btEffectRunPlasma(BATTLE_EFFECT_PARM *args);
void btEffectRunNova(BATTLE_EFFECT_PARM *args);
void btEffectRunDynamite(BATTLE_EFFECT_PARM *args);
void btEffectRunSparkGroups(BATTLE_EFFECT_PARM *args, Sint32 mode);

// battle_effect_volcano.c
void btEffectRunVolcano(BATTLE_EFFECT_PARM *args);

// battle_effect_target_motes.c
void btEffectRunTaint(BATTLE_EFFECT_PARM *args);
void btEffectRunUnusedPinkSmoke(BATTLE_EFFECT_PARM *args);
void btEffectRunDelude(BATTLE_EFFECT_PARM *args);
void btEffectRunParalyze(BATTLE_EFFECT_PARM *args);
void btEffectRunHeartrender(BATTLE_EFFECT_PARM *args);
void btEffectRunMysticFlame(BATTLE_EFFECT_PARM *args);
void btEffectRunDemonFire(BATTLE_EFFECT_PARM *args);
void btEffectRunDrown(BATTLE_EFFECT_PARM *args);
void btEffectRunTargetMotes(BATTLE_EFFECT_PARM *args, Uint32 mode);
void btEffectRunSleep(BATTLE_EFFECT_PARM *args);
void btEffectRunCurse(BATTLE_EFFECT_PARM *args);

// battle_effect_djinn_heal.c
void btEffectRunDjinnHeal(BATTLE_EFFECT_PARM *args);
void btCameraApplyPhasedDelta(void);

// battle_effect_dispatch.c
void btEffectCallNoOperation(Sint32 count);
void btEffectBuildWindowEdgeTable(void);
void btEffectShowLivingTargets(BATTLE_EFFECT_PARM *args);
void btEffectSetupBlendedDisplay(void);
// Passed to btEffectTintBattler as its palette, animation or timerSlot: leave
// that one as it is.
#define TINT_KEEP (-1)
void   btEffectTintBattler(Sint32 actorId,
                           Sint32 palette,
                           Sint32 animation,
                           Sint32 timerSlot,
                           Sint32 timerTicks);
void   btEffectOpenAndCloseTiledCanvas(void);

// battle_effect_cybele.c
void   btEffectRunCybele(BATTLE_EFFECT_PARM *args);

// battle_effect_boreas.c
void   btEffectRunBoreas(BATTLE_EFFECT_PARM *args);

// battle_effect_drain.c
void   btEffectRunBreak(BATTLE_EFFECT_PARM *args);
void   btEffectRunDrain(BATTLE_EFFECT_PARM *args);

// battle_effect_healing.c
void   btEffectRunPly(BATTLE_EFFECT_PARM *args);
void   btEffectRunWish(BATTLE_EFFECT_PARM *args);
void   btEffectRunCure(BATTLE_EFFECT_PARM *args);
void   btEffectRunCurePoison(BATTLE_EFFECT_PARM *args);
void   btEffectRunUnusedRestoreMotes(BATTLE_EFFECT_PARM *args);
void   btEffectRunTonic(BATTLE_EFFECT_PARM *args);
void   btEffectRunPsyCrystal(BATTLE_EFFECT_PARM *args);
void   btEffectRunHealingMotes(BATTLE_EFFECT_PARM *args, Uint32 mode);

// battle_effect_stat_change.c
void   btEffectRunImpact(BATTLE_EFFECT_PARM *args);
void   btEffectRunGuard(BATTLE_EFFECT_PARM *args);
void   btEffectRunWard(BATTLE_EFFECT_PARM *args);
void   btEffectRunGranite(BATTLE_EFFECT_PARM *args);
void   btEffectRunFlash(BATTLE_EFFECT_PARM *args);
void   btEffectRunZephyr(BATTLE_EFFECT_PARM *args);
void   btEffectRunStatBoost(BATTLE_EFFECT_PARM *args, Uint32 mode);
void   btEffectRunDull(BATTLE_EFFECT_PARM *args);
void   btEffectRunImpair(BATTLE_EFFECT_PARM *args);
void   btEffectRunWeaken(BATTLE_EFFECT_PARM *args);
void   btEffectRunUnusedStatReduction(BATTLE_EFFECT_PARM *args);
void   btEffectRunStatReduction(BATTLE_EFFECT_PARM *args, Sint32 mode);

// battle_effect_flare.c
void   btEffectRunFlare(BATTLE_EFFECT_PARM *args);
Sint32 btEffectBuildCenteredIndexList(BATTLE_EFFECT_INDEX_WINDOW *window,
                                      Sint16                     *output);

// battle_effect_quake.c
void   btEffectRunQuake(BATTLE_EFFECT_PARM *args);

// battle_effect_fire.c
void   btEffectRunFire(BATTLE_EFFECT_PARM *args);

// battle_effect_frost.c
void   btEffectRunFrost(BATTLE_EFFECT_PARM *args);

// battle_effect_ray.c
void   btEffectRunRay(BATTLE_EFFECT_PARM *args);

// battle_effect_eruption.c
void   btEffectRunSmokeBomb(BATTLE_EFFECT_PARM *args);
void   btEffectRunBlast(BATTLE_EFFECT_PARM *args);
void   btEffectRunEruption(BATTLE_EFFECT_PARM *args, Sint32 mode);
void   btEffectCreateSprites(Sint32 count, Sint32 spriteId, Uint32 priority);
void   btEffectNoOperation(void);

// battle_effect_burst_shower.c
void   btEffectArmBg2AffineHBlankDMA(void);
void   btEffectRunFireBlessing(BATTLE_EFFECT_PARM *args);
void   btEffectRunWaterBlessing(BATTLE_EFFECT_PARM *args);
void   btEffectRunDarkBlessing(BATTLE_EFFECT_PARM *args);
void   btEffectRunAcidBlessing(BATTLE_EFFECT_PARM *args);
void   btEffectRunStormBlessing(BATTLE_EFFECT_PARM *args);
void   btEffectRunEvilBlessing(BATTLE_EFFECT_PARM *args);
void   btEffectRunDeadlyGas(BATTLE_EFFECT_PARM *args);
void   btEffectRunBurstShower(BATTLE_EFFECT_PARM *args, Sint32 mode);

// battle_effect_orbiting.c
void   btEffectRunSwirlingStars(BATTLE_EFFECT_PARM *args);
void   btEffectRunOrbitingSkulls(void);
void   btEffectRunTargetBursts(BATTLE_EFFECT_PARM *args);

// battle_effect_atalanta.c
void   btEffectRunAtalanta(BATTLE_EFFECT_PARM *args);

// battle_effect_growth.c
void   btEffectRunGrowth(BATTLE_EFFECT_PARM *args);
void   btEffectRunPunji(BATTLE_EFFECT_PARM *args);
void   btEffectRunGrowingColumns(BATTLE_EFFECT_PARM *args, Sint32 mode);
void   btEffectRunVine(BATTLE_EFFECT_PARM *args);
void   btEffectRunThorn(BATTLE_EFFECT_PARM *args);

// battle_effect_bolt.c
void   btEffectRunBolt(BATTLE_EFFECT_PARM *args);

// battle_effect_projectiles.c
void   btEffectRunDjinniEntrance(BATTLE_EFFECT_PARM *args,
                                 Sint32              element,
                                 Sint32              side,
                                 Sint32              anchor,
                                 Sint32             *outX,
                                 Sint32             *outY);
void   btEffectRunSlash(BATTLE_EFFECT_PARM *args);
void   btEffectRunShuriken(BATTLE_EFFECT_PARM *args);
void   btEffectRunCrazyVoice(BATTLE_EFFECT_PARM *args);
void   btEffectRunWingFlutter(BATTLE_EFFECT_PARM *args);
void   btEffectRunWingStroke(BATTLE_EFFECT_PARM *args);
void   btEffectRunWingBeat(BATTLE_EFFECT_PARM *args);
void   btEffectRunCuttingEdge(BATTLE_EFFECT_PARM *args);
void   btEffectRunHeatWave(BATTLE_EFFECT_PARM *args);
void   btEffectRunSleet(BATTLE_EFFECT_PARM *args);
void   btEffectRunIceBlessing(BATTLE_EFFECT_PARM *args);
void   btEffectRunBlizzard(BATTLE_EFFECT_PARM *args);
void   btEffectRunProjectileVolley(BATTLE_EFFECT_PARM *args, Sint32 mode);
void   btEffectHopBackToSpot(Sint32 id);
void   btEffectSetApproachMotion(Sint32 id, Sint32 targetId, Sint32 ticks);

// battle_effect_rushing_strike.c
void   btEffectPackYellowOrbs(Uint8 *src,
                              Uint8 *dest,
                              Sint32 stride,
                              Sint32 rowCount);
void   btEffectRunBoneCharge(BATTLE_EFFECT_PARM *args);
void   btEffectRunBruteForce(BATTLE_EFFECT_PARM *args);
void   btEffectRunOnslaught(BATTLE_EFFECT_PARM *args);
void   btEffectRunHeadbutt(BATTLE_EFFECT_PARM *args);
void   btEffectRunRushingStrike(BATTLE_EFFECT_PARM *args, Sint32 mode);

// battle_effect_djinn_attacks.c
void   btEffectTransposeCopy(const Uint8 *src,
                             Uint8       *dest,
                             Sint32       width,
                             Sint32       height);
void   btEffectRunMercury(BATTLE_EFFECT_PARM *args);
void   btEffectRunJupiter(BATTLE_EFFECT_PARM *args);
void   btResourceLoadAndDecompress(Sint32 id,
                                   void  *dest,
                                   Sint32 skipPalette,
                                   Sint32 copyPalette);
void   btEffectRunVenus(BATTLE_EFFECT_PARM *args);
void   btEffectRunMars(BATTLE_EFFECT_PARM *args);

// battle_effect_hail.c
void   btEffectRunHail(BATTLE_EFFECT_PARM *args);
void   btEffectRunGround(BATTLE_EFFECT_PARM *args);
void   btCameraShake(Sint32 rangeX, Uint32 rangeY);

// battle_effect_thor.c
void   btEffectRunThor(BATTLE_EFFECT_PARM *args);

// battle_effect_spire.c
void   btEffectRunSpire(BATTLE_EFFECT_PARM *args);

// battle_effect_flurry.c
void   btEffectRunGust(BATTLE_EFFECT_PARM *args);
void   btEffectRunBearClaw(BATTLE_EFFECT_PARM *args);
void   btEffectRunRansack(BATTLE_EFFECT_PARM *args);
void   btEffectRunBacteriaRush(BATTLE_EFFECT_PARM *args);
void   btEffectRunFreebiteRush(BATTLE_EFFECT_PARM *args);
void   btEffectRunFlyingAttack(BATTLE_EFFECT_PARM *args);
void   btEffectRunFlurry(BATTLE_EFFECT_PARM *args, Sint32 mode);

// battle_effect_gaia.c
void   btEffectRunGaia(BATTLE_EFFECT_PARM *args);

// battle_effect_positions.c
void   btParticleAdvanceWithGravity3D(PARTICLE *step,
                                      Sint32    damping,
                                      Sint32    gravity);
void   btParticleAdvanceWithGravity2D(PARTICLE *step,
                                      Sint32    damping,
                                      Sint32    gravity);
Sint32 btProjectionPoint(const void *point, SCREEN_POINT *pos);
void   btProjectionSprite(Sint32 id, SCREEN_POINT *pos);
void   btProjectionScaledUnit(Sint32 id, SCREEN_POINT *pos);
void   btProjectionUnit(Sint32 id, SCREEN_POINT *pos);
Sint32 btUnitProjectToScreen(Sint32 unit, Sint32 *screen);
void   btEffectReadKeysForEnemyTarget(void);

// battle_effect_beams.c
void   btEffectRunAttackSlash(BATTLE_EFFECT_PARM *args);
void   btEffectRunCriticalHit(BATTLE_EFFECT_PARM *args);

// battle_effect_casting_impact.c
void   btEffectStepPaletteToResource(Sint32 resourceId);
void   btEffectRunCastingImpact(BATTLE_EFFECT_PARM *args, Sint32 mode);

// battle_effect_torch.c
void   btEffectRunTorch(BATTLE_EFFECT_PARM *args);
void   btEffectRunKite(BATTLE_EFFECT_PARM *args);

// battle_effect_helm_splitter.c
void   btEffectRunHelmSplitter(BATTLE_EFFECT_PARM *args);

// battle_effect_starfield_fall.c
void   btEffectPlaceFormationSprites(Sint32 formation, FIXED x, FIXED z);
void   btEffectRunImpactBurst(Sint32 formation, Sint32 x, FIXED y);

void   btPaletteBrightenBgEntries(Sint32 blueStep,
                                  Sint32 greenStep,
                                  Sint32 redStep);
void   btEffectArmPaletteHBlankDMA(void);
void   btEffectRunMeteor(BATTLE_EFFECT_PARM *args);
void   btEffectRunOuterSpace(BATTLE_EFFECT_PARM *args);
void   btEffectRunStarfieldFall(BATTLE_EFFECT_PARM *args, Sint32 mode);

// battle_effect_ramses.c
void   btEffectRunRamses(BATTLE_EFFECT_PARM *args);

// battle_effect_dragon_cloud.c
void   btEffectRunDragonCloud(BATTLE_EFFECT_PARM *args);

// battle_effect_annihilation.c
void   btEffectRunAnnihilation(BATTLE_EFFECT_PARM *args);

// battle_effect_ragnarok.c
void   btEffectRunRagnarok(BATTLE_EFFECT_PARM *args);

// battle_effect_titan_blade.c
void   btEffectRunTitanBlade(BATTLE_EFFECT_PARM *args);

// battle_effect_judgment.c
void   btEffectRunJudgment(BATTLE_EFFECT_PARM *args);

// battle_effect_kirin.c
void   btEffectRunKirin(BATTLE_EFFECT_PARM *args);

// battle_effect_neptune.c
void   btEffectResetBg2Pa(void);
void   btEffectSetBg2AffineScaleHalf(void);
void   btEffectRunNeptune(BATTLE_EFFECT_PARM *args);

// battle_effect_thrash.c
void   btEffectRunThrash(BATTLE_EFFECT_PARM *args);
void   btEffectRunUnusedSevereBlowLeap(BATTLE_EFFECT_PARM *args);
void   btEffectRunQuickStrike(BATTLE_EFFECT_PARM *args);
void   btEffectRunVorpalSlash(BATTLE_EFFECT_PARM *args);
void   btEffectRunFlashingStrike(BATTLE_EFFECT_PARM *args, Sint32 mode);

// battle_effect_undead_sword.c
void   btEffectRunUndeadSword(BATTLE_EFFECT_PARM *args);

// The template btEffectBuildBlitter walks word by word to write a blitter
// (blitter_template.s); none of it runs where it is.
extern const Uint32 BlitterTemplate[];

#endif
