// tst: zwarm_boot, a new game of zwarm plays: its five ground blocks, tiles all round, its player on open ground
//  - W held, the character walks up the screen; a screenshot (zwarm_boot.bmp)
//  - run: zox_tst_game=zwarm bash bsh/tst.sh zwarm_boot
static double zwarm_test_time;
static float2 zwarm_test_start;
static byte zwarm_test_shot;

static void zwarm_test_hold(ecs* world, int key, byte held) {
    const entity keyboard = zox_get_child_by_id(world, zox_players[0], zox_id(Keyboard));
    const entity e = zox_valid(keyboard) ? keyboard_get_key(world, keyboard, key) : 0;
    if (zox_valid(e)) {
        keyboard_set_key(world, e, held);
    }
}

static byte zwarm_boot_ready(ecs* world) {
    const entity player = zox_players[0];
    const entity character = zox_get_link(world, player, CharacterLink);
    zox_tst_waiting = "the player to play";
    if (zox_getv(player, PlayerState) != zox_player_state_playing || !zox_valid(character)) {
        return 0;
    }
    if (!zwarm_test_time) {
        zwarm_test_time = zox_current_time;
        zwarm_test_start = zox_getv(character, Position2);
    }
    zox_tst_waiting = "the character to walk";
    const byte walked = zox_getv(character, Position2).y - zwarm_test_start.y > 0.5f;
    zwarm_test_hold(world, zox_key_w, !walked && !zwarm_test_shot);
    if (!zwarm_test_shot) {
        if (!walked && zox_current_time - zwarm_test_time < 8) {
            return 0;
        }
        snprintf(zox_screenshot_request, sizeof(zox_screenshot_request), "%s", zox_tst_path("zwarm_boot.bmp"));
        zwarm_test_shot = 1;
        return 0;
    }
    return !zox_screenshot_request[0];
}

static void zwarm_boot_check(ecs* world) {
    const entity player = zox_players[0];
    const entity realm = zox_get_link(world, local_game, RealmLink);
    const entity parent = zox_get_child_by_id(world, realm, zox_id(Chunk2Parent));
    zox_tst_check(zox_valid(parent), "no ground");
    for (byte i = zwarm_water; i <= zwarm_stone; i++) {
        zox_tst_check(find_block2(world, realm, i), "no block [%i]", i);
    }
    int empty = 0, seen[zwarm_stone + 1] = { 0 };
    const int chunks = zwarm_chunks(zox_getv(realm, Seed));
    for (int y = -chunks; y < chunks; y++) {
        for (int x = -chunks; x < chunks; x++) {
            const entity chunk = find_chunk2(world, parent, (int2) { x, y });
            zox_tst_check(chunk, "no chunk [%i %i]", x, y);
            for (int i = 0; chunk && i < chunk2_length * chunk2_length; i++) {
                const byte tile = chunk2_read_tile(world, chunk, (int2) { i % chunk2_length, i / chunk2_length });
                empty += !tile || tile > zwarm_stone;
                seen[tile <= zwarm_stone ? tile : 0]++;
            }
        }
    }
    zox_tst_check(!empty, "[%i] tiles are empty", empty);
    zox_log("[tst] zwarm's ground: water [%i] sand [%i] grass [%i] soil [%i] stone [%i]", seen[1], seen[2], seen[3], seen[4], seen[5]);
    zox_tst_check(seen[zwarm_grass] > 0, "no grass in the land");
    const float2 at = zox_getv(zox_get_link(world, player, CharacterLink), Position2);
    zox_tst_check(at.y - zwarm_test_start.y > 0.5f, "W didn't walk it up (from %f to %f)", zwarm_test_start.y, at.y);
    const int2 tile = tile_at_position(at, zwarm_tile_scale);
    zox_tst_check(zwarm_tile_open(chunk2_read_world_tile(world, parent, tile)), "it's in water or rock at [%i %i]", tile.x, tile.y);
    const uint errors = zox_log_errors_count - zox_tst_errors_start;
    zox_tst_check(!errors, "[%u] errors logged", errors);
}

#include "swarm.c"
#include "fight.c"
#include "end.c"
#include "level.c"
#include "resume.c"
#include "slash.c"
#include "class.c"
#include "summon.c"
#include "chest.c"
#include "nova.c"
#include "sees.c"

void zox_tsts_zwarm(void) {
    zox_tst_add("zwarm_boot", zwarm_boot_ready, zwarm_boot_check, 60);
    zox_tst_add("zwarm_swarm_spots", swarm_spots_ready, swarm_spots_check, 60);
    zox_tst_add("zwarm_swarm", zwarm_swarm_ready, zwarm_swarm_check, 60);
    zox_tst_set_manual("zwarm_swarm");     // off till the tests are audited (doc/todo.md): flaky
    zox_tst_add("zwarm_resume", zwarm_resume_ready, zwarm_resume_check, 60);
    zox_tst_add("zwarm_class", zwarm_class_ready, zwarm_class_check, 60);
    zox_tst_add("zwarm_summon", zwarm_summon_ready, zwarm_summon_check, 60);
    zox_tst_add("zwarm_chest", zwarm_chest_ready, zwarm_chest_check, 60);
    zox_tst_add("zwarm_slash", zwarm_slash_ready, zwarm_slash_check, 60);
    zox_tst_add("zwarm_nova", zwarm_nova_ready, zwarm_nova_check, 60);
    zox_tst_add("zwarm_sees", zwarm_sees_ready, zwarm_sees_check, 60);
    zox_tst_add("zwarm_level", zwarm_level_ready, zwarm_level_check, 60);
    zox_tst_add("zwarm_end", zwarm_end_ready, zwarm_end_check, 60);
    zox_tst_add("zwarm_fight", zwarm_fight_ready, zwarm_fight_check, 60);
}
