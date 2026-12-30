// a picture by its graph's name, one for all like it in a realm: its colours by the realm's seed
static entity swarm_picture(ecs* world, entity realm, entity graph, const char* name) {
    return spawn_texture_group(world, realm, graph, seed_of(zox_getv(realm, Seed), name, 0));
}

// a ring of dust round one as it comes and as it dies, gone in a second
static void spawn_swarm_puff(ecs* world, entity parent, float2 position, float scale, color tint) {
    const entity e = spawn_particle2D_emitter(world, 0, swarm_puffs, float2_single(scale), tint, 0.7f, prefab_swarm_puff);
    zox_setv(e, Position2, position);
    zox_setv(e, ParticleWaveInterval, 1);
    zox_setv(e, ParticleEmitLimit, swarm_puffs);
    zox_setv(e, DestroyInTime, 1);
    zox_set_parent_non_fragment(world, e, parent);
}

// an enemy's experience on the ground
static entity spawn_swarm_shard(ecs* world, entity swarm, float2 position, float xp) {
    const entity realm = zox_get_parent(world, swarm);
    const entity e = spawn_pickup2(world, swarm, swarm_picture(world, realm, find_texture_graph(world, "shard"), "shard"), position,
        swarm_shard_size * zwarm_tile_scale);
    zox_setv(e, ExperienceValue, xp);
    return e;
}

// one of its realm's items on the ground, by its name
static entity spawn_swarm_drop(ecs* world, entity swarm, float2 position, const char* name, float size) {
    const entity realm = zox_get_parent(world, swarm);
    const entity e = spawn_pickup2(world, swarm, swarm_picture(world, realm, find_texture_graph(world, name), name), position,
        size * zwarm_tile_scale);
    zox_set_link(world, e, ItemLink, child_named(world, realm, zox_id(Item), name));
    return e;
}

// a coin on the ground, its realm's item of a level (dat/coins.c)
static entity spawn_swarm_coin(ecs* world, entity swarm, float2 position, byte level) {
    return spawn_swarm_drop(world, swarm, position, swarm_coins[level].name, swarm_coin_size);
}

// a level's chests, those a character opened (its bits) gone
static void spawn_swarm_chests(ecs* world, entity swarm, uint opened) {
    const entity realm = zox_get_parent(world, swarm);
    const lint seed = zox_getv(realm, Seed);
    const int count = int_min(swarm_chests_most, find_zwarm_level(seed)->chests);
    int2 tiles[swarm_chests_most];
    for (int i = 0; i < count; i++) {
        if (!find_swarm_chest_tile(seed, tiles, i, &tiles[i])) {
            return;     // no room for those after it either
        }
        if (opened >> i & 1) {
            continue;
        }
        const entity e = spawn_pickup2(world, swarm, swarm_picture(world, realm, find_texture_graph(world, "chest"), "chest"),
            (float2) { (tiles[i].x + 0.5f) * zwarm_tile_scale, (tiles[i].y + 0.5f) * zwarm_tile_scale }, swarm_chest_size * zwarm_tile_scale);
        zox_setv(e, CollisionDisabled, 1);      // opened, not walked into
        zox_setv(e, SwarmChest, i);
        set_ZoxName(world, e, "chest");
        zox_setv(e, BlockPosition2, tiles[i]);      // on the map
    }
}

