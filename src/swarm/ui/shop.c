// the main menu's shop: coins for a skill slot more, up to swarm_slots_most
static void button_event_shop_buy(ecs* world, ClickEventData event);
static void button_event_shop_back(ecs* world, ClickEventData event);

static void spawn_menu_shop(ecs* world, entity player) {
    const entity canvas = zox_get_link(world, player, CanvasLink);
    if (!zox_valid(canvas)) {
        return;
    }
    const int coins = get_bank_coins(world), slots = get_swarm_slots(world);
    const int price = slots < swarm_slots_most ? swarm_slot_prices[slots] : 0;
    char header[32], line[48];
    snprintf(header, sizeof(header), "Shop: %i coins", coins);
    if (price) {
        snprintf(line, sizeof(line), "Skill slot %i: %i coins", slots + 1, price);
    } else {
        snprintf(line, sizeof(line), "All %i skill slots", slots);
    }
    SpawnListElement elements[] = {
        { .text = line, .tooltip = !price ? "You have them all" : coins < price ? "Not enough coins" : "Room for one more skill",
            .disabled = !price || coins < price, .on_click = { &button_event_shop_buy } },
        { .text = "Back", .on_click = { &button_event_shop_back } }
    };
    spawn_menu_swarm_list(world, canvas, zox_id(MenuShop), "menu_shop", header, elements, 2, &button_event_shop_back, NULL);
}

static void close_swarm_menu(ecs* world, entity player, entity id) {
    const entity canvas = zox_get_link(world, player, CanvasLink);
    const entity menu = zox_valid(canvas) ? zox_get_child_by_id(world, canvas, id) : 0;
    if (zox_valid(menu)) {
        close_ui_related_tooltip(world, menu);
        zox_delete(menu);
    }
}

static void button_event_shop_buy(ecs* world, ClickEventData event) {
    const int coins = get_bank_coins(world), slots = get_swarm_slots(world);
    if (slots >= swarm_slots_most || coins < swarm_slot_prices[slots]) {
        return;
    }
    set_bank_coins(world, coins - swarm_slot_prices[slots]);
    set_swarm_slots(world, slots + 1);
    close_swarm_menu(world, event.clicker, zox_id(MenuShop));
    delay_event(world, &spawn_menu_shop, event.clicker, 0.01);     // as it's now
}

static void button_event_shop_back(ecs* world, ClickEventData event) {
    close_swarm_menu(world, event.clicker, zox_id(MenuShop));
    spawn_main_menu(world, event.clicker, game_name);
}

static void button_event_menu_shop(ecs* world, ClickEventData event) {
    main_menu_leave(world, event);
    spawn_menu_shop(world, event.clicker);
}
