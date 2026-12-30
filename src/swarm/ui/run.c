// a new run: who it's played as and where, all on one screen. What's picked is kept for the next one
#define swarm_card_size 60
#define swarm_cards_across 4
#define swarm_cards_left (-24)      // from the middle, the first's

static const color swarm_card_fill = { 48, 40, 72, 255 }, swarm_card_edge = { 92, 80, 128, 255 };
static const color swarm_picked_fill = { 92, 72, 32, 255 }, swarm_picked_edge = { 248, 200, 88, 255 };

static byte get_swarm_pick(ecs* world, entity id, int count) {
    const byte picked = get_swarm_byte(world, id, 0);
    return picked < count ? picked : 0;
}

// who's picked, large, and what it's like
static void spawn_swarm_picked(ecs* world, entity body) {
    const swarm_class* kind = &swarm_classes[get_swarm_pick(world, zox_id(SettingSwarmClass), swarm_classes_count)];
    char line[64], name[32];
    const entity e = spawn_swarm_panel(world, body, -148, 14, (int2) { 160, 196 }, swarm_card_fill, swarm_card_edge);
    zox_add(e, SwarmPicked);
    snprintf(line, sizeof(line), "%s_front", kind->name);       // stood facing out, its card's is as it's played, from above
    spawn_swarm_portrait(world, e, 0, 34, 112, line, 0);
    spawn_swarm_text(world, e, 0, -34, 12, name_text(kind->name, name, sizeof(name)), swarm_paper);
    snprintf(line, sizeof(line), "Health %i  Armor %i", (int) kind->health, (int) kind->armor);
    spawn_swarm_text(world, e, 0, -54, 6, line, (color) { 240, 112, 104, 255 });
    snprintf(line, sizeof(line), "Skill %s", name_text(kind->skill, name, sizeof(name)));
    spawn_swarm_text(world, e, 0, -67, 6, line, (color) { 248, 200, 88, 255 });
    spawn_swarm_text(world, e, 0, -80, 5, kind->about, swarm_faded);
}

static void light_swarm_cards(ecs* world, entity body, entity id, byte picked) {
    zox_each_child(world, body, id, card) {
        const byte on = zox_getv(card, ChildIndex) == picked;
        color_swarm_element(world, card, on ? swarm_picked_fill : swarm_card_fill, on ? swarm_picked_edge : swarm_card_edge);
        texture_recolor(world, card);
    }
}

static void button_event_class_pick(ecs* world, ClickEventData event) {
    const entity body = zox_get_parent(world, event.clicked), said = zox_get_child_by_id(world, body, zox_id(SwarmPicked));
    set_swarm_byte(world, zox_id(SettingSwarmClass), zox_getv(event.clicked, ChildIndex));
    light_swarm_cards(world, body, zox_id(SwarmClassCard), zox_getv(event.clicked, ChildIndex));
    if (zox_valid(said)) {
        zox_delete(said);
    }
    spawn_swarm_picked(world, body);
    const entity canvas = zox_get_link(world, event.clicker, CanvasLink);
    zox_setv(canvas, WindowToTop, zox_get_child_by_id(world, canvas, zox_id(MenuRun)));      // what's new in it is on its layers
}

static void button_event_level_pick(ecs* world, ClickEventData event) {
    set_swarm_byte(world, zox_id(SettingSwarmLevel), zox_getv(event.clicked, ChildIndex));
    light_swarm_cards(world, zox_get_parent(world, event.clicked), zox_id(SwarmLevelCard), zox_getv(event.clicked, ChildIndex));
}

static void button_event_run_back(ecs* world, ClickEventData event) {
    close_swarm_menu(world, event.clicker, zox_id(MenuRun));
    spawn_main_menu(world, event.clicker, game_name);
}

static void button_event_run_start(ecs* world, ClickEventData event) {
    const entity game = zox_get_parent(world, event.clicker);
    if (!zox_valid(game)) {
        return;
    }
    close_swarm_menu(world, event.clicker, zox_id(MenuRun));
    spawn_realm(world, game, seed_zwarm_level(get_unique_time_seed(), get_swarm_pick(world, zox_id(SettingSwarmLevel), zwarm_levels_count)));
    delay_event(world, &delay_enter_new_realm, event.clicker, 0.01);
}

static void button_event_menu_run(ecs* world, ClickEventData event) {
    const entity canvas = zox_get_link(world, event.clicker, CanvasLink);
    if (!zox_valid(canvas)) {
        return;
    }
    main_menu_leave(world, event);
    const entity body = spawn_swarm_screen(world, canvas, zox_id(MenuRun), "menu_run", "New Run", &button_event_run_back).z;
    char name[32];
    spawn_swarm_picked(world, body);
    spawn_swarm_text(world, body, 72, 104, 8, "Class", swarm_faded);
    for (int i = 0; i < swarm_classes_count; i++) {
        const entity e = spawn_swarm_button(world, body, swarm_cards_left + i % swarm_cards_across * (swarm_card_size + 6), 64 - i / swarm_cards_across * (swarm_card_size + 6),
            int2_single(swarm_card_size), "", swarm_card_fill, &button_event_class_pick);
        zox_add(e, SwarmClassCard);
        zox_setv(e, ChildIndex, i);
        spawn_swarm_portrait(world, e, 0, 7, 40, swarm_classes[i].name, 0);
        spawn_swarm_text(world, e, 0, -22, 5, name_text(swarm_classes[i].name, name, sizeof(name)), swarm_paper);
    }
    spawn_swarm_text(world, body, 72, 20, 8, "Level", swarm_faded);
    for (int i = 0; i < zwarm_levels_count; i++) {
        const entity e = spawn_swarm_button(world, body, 72, -4 - i * 32, (int2) { 252, 28 }, "", swarm_card_fill, &button_event_level_pick);
        zox_add(e, SwarmLevelCard);
        zox_setv(e, ChildIndex, i);
        spawn_swarm_text(world, e, 0, 6, 8, name_text(zwarm_levels[i].name, name, sizeof(name)), swarm_paper);
        spawn_swarm_text(world, e, 0, -7, 5, zwarm_levels[i].about, swarm_faded);
    }
    zox_add(spawn_swarm_button(world, body, 114, -92, (int2) { 168, 30 }, "Start", (color) { 44, 112, 60, 255 }, &button_event_run_start), NavigationStart);
    spawn_swarm_button(world, body, -16, -92, (int2) { 76, 30 }, "Back", swarm_card_fill, &button_event_run_back);
    // lit once they're its body's
    light_swarm_cards(world, body, zox_id(SwarmClassCard), get_swarm_pick(world, zox_id(SettingSwarmClass), swarm_classes_count));
    light_swarm_cards(world, body, zox_id(SwarmLevelCard), get_swarm_pick(world, zox_id(SettingSwarmLevel), zwarm_levels_count));
}
