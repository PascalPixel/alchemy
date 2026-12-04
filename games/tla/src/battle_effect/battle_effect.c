// The battle effects: what plays on screen when a Psynergy, Djinni, summon,
// unleash or monster ability is used. One object built from its parts, which
// are included here in ROM order, each named for the first ability it draws:
// first the display helpers, the canvas layer, the dispatch that runs summon
// and table effects and the effects from Ice and Douse to the battler tints, as
// The Broken Seal's battle_effect.c holds them; then the effects from Cybele to
// Bolt; then those from the opening every Djinn effect shares to Meteor Blow,
// and the Liquifier; last the Megiddo, Moloch and Iris summons, Odyssey and the
// model renderers the effects draw with. battle_effect_internal.h holds what
// every part shares. Where two groups of parts name a type or function
// otherwise, the later one sees its own through a view, defined before it and
// undefined after.

#include "battle_effect_internal.h"

// The parts, in ROM order.
#include "battle_effect_display.c"
#include "effects/falling.c"
#include "effects/streaks.c"
#include "effects/target_strike.c"
#include "effects/element_pillar.c"
#include "effects/cruel_ruin.c"
#include "effects/eclipse.c"
#include "effects/form_change.c"
#include "battle_effect_canvas.c"
#include "effects/haunt.c"
#include "effects/gathering_lights.c"
#include "effects/djinn_beams.c"
#include "effects/lobbed_shells.c"
#include "effects/condemn.c"
#include "effects/bind.c"
#include "effects/stars.c"
#include "effects/procne.c"
#include "effects/tiamat.c"
#include "effects/nereid.c"
#include "effects/vortices.c"
#include "effects/prism.c"
#include "effects/plasma.c"
#include "effects/volcano.c"
#include "effects/target_motes.c"
#include "effects/djinn_heal.c"
#include "battle_effect_dispatch.c"

// The effects from the Cybele summon to Bolt.

#include "effects/cybele.c"
#include "effects/boreas.c"
#include "effects/drain.c"
#include "effects/healing.c"
#include "effects/stat_change.c"
#include "effects/flare.c"
#include "effects/quake.c"
#include "effects/fire.c"
#include "effects/frost.c"
#include "effects/ray.c"
#include "effects/eruption.c"
#include "effects/burst_shower.c"
#include "effects/orbiting.c"
#include "effects/atalanta.c"
#include "effects/growth.c"
#include "effects/bolt.c"

// The effects of abilities and summons from the opening every Djinn effect
// shares to Meteor Blow.

#include "effects/projectiles.c"
#include "effects/djinn_attacks.c"
#include "effects/hail.c"
#include "effects/thor.c"
#include "effects/spire.c"
#include "effects/flurry.c"
#include "effects/gaia.c"
#include "effects/ulysses.c"
#include "effects/spider_web.c"
#include "effects/azul.c"
#include "battle_effect_positions.c"
#include "effects/beams.c"
#include "effects/casting_impact.c"
#include "effects/torch.c"
#include "battle_effect_canvas_wipe.c"
#include "effects/starfield_fall.c"
#include "effects/ramses.c"
#include "effects/annihilation.c"
#include "effects/ragnarok.c"
#include "effects/titan_blade.c"
#include "effects/judgment.c"
#include "effects/kirin.c"
#include "effects/neptune.c"
#include "effects/thrash.c"
#include "effects/undead_sword.c"
#include "effects/crystal.c"
#include "effects/geode.c"
#include "effects/nirvana.c"
#include "effects/heavy_divide.c"
#include "effects/thunder_mine.c"
#include "effects/light_surge.c"
#include "effects/whorl.c"
#include "effects/djinni_charge.c"
#include "effects/rime.c"
#include "effects/gasp.c"
#include "effects/charon.c"
#include "effects/rising_dragon.c"
#include "effects/raging_heat.c"
#include "effects/flora.c"
#include "effects/fire_puppet.c"
#include "effects/fume.c"
#include "effects/ocean_fist.c"
#include "effects/star_mine.c"
#include "effects/rushing_strike.c"
#include "effects/mirrored_wall.c"
#include "effects/daedalus.c"
#include "effects/vengeance.c"
#include "effects/catastrophe.c"
#include "effects/haures.c"
#include "effects/death_plunge.c"
#include "effects/helm_splitter.c"
#include "effects/dragon_cloud.c"
#include "effects/legend.c"
#include "effects/cards.c"
#include "effects/triple_chomp.c"
#include "effects/breaths.c"
#include "effects/trident.c"
#include "effects/planet_diver.c"
#include "effects/meteor_blow.c"

#include "effects/liquifier.c"

// The Megiddo, Moloch and Iris summons, Odyssey, and the model renderers the
// effects draw with.

#include "effects/megiddo.c"
#include "effects/odyssey.c"
#include "effects/moloch.c"
#include "battle_effect_render_mesh.c"
#include "battle_effect_blitter.c"
#include "battle_effect_render.c"
