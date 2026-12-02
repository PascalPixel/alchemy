#ifndef ALCHEMY_SCENE_PALETTE_CYCLE_PLACES_H
#define ALCHEMY_SCENE_PALETTE_CYCLE_PLACES_H

// The palette cycle fdPaletteCycleStep runs: BG palette CYCLE_PALETTE's colours
// from CYCLE_FIRST_COLOR take their places among CYCLE_PLACES one further every
// CYCLE_STEP_TICKS ticks. Each step writes all but the last place, so one of
// the five colours is never shown.

#define CYCLE_PALETTE     12
#define CYCLE_FIRST_COLOR 2
#define CYCLE_PLACES      5
#define CYCLE_STEP_TICKS  4
#endif
