// a realm's stats and skills, its characters' are made from them

// the levels it has and the health it loses, its theme's coolest and warmest colours, and its kills
void zwarm_stats_spawn_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    zox_sys_begin();
    zox_sys_out(GenerateCounter);
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        zox_sys_o(GenerateCounter, counter);
        generate_step_end(world, e, zox_id(GenerateStats), counter);
        restyle_from_theme(world, e);       // its ui too, the theme just made
        const entity soul = spawn_realm_stat(world, e, prefab_stat_level, "soul", "soul",
            color_to_color_rgb(find_coolest_color(world, e, zox_id(ColorMid), zox_id(ColorVivid), (color) { 92, 132, 232, 255 })));
        zox_add(soul, StatSoul);
        const entity health = spawn_realm_stat(world, e, prefab_stat_state, "health", "health",
            color_to_color_rgb(find_warmest_color(world, e, zox_id(ColorMid), zox_id(ColorVivid), (color) { 196, 44, 52, 255 })));
        zox_add(health, StatHealth);
        const entity kills = spawn_realm_stat(world, e, prefab_stat_base, "kills", "physical_damage", color_rgb_white);
        zox_add(kills, StatKills);
        const entity time = spawn_realm_stat(world, e, prefab_stat_base, "time", "soul", color_rgb_white);
        zox_add(time, StatTime);
        // what its items add to, and the gifts it has yet to pick
        const entity vitality = spawn_realm_stat(world, e, prefab_stat_attribute, "vitality", "health", color_rgb_white);
        set_realm_stat_scale(world, health, vitality, swarm_heart_health);
        const entity power = spawn_realm_stat(world, e, prefab_stat_base, "power", "physical_damage", color_rgb_white);
        zox_link(world, power, StatDefenceLink, spawn_realm_stat(world, e, prefab_stat_base, "armor", "physical_damage", color_rgb_white));
        spawn_realm_stat_regen(world, e, prefab_stat_regen, "healing", "health", color_rgb_white, health);
        const entity choice = spawn_realm_stat(world, e, prefab_stat_currency, "choice", "soul", color_rgb_white);
        zox_add(choice, StatChoice);
        zox_setv(choice, StatLevelReward, 1);
        const entity found = spawn_realm_stat(world, e, prefab_stat_currency, "found", "soul", color_rgb_white);
        zox_add(found, StatFound);
        const entity chests = spawn_realm_stat(world, e, prefab_stat_base, "chests", "soul", color_rgb_white);
        zox_add(chests, StatChests);
    }
    zox_sys_on_end();
} zoxd_system(zwarm_stats_spawn_system);

// an item's or a skill's icon, its graph's (res/graphs/textures/<name>.graph) drawn once, still
static void set_item_picture(ecs* world, entity item, entity realm, const char* name) {
    const entity graph = find_texture_graph(world, name);
    if (!graph) {
        zox_loge("item [%s] has no picture", name);
        return;
    }
    const entity icon = spawn_texture_frame(world, realm, graph, seed_of(zox_getv(realm, Seed), name, 1), 0, 0);
    zox_set_parent(world, icon, realm);
    zox_link(world, item, TextureLink, icon);
}

