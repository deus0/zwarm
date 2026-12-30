// the game's state changed (its core Dirty): at boot the start menu, then the realm's ground
void game_state_zwarm(iter* it) {
    zox_sys_world();
    zox_sys_begin();
    zox_sys_in(GameState);
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        zox_sys_i(GameState, state);
        if (state->value == zox_game_boot) {
            spawn_boot_menu(world);
        } else if (state->value == zox_game_terrain_spawn) {
            const entity realm = zox_get_link(world, e, RealmLink);
            if (zox_valid(realm) && !zox_get_child_by_id(world, realm, zox_id(Chunk2Parent))) {
                spawn_zwarm_ground(world, realm);
                spawn_swarm(world, realm);
            }
        } else if (state->value == zox_game_state_the_end || state->value == zox_game_state_the_clean) {
            // one left before it's over is resumed (Continue); its characters are saved and gone by the clean
            const entity swarm = local_swarm(world);
            if (swarm && zox_has(swarm, SwarmOver)) {
                if (state->value == zox_game_state_the_end) {
                    bank_swarm_coins(world);
                    keep_swarm_bests(world, swarm);
                } else {
                    forget_swarm_run(world, zox_get_parent(world, swarm));
                }
            }
        }
    }
}

#define zwarm_view 14           // tiles, top to bottom

// a player spawned: stood on open ground by the world's middle, a resumed run's where it was
void player_state_zwarm(iter* it) {
    zox_sys_world();
    zox_sys_begin();
    zox_sys_in(PlayerState);
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        zox_sys_i(PlayerState, state);
        const entity character = zox_get_link(world, e, CharacterLink);
        if (state->value != zox_player_state_play_trigger || !zox_valid(character) || zox_has(character, LastPosition2)) {
            continue;
        }
        const entity realm = zox_get_link(world, zox_get_parent(world, e), RealmLink);
        const entity terrain = zox_get_child_by_id(world, realm, zox_id(Chunk2Parent));
        const float2 size = float2_single(zwarm_tile_scale * 0.8f);
        const int2 tile = zwarm_open_tile(zox_getv(realm, Seed));
        const byte resumed = zox_has(character, Loaded);
        const float2 position = resumed ? zox_getv(character, Position2) :
            (float2) { (tile.x + 0.5f) * zwarm_tile_scale, (tile.y + 0.5f) * zwarm_tile_scale };
        set_tile_body(world, character, terrain, position, size);
        zox_setv(character, Scale1, zwarm_player_scale);
        zox_setv(character, Bounds2D, float2_single(find_zwarm_level(zox_getv(realm, Seed))->half * zwarm_tile_scale - size.x));
        give_swarm_player(world, character, realm, resumed);
        set_player2_view(world, e, terrain, zwarm_view);
    }
}

// the player's state changed (its core Dirty): the ui it plays with
static void player_ui_zwarm(iter* it) {
    player_state_each(it, player_state_touch_ui);
    player_state_each(it, player_state_stats_ui);
    player_state_each(it, player_state_swarm_hurt);     // under the others
    player_state_each(it, player_state_minimaps);
    player_state_each(it, player_state_swarm_timer);
    player_state_each(it, player_state_swarm_chest);
    player_state_each(it, player_state_swarm_items);
}

void zox_events_zwarm(ecs* world) {
    zox_system_1(
        zwarm_blocks_spawn_system,
        zoxp_spawn,
        [out] core.GenerateCounter,
        [in] core.Seed,
        [none] realms.Realm,
        [none] blocks.GenerateBlocks
    );
    zox_system_1(
        zwarm_stats_spawn_system,
        zoxp_spawn,
        [out] core.GenerateCounter,
        [none] realms.Realm,
        [none] stats.GenerateStats,
        [none] !colorz.GenerateTheme
    );
    zox_system_1(
        zwarm_skills_spawn_system,
        zoxp_spawn,
        [out] core.GenerateCounter,
        [none] realms.Realm,
        [none] skills.GenerateSkills,
        [none] !stats.GenerateStats
    );
    zox_on_add(zwarm_stats_generate_event, [out] core.GenerateCounter, [none] realms.Realm, [none] core.Generating);
    zox_on_add(zwarm_skills_generate_event, [out] core.GenerateCounter, [none] realms.Realm, [none] core.Generating);
    zox_on_add(zwarm_blocks_generate_event, [out] core.GenerateCounter, [none] realms.Realm, [none] core.Generating);
    zox_on_add(game_state_zwarm, [in] games.GameState, [none] games.Game, [none] core.Dirty);
    zox_on_add(player_state_zwarm, [in] players.PlayerState, [none] players.Player2, [none] core.Dirty);
    zox_on_add(player_ui_zwarm, [in] players.PlayerState, [none] players.Player2, [none] core.Dirty);
}