// a player's character's, its realm's: a level to raise, a health to lose, its kills, the skill its class starts with
//  - a resumed run's has them from its save, the waves go on from its time
static void give_swarm_player(ecs* world, entity character, entity realm, byte resumed) {
    const entity swarm = zox_get_child_by_id(world, realm, zox_id(Swarm));
    if (zox_valid(swarm) && !zox_valid(zox_get_child_by_id(world, swarm, zox_id(SwarmChest)))) {
        spawn_swarm_chests(world, swarm, get_swarm_opened(world, character));
    }
    if (!zox_valid(zox_get_child_by_id(world, character, zox_id(StatChests)))) {      // a run saved before there were any has none
        spawn_stat_base(world, character, get_realm_stat_by_id(world, realm, zox_id(StatChests)), 0);
        spawn_stat_currency(world, character, get_realm_stat_by_id(world, realm, zox_id(StatFound)), 0);
    }
    zox_setv(character, Target, 0);
    zox_add(character, AutoActions);
    zox_add(character, PickUpperer);
    zox_setv(character, SphereRadius, swarm_reach_out * zwarm_tile_scale);
    zox_add(character, Faints);
    if (resumed) {
        const entity time = zox_get_child_by_id(world, character, zox_id(StatTime));
        if (zox_valid(swarm) && zox_valid(time)) {
            const float seconds = zox_getv(time, StatValue);
            zox_setv(swarm, ClockTime, seconds);
            zox_setv(swarm, Count, (byte) float_min(255, seconds / swarm_every));
        }
        return;
    }
    spawn_stat_base(world, character, get_realm_stat_by_id(world, realm, zox_id(StatTime)), 0);
    spawn_stat_level(world, character, get_realm_stat_by_id(world, realm, zox_id(StatSoul)), 1);
    spawn_stat_state(world, character, get_realm_stat_by_id(world, realm, zox_id(StatHealth)), get_swarm_class(world, 0)->health, get_swarm_class(world, 0)->health);
    spawn_stat_attribute(world, character, get_realm_stat_by_id(world, realm, zox_id(StatKills)), 0);
    spawn_stat_currency(world, character, get_realm_stat_by_id(world, realm, zox_id(StatChoice)), 0);
    spawn_stat_attribute(world, character, child_named(world, realm, zox_id(Stat), "vitality"), 0);
    spawn_stat_base(world, character, child_named(world, realm, zox_id(Stat), "power"), 0);
    spawn_stat_base(world, character, child_named(world, realm, zox_id(Stat), "armor"), get_swarm_class(world, 0)->armor);
    spawn_stat_regen(world, character, child_named(world, realm, zox_id(Stat), "healing"), 0);
    zox_setv(character, SwarmClass, get_swarm_byte(world, zox_id(SettingSwarmClass), 0));
    spawn_user_skill(world, character, child_named(world, realm, zox_id(Skill), get_swarm_class(world, 0)->skill));
}

// how close one of a size comes to a player's
static float swarm_touch(float scale) {
    return (scale + zwarm_player_scale) * crowd2_room;
}

// a body on a realm's ground by its picture's name, with its health and what it hits with (a SwarmPunch)
static entity spawn_swarm_body(ecs* world, entity swarm, entity terrain, const char* name, float2 position, float scale, float speed, float health,
    float least, float most) {
    const entity realm = zox_get_parent(world, swarm), graph = find_texture_graph(world, name);
    if (!graph) {
        zox_loge("the swarm's [%s] has no picture", name);
        return 0;
    }
    zox_instance(prefab_character2);
    zox_setv(e, Scale1, scale);
    zox_setv(e, CharacterSpeed, speed);
    set_ZoxName(world, e, name);
    zox_setv(e, Bounds2D, float2_single(find_zwarm_level(zox_getv(realm, Seed))->half * zwarm_tile_scale - scale * 0.5f));
    set_tile_body(world, e, terrain, position, float2_single(scale * 0.5f));
    zox_remove(e, TextureGPULink);      // its frames have theirs, the material is the one all share
    zox_remove(e, MaterialGPULink);
    zox_setv(e, PictureScale, 1);
    zox_setv(e, PictureFlip, 0);
    zox_setv(e, Character2Doing, 255);
    add_flow_player(world, e, swarm_picture(world, realm, graph, name));
    zox_set_parent(world, e, swarm);
    spawn_stat_state(world, e, get_realm_stat_by_id(world, realm, zox_id(StatHealth)), health, health);
    const entity punch = spawn_user_skill(world, e, zox_get_child_by_id(world, realm, zox_id(SwarmPunch)));
    zox_setv(punch, SkillDamage, least);
    zox_setv(punch, SkillDamageMax, most);
    zox_setv(punch, SkillRange, swarm_touch(scale) + swarm_reach * zwarm_tile_scale - zwarm_player_scale * body2_part);
    spawn_swarm_puff(world, e, position, scale, (color) { 236, 228, 210, 255 });
    return e;
}

