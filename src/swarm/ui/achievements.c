// the main menu's achievements, those done lit
static void button_event_achievements_back(ecs* world, ClickEventData event) {
    close_swarm_menu(world, event.clicker, zox_id(MenuAchievements));
    spawn_main_menu(world, event.clicker, game_name);
}

static void button_event_menu_achievements(ecs* world, ClickEventData event) {
    const entity canvas = zox_get_link(world, event.clicker, CanvasLink);
    if (!zox_valid(canvas)) {
        return;
    }
    main_menu_leave(world, event);
    char header[32], lines[swarm_achievements_count][64];
    SpawnListElement elements[swarm_achievements_count + 1];
    entity rows[swarm_achievements_count + 1] = { 0 };
    int done = 0;
    for (int i = 0; i < swarm_achievements_count; i++) {
        done += has_swarm_achievement(world, i);
        snprintf(lines[i], sizeof(lines[i]), "%s: %s", swarm_achievements[i].name, swarm_achievements[i].about);
        elements[i] = (SpawnListElement) { .type = list_element_type_label, .text = lines[i] };
    }
    elements[swarm_achievements_count] = (SpawnListElement) { .text = "Back", .on_click = { &button_event_achievements_back } };
    snprintf(header, sizeof(header), "Achievements %i of %i", done, swarm_achievements_count);
    spawn_menu_swarm_list(world, canvas, zox_id(MenuAchievements), "menu_achievements", header, elements, swarm_achievements_count + 1,
        &button_event_achievements_back, rows);
    for (int i = 0; i < swarm_achievements_count; i++) {
        if (has_swarm_achievement(world, i)) {
            color_swarm_element(world, rows[i], (color) { 96, 72, 20, 240 }, (color) { 248, 200, 88, 255 });
        }
    }
}
