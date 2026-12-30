// tst: zwarm_sees, what the control pipe's told a player's character sees (zox's debug, sees): one ahead by its name, not one behind it,
//  the ground it's on, the ui it's shown, a paused game's too
//  - run: zox_tst_game=zwarm bash bsh/tst.sh zwarm_sees
static byte sees_test_stage;
static double sees_test_time;

static byte zwarm_sees_ready(ecs* world) {
    static char seen[16384];
    const entity player = zox_players[0], swarm = swarm_test_swarm(world);
    const entity character = zox_valid(player) ? zox_get_link(world, player, CharacterLink) : 0;
    zox_tst_waiting = "the player to play";
    if (!zox_valid(character) || !swarm || (sees_test_stage < 3 && zox_getv(player, PlayerState) != zox_player_state_playing)) {
        return 0;
    }
    zox_tst_progress(sees_test_stage);
    zox_setv(swarm, TimerTime, swarm_every);    // none come
    if (!sees_test_stage) {
        const entity terrain = zox_get_link(world, character, TerrainLink);
        const float2 at = zox_getv(character, Position2);
        zox_setv(character, Rotation2, -90 * degrees_to_radians);       // faces up
        zox_delete(zox_get_child_by_id(world, character, zox_id(Skill)));
        spawn_swarm_enemy(world, swarm, terrain, &swarm_kinds[0], (float2) { at.x, at.y + 3 * zwarm_tile_scale }, 50, 0);
        spawn_swarm_enemy(world, swarm, terrain, &swarm_kinds[1], (float2) { at.x, at.y - 3 * zwarm_tile_scale }, 50, 0);
    }
    if (sees_test_stage < 2) {
        if (!sees_test_stage || zox_current_time - sees_test_time > 0.2) {
            seen[0] = 0;
            control_sees(world, player, 720, seen, sizeof(seen));     // the first gives it its senses
            sees_test_time = zox_current_time;
            sees_test_stage++;
        }
        return 0;
    }
    if (sees_test_stage == 3) {
        zox_tst_waiting = "the paused game's menu";
        if (!get_pause_menu(world) || zox_current_time - sees_test_time < 1) {
            return 0;
        }
        seen[0] = 0;
        control_sees(world, player, 720, seen, sizeof(seen));
        zox_tst_check(strstr(seen, "button ") != NULL, "a paused game's buttons aren't told");
        return 1;
    }
    char ahead[32], behind[32];
    snprintf(ahead, sizeof(ahead), "enemy %s ", swarm_kinds[0].name);
    snprintf(behind, sizeof(behind), "enemy %s ", swarm_kinds[1].name);
    zox_log("[tst] it sees:\n%s", seen);
    zox_tst_check(strstr(seen, "sees at") && strstr(seen, "sees end"), "it isn't all told");
    zox_tst_check(strstr(seen, ahead) != NULL, "the %s ahead isn't seen", swarm_kinds[0].name);
    zox_tst_check(!strstr(seen, behind), "the %s behind is seen", swarm_kinds[1].name);
    zox_tst_check(strstr(seen, "ground 33") && strstr(seen, "text ["), "the ground or the ui isn't told");
    button_event_pause_game(world, (ClickEventData) { .clicker = player });
    sees_test_time = zox_current_time;
    sees_test_stage++;
    return 0;
}

static void zwarm_sees_check(ecs* world) {
    (void) world;
}
