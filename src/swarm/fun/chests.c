// the tile of a level's chest, always the same for its seed: 0 without a place for it
//  - the first is by where a player starts, the others anywhere open, off those before them (tiles, count of them)
static byte find_swarm_chest_tile(lint seed, const int2* tiles, int count, int2* tile) {
    const int reach = count ? find_zwarm_level(seed)->half - 1 : swarm_chest_first;
    const int2 start = zwarm_open_tile(seed), middle = count ? int2_zero : start;
    for (int i = 0; i < 96; i++) {
        const uint x = seed_of(seed, "chest", count * 256 + i * 2), y = seed_of(seed, "chest", count * 256 + i * 2 + 1);
        *tile = (int2) { middle.x + (int) (x % (reach * 2 + 1)) - reach, middle.y + (int) (y % (reach * 2 + 1)) - reach };
        const int apart = i < 64 ? swarm_chest_apart : 2;
        byte fits = zwarm_tiles_open(seed, *tile, 0) && int_max(abs(tile->x - start.x), abs(tile->y - start.y)) >= swarm_chest_clear;
        for (int j = 0; j < count && fits; j++) {
            fits = int_max(abs(tile->x - tiles[j].x), abs(tile->y - tiles[j].y)) >= apart;
        }
        if (fits) {
            return 1;
        }
    }
    return 0;
}

static uint get_swarm_opened(ecs* world, entity character) {
    const entity opened = zox_valid(character) ? zox_get_child_by_id(world, character, zox_id(StatChests)) : 0;
    return zox_valid(opened) ? (uint) zox_getv(opened, StatValue) : 0;
}

// what the next one costs a character, by how many it's opened
static uint swarm_chest_cost(ecs* world, entity character) {
    float price = swarm_chest_price;
    for (uint opened = get_swarm_opened(world, character); opened; opened &= opened - 1) {
        price *= swarm_chest_raise;
    }
    return (uint) price;
}

// the closest chest a character can open where it stands, 0 none
static entity find_swarm_chest(ecs* world, entity character) {
    const entity swarm = local_swarm(world);
    float closest = swarm_chest_reach * zwarm_tile_scale;
    entity found = 0;
    if (swarm && zox_valid(character)) {
        zox_each_child(world, swarm, zox_id(SwarmChest), e) {
            const float distance = float2_distance(zox_getv(e, Position2), zox_getv(character, Position2));
            if (distance < closest) {
                closest = distance;
                found = e;
            }
        }
    }
    return found;
}

// a character opens a chest: it's paid for and gone, an item of it to pick. 0 without the coins
static byte open_swarm_chest(ecs* world, entity character, entity chest) {
    const entity opened = zox_get_child_by_id(world, character, zox_id(StatChests)), found = zox_get_child_by_id(world, character, zox_id(StatFound));
    const uint bit = 1u << zox_getv(chest, SwarmChest);
    const entity swarm = local_swarm(world);
    if (!swarm || !zox_valid(opened) || !zox_valid(found) || (get_swarm_opened(world, character) & bit) ||
        !user_pay(world, character, zox_get_parent(world, swarm), swarm_chest_cost(world, character))) {
        return 0;
    }
    zox_getm(opened, StatValue)->value += bit;
    zox_getm(found, StatValue)->value++;
    zox_add(opened, DataDirty);     // their save
    zox_add(found, DataDirty);
    zox_delete(chest);
    return 1;
}
