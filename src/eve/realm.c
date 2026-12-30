#define zwarm_player_scale (zwarm_tile_scale * 1.5f)     // a player's picture, wider than its body
#define zwarm_tile_scale 0.25f      // a tile's size in the world
#define zwarm_land_frequency 0.05

// a realm's tile blocks
void zwarm_blocks_spawn_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    zox_sys_begin();
    zox_sys_out(GenerateCounter);
    zox_sys_in(Seed);
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        zox_sys_o(GenerateCounter, counter);
        zox_sys_i(Seed, seed);
        generate_step_end(world, e, zox_id(GenerateBlocks), counter);
        spawn_zwarm_blocks(world, e, seed->value);
    }
    zox_sys_on_end();
} zoxd_system(zwarm_blocks_spawn_system);

// a realm starts generating (core Generating): its blocks are work to do
static void zwarm_blocks_generate_event(iter* it) {
    generate_steps_begin(it, zox_id(GenerateBlocks));
}

// seen from above: the ground's height picks its tile, lakes with sand round them, grass, soil by the rocks
static byte zwarm_tile_at(lint seed, int2 tile) {
    const double from = 4096;       // the noise's own middle, past its mirror at 0
    const zwarm_level* level = find_zwarm_level(seed);
    if (tile.x < -level->half || tile.x >= level->half || tile.y < -level->half || tile.y >= level->half) {
        return zwarm_stone;
    }
    const double middle = 0.475, height = middle + level->rough *
        (perlin_octaves(from + tile.x, from + tile.y, zwarm_land_frequency, (uint) seed_of(seed, "land", 0), 3) - middle);
    return height < 0.34 ? zwarm_water : height < 0.39 ? zwarm_sand : height < 0.56 ? zwarm_grass :
        height < 0.61 ? zwarm_soil : zwarm_stone;
}

static byte zwarm_tile_open(byte tile) {
    return tile == zwarm_sand || tile == zwarm_grass || tile == zwarm_soil;
}

#define zwarm_start_room 3      // tiles open each way from where a player starts, if there's such a place

static byte zwarm_tiles_open(lint seed, int2 tile, int room) {
    for (int y = -room; y <= room; y++) {
        for (int x = -room; x <= room; x++) {
            if (!zwarm_tile_open(zwarm_tile_at(seed, (int2) { tile.x + x, tile.y + y }))) {
                return 0;
            }
        }
    }
    return 1;
}

// the first open tile with room round it found going out from the middle, a ring at a time
static int2 zwarm_open_tile(lint seed) {
    for (int room = zwarm_start_room; room >= 0; room--) {
        for (int ring = 0; ring < find_zwarm_level(seed)->half - room; ring++) {
            for (int y = -ring; y <= ring; y++) {
                for (int x = -ring; x <= ring; x += abs(y) == ring || !ring ? 1 : 2 * ring) {
                    if (zwarm_tiles_open(seed, (int2) { x, y }, room)) {
                        return (int2) { x, y };
                    }
                }
            }
        }
    }
    return int2_zero;
}

static void spawn_zwarm_ground(ecs* world, entity realm) {
    const entity parent = spawn_chunk2_parent(world, realm);
    const lint seed = zox_getv(realm, Seed);
    const int chunks = zwarm_chunks(seed);
    spawn_chunks2(world, parent, int2_single(-chunks), int2_single(chunks - 1), seed, zwarm_tile_at);
    mesh_chunk2_parent(world, parent, spawn_tilemap2(world, realm), zwarm_tile_scale);
}
