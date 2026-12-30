// tst: zwarm_resume, a run left before it's over is resumed (Continue) as it was: its player's place, health, level, kills,
//  power and items, its skill's damage, the chests it opened, its time and wave (zwarm_resume.bmp). Its coins aren't banked till it's over
//  - run: zox_tst_game=zwarm bash bsh/tst.sh zwarm_resume
#define resume_test_time 100

typedef struct {
    float2 place;
    float health, most, kills, power, soul, experience, damage;
    int coins, hearts, skills, stats, opened, chests;
} resume_test_state;
static resume_test_state resume_left, resume_back;
static byte resume_test_stage, resume_test_wave;
static double resume_test_at, resume_test_clock;
static int resume_test_banked = -1;

static resume_test_state resume_test_look(ecs* world, entity character) {
    const entity health = zox_get_child_by_id(world, character, zox_id(StatHealth)), soul = zox_get_child_by_id(world, character, zox_id(StatSoul));
    resume_test_state s = { .place = zox_getv(character, Position2), .health = zox_getv(health, StatValue), .most = zox_getv(health, StatValueMax),
        .kills = level_test_stat(world, character, "kills"), .power = level_test_stat(world, character, "power"),
        .soul = zox_getv(soul, StatValue), .experience = zox_getv(soul, ExperienceValue),
        .damage = zox_getv(zox_get_child_by_id(world, character, zox_id(Skill)), SkillDamage), .opened = get_swarm_opened(world, character),
        .chests = zox_get_children_count_by_id(world, swarm_test_swarm(world), zox_id(SwarmChest)), .coins = count_swarm_coins(world, character),
        .skills = zox_get_children_count_by_id(world, character, zox_id(Skill)), .stats = zox_get_children_count_by_id(world, character, zox_id(Stat)) };
    zox_each_child(world, zox_get_child_by_id(world, character, zox_id(Inventory)), zox_id(Slot), slot) {
        const entity item = zox_get_link(world, slot, DataLink);
        if (zox_valid(item) && name_is(zox_get(item, ZoxName)->value, "heart")) {
            s.hearts += zox_getv(item, Quantity);
        }
    }
    return s;
}

static byte zwarm_resume_ready(ecs* world) {
    const entity player = zox_players[0], swarm = swarm_test_swarm(world);
    const entity character = zox_valid(player) ? zox_get_link(world, player, CharacterLink) : 0;
    const byte state = zox_valid(local_game) ? zox_getv(local_game, GameState) : zox_game_none;
    const byte plays = swarm && zox_valid(character) && zox_getv(player, PlayerState) == zox_player_state_playing;
    const double time = zox_current_time - resume_test_at;
    zox_tst_progress(resume_test_stage * 100 + state);
    if (swarm && resume_test_stage != 2) {
        zox_setv(swarm, TimerTime, swarm_every);    // none come
    }
    switch (resume_test_stage) {
        case 0:
            zox_tst_waiting = "the player to play";
            if (!plays) {
                return 0;
            }
            const entity realm = zox_get_parent(world, swarm);
            set_bank_coins(world, 0);
            zox_setv(swarm, ClockTime, resume_test_time);
            give_item(world, character, child_named(world, realm, zox_id(Item), "coin"), 7);
            give_swarm_gift(world, character, child_named(world, realm, zox_id(Item), "heart"));
            give_swarm_gift(world, character, child_named(world, realm, zox_id(Item), "amulet"));
            give_swarm_gift(world, character, child_named(world, realm, zox_id(Skill), "fireball"));
            const entity kills = zox_get_child_by_id(world, character, zox_id(StatKills)), health = zox_get_child_by_id(world, character, zox_id(StatHealth));
            zox_setv(kills, StatValue, 42);
            zox_setv(health, StatValue, 61);
            zox_add(health, DataDirty);
            experience_add(world, character, 3, 0);
            zwarm_test_hold(world, zox_key_w, 1);
            break;
        case 1:
            zox_tst_waiting = "it to walk off";
            if (time < 0.6) {
                return 0;
            }
            zwarm_test_hold(world, zox_key_w, 0);
            const entity opened = zox_get_child_by_id(world, character, zox_id(StatChests));
            zox_setv(opened, StatValue, 5);     // two of its chests, its first and its third
            zox_add(opened, DataDirty);
            give_swarm_gift(world, character, child_named(world, zox_get_parent(world, swarm), zox_id(Item), "heart"));
            zox_setv(swarm, TimerTime, swarm_test_now);     // a wave, its time is kept
            break;
        case 2:
            zox_tst_waiting = "a wave";
            if (time < 0.4) {
                return 0;
            }
            break;
        case 3:
            resume_left = resume_test_look(world, character);
            resume_test_clock = zox_getv(swarm, ClockTime);
            zox_tst_waiting = "it left";
            button_event_end_game(world, (ClickEventData) { .clicker = player });
            break;
        case 4:
            zox_tst_waiting = "the main menu";
            if (state != zox_game_none || !end_test_menu(world, zox_id(MenuMain)) || time < 1) {
                return 0;
            }
            resume_test_banked = get_bank_coins(world);
            char* path = newest_save_path();
            zox_tst_check(path, "the run has no save");
            if (!path) {
                return 1;
            }
            zox_delete(end_test_menu(world, zox_id(MenuMain)));
            load_save_realm(world, local_game, path);
            free(path);
            delay_event(world, &delay_spawn_menu_realm, player, 0.01);
            break;
        case 5:
            zox_tst_waiting = "the realm's menu";
            if (!end_test_menu(world, zox_id(MenuRealm)) || time < 1) {
                return 0;
            }
            if (!zox_tst_menus_click(world, player, end_test_menu(world, zox_id(MenuRealm)), &button_event_menu_realm_confirm, "enter")) {
                return 1;
            }
            break;
        case 6:
            zox_tst_waiting = "the run to go on";
            if (!plays) {
                resume_test_at = zox_current_time;
                return 0;
            }
            if (time < 0.5) {
                return 0;
            }
            resume_back = resume_test_look(world, character);
            resume_test_clock = zox_getv(swarm, ClockTime) - resume_test_clock;
            resume_test_wave = zox_getv(swarm, Count);
            zox_tst_check(zox_has(character, Loaded) && zox_has(character, SaveJournal), "it isn't its save's character");
            swarm_test_shot("zwarm_resume.bmp");
            break;
        case 7:
            return !zox_screenshot_request[0];
    }
    resume_test_stage++;
    resume_test_at = zox_current_time;
    return 0;
}

