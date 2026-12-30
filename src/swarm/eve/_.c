// a player's character is out of health: its run is over
void swarm_fainted_event(iter* it) {
    zox_sys_world();
    const entity swarm = local_swarm(world);
    if (swarm) {
        zox_add(swarm, SwarmOver);
    }
}

// a gold puff round each of a summoner's pals, it's a level higher
static void show_swarm_pals_raised(ecs* world, entity summoner) {
    const entity swarm = local_swarm(world);
    if (!swarm) {
        return;
    }
    zox_each_child(world, swarm, zox_id(Summoned2), e) {
        if (zox_get_link(world, e, SummonedBy) == summoner) {
            spawn_swarm_puff(world, swarm, zox_getv(e, Position2), zox_getv(e, Scale1), (color) { 255, 214, 84, 255 });
        }
    }
}

// a character died: one more kill for the player's character that last hit it, or its pal
void swarm_kill_event(iter* it) {
    zox_sys_world();
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        entity killer = zox_get_link(world, e, AttackerLink);
        if (zox_valid(killer) && zox_has(killer, Summoned2) && zox_has(e, SwarmEnemy) && pal2_learn(world, killer, zox_getv(e, ExperienceValue))) {
            show_swarm_pals_raised(world, zox_get_link(world, killer, SummonedBy));
        }
        killer = zox_valid(killer) && zox_has(killer, Summoned2) ? zox_get_link(world, killer, AllyLink) : killer;      // a pal's are its owner's
        const entity kills = zox_valid(killer) && zox_has(killer, PlayerCharacter2) ? zox_get_child_by_id(world, killer, zox_id(StatKills)) : 0;
        if (zox_valid(kills) && killer == zox_get_link(world, e, AttackerLink) && zox_has(e, SwarmEnemy)) {
            raise2(world, killer, zox_getv(e, Position2));     // its own only, not its undead's
        }
        if (zox_valid(kills)) {
            zox_getm(kills, StatValue)->value++;    // at once: two may die in a frame
            zox_add(kills, DataDirty);              // its save
        }
    }
}

// a coin's level as it drops: the finer the less often, a boss's one finer at least
static byte roll_swarm_coin(byte boss) {
    const int roll = rand_range(0, 100);
    byte level = 0;
    while (level + 1 < swarm_coins_count && roll < swarm_coins[level + 1].chance) {
        level++;
    }
    return boss && !level && swarm_coins_count > 1 ? 1 : level;
}

// an enemy died: a puff where it was, its experience and now and then a coin
void swarm_enemy_died_event(iter* it) {
    zox_sys_world();
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        const entity swarm = zox_get_parent(world, e);
        if (zox_valid(swarm)) {
            const float2 at = zox_getv(e, Position2);
            spawn_swarm_puff(world, swarm, at, zox_getv(e, Scale1), (color) { 196, 72, 60, 255 });
            spawn_swarm_shard(world, swarm, at, zox_getv(e, ExperienceValue));
            if (zox_has(e, SwarmBoss) && rand_range(0, 100) < swarm_boss_pal) {
                spawn_swarm_drop(world, swarm, (float2) { at.x, at.y + zwarm_tile_scale }, swarm_pals[rand_range(swarm_pals_skills, swarm_pals_count)].name, swarm_pal_drop);
            }
            const int coins = zox_has(e, SwarmBoss) ? swarm_boss_coins : rand_range(0, 100) < swarm_coin_chance;
            for (int j = 0; j < coins; j++) {      // side by side
                spawn_swarm_coin(world, swarm, (float2) { at.x + zwarm_tile_scale / 2 * (j + 1), at.y },
                    roll_swarm_coin(!j && zox_has(e, SwarmBoss)));
            }
        }
        zox_delete(e);
    }
}

// an enemy's slowed: frost comes off it
void swarm_slowed_event(iter* it) {
    zox_sys_world();
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        const entity swarm = zox_get_parent(world, e);
        if (zox_valid(swarm)) {
            spawn_swarm_puff(world, swarm, zox_getv(e, Position2), zox_getv(e, Scale1), (color) { 170, 226, 255, 255 });
        }
    }
}

// a pal died: its owner's skill brings another
void swarm_pal_died_event(iter* it) {
    zox_sys_world();
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        const entity swarm = zox_get_parent(world, e);
        if (zox_valid(swarm)) {
            spawn_swarm_puff(world, swarm, zox_getv(e, Position2), zox_getv(e, Scale1), (color) { 170, 176, 196, 255 });
        }
        zox_delete(e);
    }
}

static void zox_events_swarm(ecs* world) {
    zox_on_add(swarm_settings_event, [none] settings.Settings, [none] core.Initialize);
    zox_on_add(swarm_hurt_event, [none] combat.JustHit, [none] controllers2.PlayerCharacter2);
    zox_on_add(swarm_open_event, [none] zoxgame.ActionOpen, [none] inputs.KeyDown);
    zox_on_add(swarm_kill_event, [none] core.Dead, [none] characters2.Character2D);     // before the dead one goes
    zox_on_add(swarm_enemy_died_event, [none] core.Dead, [none] zoxgame.SwarmEnemy);
    zox_on_add(swarm_slowed_event, [none] characters2.Slowed, [none] zoxgame.SwarmEnemy);
    zox_on_add(swarm_pal_died_event, [none] core.Dead, [none] skills2.Summoned2);
    zox_on_add(swarm_fainted_event, [none] stats.Fainted, [none] controllers2.PlayerCharacter2);
}
