// what's kept between runs: settings, saved as the others are, on no tab of the options menu
//  - not put back by its reset (no SettingDefault)
static void swarm_settings_event(iter* it) {
    zox_sys_world();
    for (int i = 0; i < it->count; i++) {
        const entity coins = spawn_setting_float(world, it->entities[i], "Swarm Coins", 0, (float2) { 0, 1000000 });
        const entity kills = spawn_setting_float(world, it->entities[i], "Swarm Best Kills", 0, (float2) { 0, 1000000 });
        const entity seconds = spawn_setting_float(world, it->entities[i], "Swarm Best Seconds", 0, (float2) { 0, 1000000 });
        const entity most = spawn_setting_float(world, it->entities[i], "Swarm Best Level", 0, (float2) { 0, 1000000 });
        const entity level = spawn_setting_byte_slider(world, it->entities[i], "Swarm Level", 0, (byte2) { 0, zwarm_levels_count - 1 });
        zox_remove(kills, SettingDefault);
        zox_remove(seconds, SettingDefault);
        zox_remove(most, SettingDefault);
        zox_remove(level, SettingDefault);
        zox_add(kills, SettingSwarmKills);
        zox_add(seconds, SettingSwarmSeconds);
        zox_add(most, SettingSwarmBestLevel);
        zox_add(level, SettingSwarmLevel);
        const entity slots = spawn_setting_byte_slider(world, it->entities[i], "Swarm Slots", 1, (byte2) { 1, swarm_slots_most });
        const entity kind = spawn_setting_byte_slider(world, it->entities[i], "Swarm Class", 0, (byte2) { 0, swarm_classes_count - 1 });
        zox_remove(coins, SettingDefault);
        zox_remove(kind, SettingDefault);
        zox_add(kind, SettingSwarmClass);
        zox_remove(slots, SettingDefault);
        zox_add(coins, SettingSwarmCoins);
        zox_add(slots, SettingSwarmSlots);
    }
}

static float get_swarm_float(ecs* world, entity id) {
    const entity e = find_setting(world, id);
    return e ? zox_getv(e, SettingFloat) : 0;
}

static void set_swarm_float(ecs* world, entity id, float value) {
    const entity e = find_setting(world, id);
    if (e) {
        zox_setm(e, SettingFloat, value);
        zox_add(e, Dirty);
        zox_add(e, Refresh);    // its save
    }
}

static int get_bank_coins(ecs* world) {
    return (int) get_swarm_float(world, zox_id(SettingSwarmCoins));
}

static void set_bank_coins(ecs* world, int coins) {
    set_swarm_float(world, zox_id(SettingSwarmCoins), coins);
}

static entity swarm_best_id(byte best) {
    return best == swarm_best_kills ? zox_id(SettingSwarmKills) : best == swarm_best_seconds ? zox_id(SettingSwarmSeconds) : zox_id(SettingSwarmBestLevel);
}

static byte has_swarm_achievement(ecs* world, int i) {
    return get_swarm_float(world, swarm_best_id(swarm_achievements[i].best)) >= swarm_achievements[i].amount;
}

static byte get_swarm_byte(ecs* world, entity id, byte without) {
    const entity e = find_setting(world, id);
    return e ? zox_getv(e, SettingByte) : without;
}

static void set_swarm_byte(ecs* world, entity id, byte value) {
    const entity e = find_setting(world, id);
    if (e) {
        zox_setm(e, SettingByte, value);
        zox_add(e, Dirty);
        zox_add(e, Refresh);
    }
}

static byte get_swarm_slots(ecs* world) {
    return get_swarm_byte(world, zox_id(SettingSwarmSlots), 1);
}

static void set_swarm_slots(ecs* world, byte slots) {
    set_swarm_byte(world, zox_id(SettingSwarmSlots), slots);
}

// a character's class, one not yet a run's is the one picked
static const swarm_class* get_swarm_class(ecs* world, entity e) {
    const byte i = zox_valid(e) && zox_has(e, SwarmClass) ? zox_getv(e, SwarmClass) : get_swarm_byte(world, zox_id(SettingSwarmClass), 0);
    return &swarm_classes[i < swarm_classes_count ? i : 0];
}

static entity find_swarm_class_graph(ecs* world, entity e) {
    return find_texture_graph(world, get_swarm_class(world, e)->name);
}

// a run is over and left: its save goes, there's no going on with it
static void forget_swarm_run(ecs* world, entity realm) {
    const FolderPath* path = zox_has(realm, FolderPath) ? zox_get(realm, FolderPath) : NULL;
    if (path && path->value[0] && has_path_directory(path->value) && !delete_dir(path->value)) {
        zox_loge("the run's save [%s] couldn't be deleted", path->value);
    }
}

// and the coins its players carry are banked
static void bank_swarm_coins(ecs* world) {
    int coins = 0;
    for (int i = 0; i < players_playing; i++) {
        const entity character = zox_valid(zox_players[i]) ? zox_get_link(world, zox_players[i], CharacterLink) : 0;
        coins += zox_valid(character) ? count_swarm_coins(world, character) : 0;
    }
    if (coins) {
        set_bank_coins(world, get_bank_coins(world) + coins);
    }
}

// and what it did better than any before it
static void keep_swarm_bests(ecs* world, entity swarm) {
    float bests[swarm_bests_count] = { 0 };
    bests[swarm_best_seconds] = zox_getv(swarm, ClockTime);
    for (int i = 0; i < players_playing; i++) {
        const entity character = zox_valid(zox_players[i]) ? zox_get_link(world, zox_players[i], CharacterLink) : 0;
        const entity kills = zox_valid(character) ? zox_get_child_by_id(world, character, zox_id(StatKills)) : 0;
        const entity soul = zox_valid(character) ? zox_get_child_by_id(world, character, zox_id(StatSoul)) : 0;
        bests[swarm_best_kills] = float_max(bests[swarm_best_kills], zox_valid(kills) ? zox_getv(kills, StatValue) : 0);
        bests[swarm_best_level] = float_max(bests[swarm_best_level], zox_valid(soul) ? zox_getv(soul, StatValue) : 0);
    }
    for (byte i = 0; i < swarm_bests_count; i++) {
        if (bests[i] > get_swarm_float(world, swarm_best_id(i))) {
            set_swarm_float(world, swarm_best_id(i), bests[i]);
        }
    }
}
