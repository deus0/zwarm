// one of the gifts clicked: it's the character's, the game goes on (a level more to pick for stops it again)
static void button_event_swarm_gift(ecs* world, ClickEventData event) {
    const entity character = get_swarm_chooser(world);
    entity choices[swarm_choices_most];
    const int count = character ? get_swarm_choices(world, character, choices) : 0;
    const int i = zox_has(event.clicked, ChildIndex) ? zox_getv(event.clicked, ChildIndex) : 0;
    if (i < count) {
        const entity left = get_swarm_choice(world, character);
        zox_getm(left, StatValue)->value--;
        zox_add(left, DataDirty);       // its save
        give_swarm_gift(world, character, choices[i]);
    }
    button_event_return_to_game(world, event);
}

// which of a list a gift is, by its name, -1 none of them
#define find_swarm_kind(world, gift, kinds, count) ({ \
    int found = -1; \
    for (int k = 0; k < (count) && found < 0; k++) { \
        found = name_is(zox_get(gift, ZoxName)->value, (kinds)[k].name) ? k : -1; \
    } \
    found; \
})

static float swarm_stat_value(ecs* world, entity character, const char* name) {
    const entity stat = child_named(world, character, zox_id(Stat), name);
    return zox_valid(stat) ? zox_getv(stat, StatValue) : 0;
}

// what a gift does, and what it changes for who picks it: from what to what
static void swarm_gift_text(ecs* world, entity character, entity gift, char* about, char* change, int size) {
    const int skill = find_swarm_kind(world, gift, swarm_skills, swarm_skills_count);
    const int item = find_swarm_kind(world, gift, swarm_items, swarm_items_count);
    about[0] = change[0] = 0;
    if (zox_has(gift, Skill) && skill >= 0) {
        const swarm_skill* kind = &swarm_skills[skill];
        const entity own = find_swarm_skill(world, character, gift);
        snprintf(about, size, "%s", !own ? kind->about ? kind->about : "a new skill" : kind->more ? kind->more : "hits harder");
        if (kind->count && own) {
            const int count = zox_getv(own, SkillCount);
            snprintf(change, size, "%s %i > %i", kind->counted, count, count + 1);
        } else if (kind->count) {
            snprintf(change, size, "%s %i", kind->counted, kind->count);
        } else if (own) {
            const float least = zox_getv(own, SkillDamage), most = zox_getv(own, SkillDamageMax);
            snprintf(change, size, "Damage %.0f-%.0f > %.0f-%.0f", least, most, least * swarm_raise, most * swarm_raise);
        } else {
            snprintf(change, size, "Damage %.0f-%.0f", kind->least, kind->most);
        }
    } else if (item >= 0) {
        const swarm_item* kind = &swarm_items[item];
        const byte vital = !strcmp(kind->stat, "vitality");      // a point of it is worth more health
        const entity health = zox_get_child_by_id(world, character, zox_id(StatHealth));
        const float now = vital ? zox_getv(health, StatValueMax) : swarm_stat_value(world, character, kind->stat);
        char name[32];
        snprintf(about, size, "%s", kind->about);
        snprintf(change, size, "%s %g > %g", name_text(vital ? "health" : kind->stat, name, sizeof(name)), now, now + kind->amount * (vital ? swarm_heart_health : 1));
    } else if (zox_has(gift, ItemPal2)) {
        const swarm_pal* kind = &swarm_pals[zox_getv(gift, ByteValue)];
        snprintf(about, size, "%s", kind->about);
        snprintf(change, size, "Bite %.0f-%.0f  Health %.0f", kind->least, kind->most, kind->health);
    }
}

#define swarm_gift_wide 132
#define swarm_gift_tall 184
#define swarm_gift_apart 14
#define swarm_gift_delay 0.1        // seconds between one card's slide and the next's

// a gift's card in its rarity's colour (its realm's theme's), slid up from under the screen
static entity spawn_swarm_gift_card(ecs* world, entity body, entity character, entity gift, int i, int count) {
    const byte rarity = rarity_level(world, gift);
    const color edge = rarity_color(world, zox_get_link(world, local_game, RealmLink), rarity, swarm_rarities[rarity].fill);
    const color fill = { 24 + edge.r / 6, 20 + edge.g / 6, 36 + edge.b / 6, 255 }, dark = { fill.r / 2, fill.g / 2, fill.b / 2, 255 };
    char name[32], about[64], change[64];
    const entity e = spawn_swarm_button(world, body, (2 * i - count + 1) * (swarm_gift_wide + swarm_gift_apart) / 2, -12, (int2) { swarm_gift_wide, swarm_gift_tall }, "", fill,
        &button_event_swarm_gift);
    zox_add(e, SwarmGiftCard);
    zox_setv(e, ChildIndex, i);
    color_swarm_element(world, e, fill, edge);
    swarm_gift_text(world, character, gift, about, change, sizeof(about));
    spawn_swarm_text(world, e, 0, 80, 6, swarm_rarities[rarity].name, edge);
    spawn_swarm_image(world, spawn_swarm_panel(world, e, 0, 26, int2_single(88), dark, edge), 0, 0, 72, zox_get_link(world, gift, TextureLink));
    spawn_swarm_text(world, e, 0, -32, 8, name_text(zox_get(gift, ZoxName)->value, name, sizeof(name)), swarm_paper);
    spawn_swarm_text(world, e, 0, -50, 6, about, swarm_faded);
    spawn_swarm_text(world, e, 0, -72, 6, change, (color) { 248, 200, 88, 255 });
    ui_slide_in(world, e, -swarm_screen.y * swarm_scale(world), i * swarm_gift_delay);
    return e;
}

// a level gained, or a chest opened: a pick of gifts, a card each, the game still seen behind them
static entity spawn_menu_swarm_level(ecs* world, entity canvas, entity character) {
    entity choices[swarm_choices_most];
    const int count = get_swarm_choices(world, character, choices);
    char header[32];
    const entity left = get_swarm_choice(world, character);
    if (left && zox_has(left, StatFound)) {
        snprintf(header, sizeof(header), "Chest");
    } else {
        snprintf(header, sizeof(header), "Level %i", (int) zox_getv(zox_get_child_by_id(world, character, zox_id(StatSoul)), StatValue));
    }
    const entity3 e = spawn_swarm_screen(world, canvas, zox_id(MenuPaused), "menu_swarm_level", header, &button_event_return_to_game);
    zox_setv(e.z, FillColor, ((color) { 16, 12, 24, 150 }));
    spawn_swarm_text(world, e.z, 0, 102, 12, "Pick one", swarm_paper);
    for (int i = 0; i < count; i++) {
        const entity card = spawn_swarm_gift_card(world, e.z, character, choices[i], i, count);
        if (i == count / 2) {
            zox_add(card, NavigationStart);
        }
    }
    return e.x;
}
