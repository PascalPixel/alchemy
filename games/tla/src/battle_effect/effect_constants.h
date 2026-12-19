#ifndef ALCHEMY_EFFECT_CONSTANTS_H
#define ALCHEMY_EFFECT_CONSTANTS_H

// The constants battle_effect_constants.c defines and the battle effects copy
// into their locals (scales, corners, points, spans and pillar widths).

#include "types.h"
#include "battle_effect/battle_effect.h"
#include "battle_effect/render_model.h"
#include "graphics/render_placement.h"

extern const SCALE        CruelRuinUnitScale;
extern const SCALE        EclipseDragonScale;
extern const SCALE        EclipseUnusedScales[2];
extern const SCALE        ProcneUnitScale;
extern const Uint32       ProcneUnusedWords[3];
extern const SCALE        ZaganUnitScale;
extern const Sint16       ThorPoints[6][2];
extern const SCALE        GaiaUnitScale;
extern const SPR_SCALE    UlyssesParticleScale;
extern const SCALE        UlyssesMageScale;
extern const SCALE        SummonFormationScale;
extern const SCALE        SummonFormationLargeScale;
extern const SPR_SCALE    RamsesUnitScale;
extern const SCALE        JudgmentUnitScale;
extern const SPR_SCALE    KirinSweepScale;
extern const SPR_SCALE    KirinChargeScale;
extern const SCALE        NeptuneUnitScale;
extern const SCALE        MegaeraUnitScale;
extern const Sint8        VoidBeamCorners[6][2];
extern const SCALE        CharonSwarmScale;
extern const SCALE        CharonPulseScale;
extern const SCALE        CharonRevealScale;
extern const SCALE        CharonFinaleScale;
extern const SCALE        FloraUnitScale;
extern const SCALE        DaedalusCanopyScale;
extern const SCALE        DaedalusMachineScale;
extern const SCALE        DaedalusMissileScale;
extern const SCALE        DaedalusStrikeRocketScale;
extern const SCALE        CoatlicueUnitScale;
extern const SCALE        CatastropheUnitScale;
extern const SCALE        HauresChargeScale;
extern const SCALE        HauresOrbitScale;
extern const SCALE        HauresOpeningScale;
extern const SCALE        TridentUnitScale;
extern const SCALE        MeteorBlowDoubleScale;
extern const Uint8        MolochMoteSizes[8];
extern const MODEL_VERTEX IrisPillarVertices[6];
extern const SCALE        IrisUnitScale;
extern const FIVE_WIDTHS  IrisRisingPillarWidths;
extern const SEVEN_WIDTHS IrisWideningPillarWidths;
extern const SEVEN_WIDTHS IrisNarrowingPillarWidths;
extern const FOUR_SPANS   IrisLeftStripSpans;
extern const FOUR_SPANS   IrisRightStripSpans;

#endif
