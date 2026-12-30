// a character's own of a realm's skill, 0 without it
static entity find_swarm_skill(ecs* world, entity character, entity skill) {
    zox_each_child(world, character, zox_id(Skill), e) {
        if (zox_get_prefab(world, e) == skill) {
            return e;
        }
    }
    return 0;
}

// the stat of what a character has to pick for first: a chest's item, or a level's gift. 0 nothing
static entity get_swarm_choice(ecs* world, entity character) {
    const entity ids[] = { zox_id(StatFound), zox_id(StatChoice) };
    for (int i = 0; i < 2 && zox_valid(character); i++) {
        const entity stat = zox_get_child_by_id(world, character, ids[i]);
        if (zox_valid(stat) && zox_getv(stat, StatValue) >= 1) {
            return stat;
        }
    }
    return 0;
}

// the first player's character with a gift to pick, 0 none
static entity get_swarm_chooser(ecs* world) {
    for (int i = 0; i < players_playing; i++) {
        const entity character = zox_valid(zox_players[i]) ? zox_get_link(world, zox_players[i], CharacterLink) : 0;
        if (get_swarm_choice(world, character)) {
            return character;
        }
    }
    return 0;
}

// what a character can pick from, returns how many: the same each time it's asked till it picks (by its level)
//  - the rarer the less often (swarm_rarities)
//  - a skill it doesn't have only with room for one more, out of a chest items alone
static int get_swarm_choices(ecs* world, entity character, entity choices[swarm_choices_most]) {
    const entity realm = zox_get_link(world, local_game, RealmLink);
    entity gifts[swarm_gifts_most];
    int count = 0, picked = 0;
    const entity choice = get_swarm_choice(world, character);
    const byte chest = choice && zox_has(choice, StatFound);
    const byte room = zox_get_children_count_by_id(world, character, zox_id(Skill)) < get_swarm_slots(world);
    zox_each_child(world, realm, zox_id(SwarmGift), gift) {
        if (count < swarm_gifts_most && !(chest && zox_has(gift, Skill)) && (room || !zox_has(gift, Skill) || find_swarm_skill(world, character, gift))) {
            gifts[count++] = gift;
        }
    }
    const int level = zox_getv(zox_get_child_by_id(world, character, zox_id(StatSoul)), StatValue);
    const int left = zox_getv(zox_get_child_by_id(world, character, zox_id(StatChoice)), StatValue);
    while (picked < swarm_choices_most && count) {
        int weights = 0, i = 0;
        for (int j = 0; j < count; j++) {
            weights += swarm_rarities[rarity_level(world, gifts[j])].weight;
        }
        int roll = (chest ? (uint) seed_of(zox_getv(realm, Seed), "found", get_swarm_opened(world, character) * 4 + picked) :
            (uint) seed_of(zox_getv(realm, Seed), "gift", level * 64 + left * 8 + picked)) % weights;
        while (roll >= swarm_rarities[rarity_level(world, gifts[i])].weight) {
            roll -= swarm_rarities[rarity_level(world, gifts[i++])].weight;
        }
        choices[picked++] = gifts[i];
        gifts[i] = gifts[--count];
    }
    return picked;
}

// a gift picked: an item's stats are its carrier's, a skill it has hits harder, or does one more at once
static void give_swarm_gift(ecs* world, entity character, entity gift) {
    if (!zox_has(gift, Skill)) {
        give_item(world, character, gift, 1);
        add_source_stats(world, character, gift, 1);
        return;
    }
    const entity skill = find_swarm_skill(world, character, gift);
    if (!skill) {
        spawn_user_skill(world, character, gift);
        return;
    }
    if (zox_has(skill, SkillCount)) {
        zox_setv(skill, SkillCount, int_min(255, zox_getv(skill, SkillCount) + 1));
        zox_add(skill, DataDirty);      // its save
        return;
    }
    zox_setv(skill, SkillDamage, zox_getv(skill, SkillDamage) * swarm_raise);
    zox_setv(skill, SkillDamageMax, zox_getv(skill, SkillDamageMax) * swarm_raise);
}
