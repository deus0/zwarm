// the swarm of the game played here, 0 none
static entity local_swarm(ecs* world) {
    const entity realm = zox_valid(local_game) ? zox_get_link(world, local_game, RealmLink) : 0;
    const entity swarm = zox_valid(realm) ? zox_get_child_by_id(world, realm, zox_id(Swarm)) : 0;
    return zox_valid(swarm) ? swarm : 0;
}

// how strong what comes is, 1 the first: its health's times, evenly up to swarm_grown as the timer ends, then doubling
static float swarm_strength(double seconds) {
    const double timed = fmin(seconds, swarm_seconds) / swarm_seconds, past = fmax(0, seconds - swarm_seconds);
    return (1 + (swarm_grown - 1) * timed) * pow(2, fmin(past / swarm_doubles, 60));
}

// the level a player should have as a wave comes, from the experience of those before it
static int swarm_level(int wave) {
    float has = 0, needs = zox_experience_max_start;
    int level = 1;
    for (int i = 1; i < wave; i++) {
        float xp = 0;
        int kinds = 0;
        while (kinds < swarm_kinds_count && swarm_kinds[kinds].from <= i) {
            xp += swarm_kinds[kinds++].xp;
        }
        has += swarm_taken * (swarm_first + level - 1) * xp / int_max(1, kinds);
        while (has >= needs) {
            has -= needs;
            needs = experience_max_next(needs);
            level++;
        }
    }
    return level;
}

// what the coins a character carries are worth, in the basest
static int count_swarm_coins(ecs* world, entity character) {
    int coins = 0;
    zox_each_child(world, zox_get_child_by_id(world, character, zox_id(Inventory)), zox_id(Slot), slot) {
        const entity item = zox_get_link(world, slot, DataLink);
        coins += zox_valid(item) && zox_has(item, Coin) ? zox_getv(item, Quantity) * item_worth(world, zox_get_prefab(world, item)) : 0;
    }
    return coins;
}

// a tile's middle in the ring round a place, on the land: open ground for what doesn't fly
//  - its middle: a body over a solid tile's side as it comes isn't stopped by it
static byte find_swarm_spot(ecs* world, entity terrain, float2 round, byte flies, float2* spot) {
    const int half = find_zwarm_level(zox_getv(zox_get_parent(world, terrain), Seed))->half;
    for (int i = 0; i < 16; i++) {
        const float angle = randf() * 2 * (float) M_PI, distance = randf_range(swarm_near, swarm_far) * zwarm_tile_scale;
        const int2 place = { (int) floorf((round.x + cosf(angle) * distance) / zwarm_tile_scale),
            (int) floorf((round.y + sinf(angle) * distance) / zwarm_tile_scale) };
        *spot = (float2) { (place.x + 0.5f) * zwarm_tile_scale, (place.y + 0.5f) * zwarm_tile_scale };
        if (place.x < -half || place.x >= half || place.y < -half || place.y >= half) {
            continue;
        }
        const byte tile = chunk2_read_world_tile(world, terrain, place);
        if (flies ? tile != 0 : zwarm_tile_open(tile)) {
            return 1;
        }
    }
    return 0;
}
#include "bank.c"
#include "chests.c"
#include "gifts.c"
