#ifndef ALCHEMY_SHOP_SANCTUM_H
#define ALCHEMY_SHOP_SANCTUM_H

// What the sanctum does for one party member; each kind picks the party
// member's status it needs, its fee and its cure (shop_sanctum.c).
typedef enum SANCTUM_SERVICE
{
    SANCTUM_SERVICE_REVIVE,      // for a downed party member (HP 0)
    SANCTUM_SERVICE_CURE_POISON, // for poison or deadly poison
    SANCTUM_SERVICE_REPEL_EVIL,  // for a haunted party member
    SANCTUM_SERVICE_REMOVE_CURSE // for any curse bit set
} SANCTUM_SERVICE;

// The donations the Sanctum asks, in coins: reviving and removing a curse ask
// so many for each of the party member's levels.
typedef enum SANCTUM_DONATION
{
    DONATION_REVIVE_PER_LEVEL       = 20,
    DONATION_CURE_POISON            = 10,
    DONATION_REPEL_EVIL             = 50,
    DONATION_REMOVE_CURSE_PER_LEVEL = 10
} SANCTUM_DONATION;

// What a sparkle of the sanctum's burst is doing (FIELD_PARTICLE.state,
// mnSanctumUpdateBurstSparkle).
typedef enum SANCTUM_SPARKLE_STATE
{
    SANCTUM_SPARKLE_START       = 0, // placed on a ring around the burst's
                                     // centre, aimed inside it
    SANCTUM_SPARKLE_FLYING      = 1, // flying in; starts again on arrival
    SANCTUM_SPARKLE_LAST_FLIGHT = 2  // set as the burst ends: freed on arrival
} SANCTUM_SPARKLE_STATE;

#endif