static void zwarm_resume_check(ecs* world) {
    const resume_test_state a = resume_left, b = resume_back;
    zox_tst_check(resume_test_banked == 0, "[%i] coins banked before it's over", resume_test_banked);
    zox_tst_check(swarm_test_distance(a.place, b.place) < 0.5f, "it's [%f] tiles from where it left", swarm_test_distance(a.place, b.place));
    zox_tst_check(a.most == swarm_classes[0].health + 2 * swarm_heart_health, "two hearts made its health [%f]", a.most);
    zox_tst_check(b.most == a.most && float_abs(a.health - b.health) < 1, "health [%f] of [%f], it left with [%f] of [%f]", b.health, b.most, a.health, a.most);
    zox_tst_check(a.kills == 42 && b.kills == a.kills, "[%f] kills, it left with [%f]", b.kills, a.kills);
    zox_tst_check(b.power == a.power && a.power, "power [%f], it left with [%f]", b.power, a.power);
    zox_tst_check(b.soul == a.soul && b.experience == a.experience, "level [%f] and [%f], it left at [%f] and [%f]", b.soul, b.experience, a.soul, a.experience);
    zox_tst_check(b.damage == a.damage, "its skill does [%f], it left at [%f]", b.damage, a.damage);
    zox_tst_check(b.coins == 7 && b.hearts == 2, "[%i] coins and [%i] hearts, it left with [%i] and [%i]", b.coins, b.hearts, a.coins, a.hearts);
    zox_tst_check(b.skills == a.skills && b.stats == a.stats, "[%i] skills and [%i] stats, it left with [%i] and [%i]", b.skills, b.stats, a.skills, a.stats);
    zox_tst_check(fabs(resume_test_clock) < swarm_every, "its time is [%f] seconds off", resume_test_clock);
    zox_tst_check(resume_test_wave == (int) (resume_test_time / swarm_every), "it's at wave [%i]", resume_test_wave);
    const entity realm = zox_get_link(world, local_game, RealmLink);
    const int chests = find_zwarm_level(zox_getv(realm, Seed))->chests;
    zox_tst_check(a.chests == chests && b.opened == 5 && b.chests == chests - 2, "[%i] chests with [%i] opened, it left with [%i]", b.chests, b.opened, a.chests);
    const uint errors = zox_log_errors_count - zox_tst_errors_start;
    zox_tst_check(!errors, "[%u] errors logged", errors);
}
