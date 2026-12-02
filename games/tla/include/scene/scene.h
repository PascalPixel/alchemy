#ifndef ALCHEMY_SCENE_SCENE_H
#define ALCHEMY_SCENE_SCENE_H

// What every scene includes: the headers of the field's coordinates, sprites
// and map grid, the scenes' shared actors, effects and puzzles, and a few calls
// the overlays make through their import rows.

#include "fixed_math.h"
#include "types.h"
#include "resource_ids.h"
#include "field/field_coordinate.h"
#include "field/sprite.h"
#include "field/field_psynergy_state.h"
#include "field/map_grid.h"
#include "window/window_sprite.h"
#include "scene/mars_lighthouse_aerie.h"
#include "field/scene_tables.h"
#include "system.h"
#include "scene/orbit.h"
#include "scene/scene_actors.h"
#include "scene/scene_effects.h"
#include "scene/scene_puzzles.h"

struct ACTOR;
struct FIELD_EFFECT;
struct POS;
struct FIELD_SPR;
struct PARTICLE;
struct PARTICLE_SPR;
struct POSITION;
struct VECTOR3;
struct WINDOW;

// Counts one more weird answer Felix gives (fdScriptCountAnswer, through the
// overlay's own import row).
void               scEasternAlhafraShipCountAnswer();

// The scene's cue of a kind for a target whose condition holds, or NULL
// (fdFindCue, through the overlay's own import row).
Sint32             scSceneCueFindActiveRecord(Sint32 kind, Sint32 target);

// The map screen's third set of compressed tiles
// (graphics/world_map/storyc.png).
extern const Uint8 WorldMapPackedTilesC[];
#endif
