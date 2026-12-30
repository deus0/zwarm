// tst: zwarm_level, a level gained stops the game for a pick of three gifts, a card each that slides in (zwarm_level.bmp)
//  - one clicked is the character's and the game goes on, two levels are two picks; its items along the bottom (zwarm_items.bmp)
//  - an item's stats are its carrier's; with one slot no second skill is offered, with two there is
//  - run: zox_tst_game=zwarm bash bsh/tst.sh zwarm_level
static byte level_test_stage;
static int level_test_picks;
static double level_test_time;

// its cards: a picture on each, and how far they've yet to slide
static float level_test_cards(ecs* world, entity menu, int* count) {
    const entity body = zox_get_child_by_id(world, menu, zox_id(WindowBody)), character = zox_get_link(world, zox_players[0], CharacterLink);
    float shift = 0;
    entity choices[swarm_choices_most];
    get_swarm_choices(world, character, choices);
    *count = 0;
    zox_each_child(world, body, zox_id(SwarmGiftCard), card) {
        shift = float_max(shift, fabsf(zox_getv(card, LayoutShift)));
        zox_tst_check(zox_valid(zox_get_link(world, choices[zox_getv(card, ChildIndex)], TextureLink)), "card [%i] has no picture", *count);
        (*count)++;
    }
    return shift;
}

static float level_test_stat(ecs* world, entity character, const char* name) {
    return zox_getv(child_named(world, character, zox_id(Stat), name), StatValue);
}

// new skills offered over many levels
static int level_test_new_skills(ecs* world, entity character) {
    const entity soul = zox_get_child_by_id(world, character, zox_id(StatSoul));
    const float level = zox_getv(soul, StatValue);
    int skills = 0;
    for (int i = 0; i < 20; i++) {
        entity choices[swarm_choices_most];
        zox_getm(soul, StatValue)->value = i;
        const int count = get_swarm_choices(world, character, choices);
        zox_tst_check(count == swarm_choices_most, "[%i] offered", count);
        for (int j = 0; j < count; j++) {
            skills += zox_has(choices[j], Skill) && !find_swarm_skill(world, character, choices[j]);
            zox_tst_check(choices[j] != choices[(j + 1) % count], "one offered twice");
        }
    }
    zox_getm(soul, StatValue)->value = level;
    return skills;
}

static byte zwarm_level_ready(ecs* world) {
    const entity player = zox_players[0], character = zox_valid(player) ? zox_get_link(world, player, CharacterLink) : 0;
    const byte state = zox_valid(local_game) ? zox_getv(local_game, GameState) : zox_game_none;
    const entity swarm = swarm_test_swarm(world), menu = level_test_stage ? get_pause_menu(world) : 0;
    zox_tst_progress(level_test_stage * 1000 + level_test_picks * 100 + state);
    if (swarm) {
        zox_setv(swarm, TimerTime, swarm_every);    // none come
    }
    switch (level_test_stage) {
        case 0:
            zox_tst_waiting = "the player to play";
            if (!swarm || !zox_valid(character) || zox_getv(player, PlayerState) != zox_player_state_playing) {
                return 0;
            }
            const float most = zox_getv(zox_get_child_by_id(world, character, zox_id(StatSoul)), ExperienceMax);
            experience_add(world, character, most + experience_max_next(most), 0);
            break;
        case 1:
            zox_tst_waiting = "a pick of gifts";
            if (!menu || state != zox_game_state_paused) {
                return 0;
            }
            int count;
            const float away = level_test_cards(world, menu, &count);
            zox_tst_check(count == swarm_choices_most, "[%i] cards", count);
            zox_tst_check(away > 100, "they start [%f] pixels off", away);
            level_test_time = zox_current_time;
            break;
        case 2:
            zox_tst_waiting = "its cards to slide in";
            if (zox_current_time - level_test_time < 1) {
                return 0;
            }
            int slid;
            zox_tst_check(!level_test_cards(world, menu, &slid), "they're not on their places");
            if (!level_test_picks) {
                swarm_test_shot("zwarm_level.bmp");
            }
            break;
        case 3:
            if (zox_screenshot_request[0]) {
                return 0;
            }
            if (!menu || !zox_tst_menus_click(world, player, menu, &button_event_swarm_gift, "a gift")) {
                return 1;
            }
            level_test_picks++;
            break;
        case 4:
            zox_tst_waiting = "it to go as one's picked";
            if (menu) {
                return 0;
            }
            if (level_test_picks < 2) {
                level_test_stage = 1;
                return 0;
            }
            level_test_time = zox_current_time;
            break;
        case 5:
            zox_tst_waiting = "the game to go on";
            if (state != zox_game_state_playing || zox_current_time - level_test_time < 1) {
                return 0;
            }
            const char* names[] = { "heart", "amulet", "herb", "coin" };
            for (int i = 0; i < 4; i++) {
                give_item(world, character, child_named(world, zox_get_link(world, local_game, RealmLink), zox_id(Item), names[i]), 1);
            }
            level_test_time = zox_current_time;
            break;
        case 6:
            zox_tst_waiting = "its items to show";
            if (zox_current_time - level_test_time < 0.5) {
                return 0;
            }
            swarm_test_shot("zwarm_items.bmp");
            break;
        case 7:
            return !zox_screenshot_request[0];
    }
    level_test_stage++;
    return 0;
}

static void zwarm_level_check(ecs* world) {
    const entity player = zox_players[0], character = zox_get_link(world, player, CharacterLink);
    const entity realm = zox_get_link(world, local_game, RealmLink);
    zox_tst_check(level_test_picks == 2, "[%i] picks of two levels", level_test_picks);
    zox_tst_check(!get_swarm_chooser(world), "it still has one to pick");
    zox_tst_check(level_test_stat(world, character, "soul") == 3, "its level is [%f]", level_test_stat(world, character, "soul"));
    const float power = level_test_stat(world, character, "power");
    give_swarm_gift(world, character, child_named(world, realm, zox_id(Item), "amulet"));
    zox_tst_check(level_test_stat(world, character, "power") == power + 2, "an amulet's power is [%f] after [%f]",
        level_test_stat(world, character, "power"), power);
    const entity health = zox_get_child_by_id(world, character, zox_id(StatHealth));
    const float most = zox_getv(health, StatValueMax);
    give_swarm_gift(world, character, child_named(world, realm, zox_id(Item), "heart"));
    zox_tst_check(zox_getv(health, StatValueMax) == most + swarm_heart_health, "a heart's health is [%f] after [%f]",
        zox_getv(health, StatValueMax), most);
    set_swarm_slots(world, 1);
    zox_tst_check(!level_test_new_skills(world, character), "a new skill is offered with no room");
    set_swarm_slots(world, 2);
    zox_tst_check(level_test_new_skills(world, character), "no new skill is offered with room");
    set_swarm_slots(world, 1);
    const entity fireball = child_named(world, realm, zox_id(Skill), "fireball"), own = find_swarm_skill(world, character, fireball);
    const float damage = zox_getv(own, SkillDamage);
    give_swarm_gift(world, character, fireball);
    zox_tst_check(zox_getv(own, SkillDamage) > damage, "a fireball again is no stronger [%f]", damage);
    const uint errors = zox_log_errors_count - zox_tst_errors_start;
    zox_tst_check(!errors, "[%u] errors logged", errors);
}