// its skills, its items, and the coins that are its money
void zwarm_skills_spawn_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    zox_sys_begin();
    zox_sys_out(GenerateCounter);
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        zox_sys_o(GenerateCounter, counter);
        generate_step_end(world, e, zox_id(GenerateSkills), counter);
        const entity power = child_named(world, e, zox_id(Stat), "power");
        for (int j = 0; j < swarm_skills_count; j++) {
            const swarm_skill* kind = &swarm_skills[j];
            const float range = kind->range * zwarm_tile_scale;
            const entity skill = kind->kind == swarm_summons ? spawn_realm_skill(world, e, prefab_skill, kind->name, "punch", kind->tint) : kind->kind != swarm_shoots && kind->kind != swarm_raises ?
                spawn_realm_skill_melee(world, e, prefab_skill_melee, kind->name, "slash", kind->tint, kind->least, kind->most, range, 0, 0, 0, kind->every, 0.25f) :
                spawn_realm_skill_shoot(world, e, prefab_skill_shoot, kind->name, "shoot", kind->tint, kind->least, kind->most, range, 0, 0, 0, kind->every);
            if (kind->kind == swarm_strikes) {
                zox_setv(skill, SkillCount, kind->count);
            }
            if (kind->kind == swarm_summons) {
                summon2_skill(world, skill, kind->count, swarm_pal_lost);
                skill_set_cast(world, skill, 0, kind->every);
                zox_setv(skill, ExperienceValue, 0);
            } else if (kind->kind == swarm_strikes) {
                zox_add(skill, SkillStrikes);
                zox_link(world, skill, FlowGroupLink, swarm_picture(world, e, find_texture_graph(world, "lightning"), "lightning"));
            } else if (kind->kind == swarm_cuts) {
                zox_setv(skill, SkillArc, kind->arc * degrees_to_radians);
                const char* swing = kind->arc < 360 ? "slash_swing" : "nova";
                zox_link(world, skill, FlowGroupLink, swarm_picture(world, e, find_texture_graph(world, swing), swing));
            } else {
                zox_setv(skill, Scale1, kind->size * zwarm_tile_scale);
                zox_setv(skill, Brightness, 1.6f);
            }
            if (kind->kind == swarm_raises) {
                raise2_skill(world, skill, kind->count, swarm_raised);
                zox_setv(skill, ExperienceValue, 0);
            }
            if (kind->slows.y) {
                zox_setv(skill, SkillSlows, kind->slows);
            }
            if (kind->pal) {
                zox_setv(skill, ByteValue, kind->pal);
            }
            set_item_picture(world, skill, e, kind->name);
            zox_link(world, skill, SkillDamageStat, power);
            zox_add(skill, SwarmGift);
            zox_add_id(skill, rarity_tag(kind->rarity));
        }
        const entity punch = spawn_realm_skill_melee(world, e, prefab_skill_melee, "punch", "punch", color_white, 1, 1, 1, 0, 0, 0, swarm_punch_every, 0.25f);
        zox_setv(punch, SkillArc, swarm_punch_arc * degrees_to_radians);
        zox_link(world, punch, SkillDamageStat, power);     // armor is against it
        zox_add(punch, SwarmPunch);
        for (int j = 0; j < swarm_items_count; j++) {
            const swarm_item* kind = &swarm_items[j];
            const entity item = spawn_realm_item(world, e, prefab_item_stackable, kind->name, "");
            set_item_picture(world, item, e, kind->name);
            spawn_stat_base(world, item, child_named(world, e, zox_id(Stat), kind->stat), kind->amount);
            zox_add(item, SwarmGift);
            zox_add_id(item, rarity_tag(kind->rarity));
        }
        for (int j = 0; j < swarm_pals_count; j++) {
            const swarm_pal* kind = &swarm_pals[j];
            swarm_picture(world, e, find_texture_graph(world, kind->name), kind->name);      // drawn before one comes
            if (j < swarm_pals_skills) {
                continue;
            }
            const entity item = spawn_realm_item(world, e, prefab_item_active, kind->name, "");
            set_item_picture(world, item, e, kind->name);
            pal2_item(world, item, swarm_pal_every, swarm_pal_lost);
            zox_setv(item, ByteValue, j);
            zox_add(item, SwarmGift);
            zox_add_id(item, rarity_tag(kind->rarity));
        }
        for (int j = 0; j < swarm_coins_count; j++) {
            const entity coin = spawn_realm_item(world, e, prefab_item_stackable, swarm_coins[j].name, "");
            set_item_picture(world, coin, e, swarm_coins[j].name);
            zox_add(coin, Coin);
            zox_setv(coin, ByteValue, j + 1);
        }
    }
    zox_sys_on_end();
} zoxd_system(zwarm_skills_spawn_system);

static void zwarm_stats_generate_event(iter* it) {
    generate_steps_begin(it, zox_id(GenerateStats));
}

static void zwarm_skills_generate_event(iter* it) {
    generate_steps_begin(it, zox_id(GenerateSkills));
}