// a pal from the skill that keeps it out (spawn_summoned2), by its owner or where it stands
static entity spawn_swarm_pal(ecs* world, entity skill, entity owner, float2 position) {
    const entity swarm = local_swarm(world), terrain = zox_get_link(world, owner, TerrainLink);
    if (!swarm || !zox_valid(terrain) || !is_npc2_prey(world, owner)) {
        return 0;
    }
    if (!zwarm_tile_open(chunk2_read_world_tile(world, terrain, tile_at_position(position, zwarm_tile_scale)))) {
        position = zox_getv(owner, Position2);
    }
    const swarm_pal* kind = &swarm_pals[zox_has(skill, ByteValue) ? zox_getv(skill, ByteValue) : 0];
    const int level = pal2_level(world, skill);
    const float times = pal2_level_times(level), scale = kind->size * float_min(swarm_pal_grown, 1 + swarm_pal_grows * (level - 1)) * zwarm_tile_scale;
    const entity power = child_named(world, owner, zox_id(Stat), "power");
    const float more = zox_valid(power) ? zox_getv(power, StatValue) : 0;
    const entity e = spawn_swarm_body(world, swarm, terrain, kind->name, position, scale, kind->speed, kind->health * times,
        (kind->least + more) * times, (kind->most + more) * times);
    if (e) {
        spawn_pal2(world, e, owner, swarm_touch(scale));
    }
    return e;
}

// a kind's body, and the npc2 that drives it: as strong as it is by now, a bit larger with it
static entity spawn_swarm_enemy(ecs* world, entity swarm, entity terrain, const swarm_kind* kind, float2 position, float strength, byte boss) {
    const float grown = float_min(1.4f, powf(strength, 0.15f)) * (boss ? swarm_boss_size : 1), scale = kind->size * grown * zwarm_tile_scale;
    const float damage = kind->damage * sqrtf(strength) * (boss ? 2 : 1);
    const entity e = spawn_swarm_body(world, swarm, terrain, kind->name, position, scale, kind->speed,
        kind->health * strength * (boss ? swarm_boss_health : 1), damage, damage * 1.5f);
    if (!e) {
        return 0;
    }
    zox_add(e, SwarmEnemy);
    if (boss) {
        zox_add(e, SwarmBoss);
    }
    if (kind->flies) {
        zox_add(e, NoClip);
    }
    zox_link(world, e, AllyLink, swarm);        // they don't hit each other
    zox_setv(e, ExperienceValue, kind->xp * (boss ? swarm_boss_xp : 1));     // its shard's
    spawn_npc2(world, e, swarm_touch(scale));
    return e;
}

// a realm's swarm, its kinds' pictures drawn before any comes (one's shown by what's in it by then)
static entity spawn_swarm(ecs* world, entity realm) {
    const entity e = zox_new();
    zox_add(e, Swarm);
    zox_setv(e, TimerRate, swarm_every);
    zox_setv(e, TimerTime, swarm_soon);
    zox_setv(e, TimerState, 0);
    zox_setv(e, ClockTime, 0);
    zox_setv(e, ClockDelta, 0);
    zox_setv(e, ClockScale, 0);
    zox_link(world, e, ClockLink, realm);
    zox_setv(e, Count, 0);
    zox_set_parent(world, e, realm);
    for (int i = 0; i <= swarm_kinds_count + swarm_coins_count + 1; i++) {
        const int left = i - swarm_kinds_count;
        const char* name = left < 0 ? swarm_kinds[i].name : left < swarm_coins_count ? swarm_coins[left].name : left == swarm_coins_count ? "shard" : "chest";
        const entity graph = find_texture_graph(world, name);
        if (graph) {
            swarm_picture(world, realm, graph, name);
        }
    }
    return e;
}
