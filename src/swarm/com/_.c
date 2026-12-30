zox_tag(Swarm);             // a realm's swarm: when its next wave is (TimerTime, TimerRate), how many there were (Count), how long it's been
                            //  played (ClockTime, it stands while no one plays), its enemies its children
zox_tag(SwarmOver);         // its run is: its end screen is up instead of the pause menu
zox_tag(SwarmTimer);        // the time left, on a player's canvas
zox_tag(SwarmHurt);         // the red round a player's view, seen a moment as it's hit
zox_tag(SwarmEnemy);
zox_tag(SwarmBoss);         // an enemy that leaves more
zox_tag(SwarmItems);        // the items carried, on a player's canvas
zox_tag(MenuShop);
zox_tag(MenuRun);            // who the next run is played as and where
zox_tag(MenuAchievements);
zox_tag(SwarmClassCard);     // a pick of it (its ChildIndex)
zox_tag(SwarmLevelCard);
zox_tag(SwarmGiftCard);      // a gift to pick, at a level gained
zox_tag(SwarmPicked);        // what it says of who's picked
zox_tag(SettingSwarmCoins); // kept between runs, in the settings file: the coins banked, and the skills a player has room for
zox_tag(SettingSwarmSlots);
zox_tag(SettingSwarmClass); // the class and the level the next run is played as and on
zox_tag(SettingSwarmLevel);
zox_tag(SettingSwarmKills); // the most in a run
zox_tag(SettingSwarmSeconds);
zox_tag(SettingSwarmBestLevel);
zoxc_byte(SwarmClass);      // a player's character's (dat/classes.c), its run's
zox_tag(SwarmGift);         // a realm's skill or item a level can give
zox_tag(StatChoice);        // a player's character's stat: gifts it has yet to pick, one a level
zox_tag(StatFound);         // and chests opened with their item yet to pick
zox_tag(StatChests);        // and which chests it opened, a bit each
zoxc_byte(SwarmChest);      // a chest on the ground, which of its realm's
zox_tag(SwarmChestMarker);  // its kind of marker, on a map
zox_tag(SwarmChestLabel);   // what the chest a player's by costs, on its canvas
zox_tag(ActionOpen);        // an input action: opens it
zox_tag(StatTime);          // and the seconds it's played this run, as of its last wave: its waves go on from there
zox_tag(StatKills);         // a player's character's stat: how many it killed
zox_tag(SwarmPunch);        // a realm's skill its enemies have (sys/fire.c)

static void zox_components_swarm(ecs* world) {
    zoxd_tag(Swarm);
    zoxd_tag(SwarmOver);
    zoxd_tag(SwarmTimer);
    zoxd_tag(SwarmHurt);
    zoxd_tag(SwarmEnemy);
    zoxd_tag(SwarmBoss);
    zoxd_tag(SwarmItems);
    zoxd_tag(MenuShop);
    zoxd_tag(MenuRun);
    zoxd_tag(MenuAchievements);
    zoxd_tag(SwarmClassCard);
    zoxd_tag(SwarmLevelCard);
    zoxd_tag(SwarmGiftCard);
    zoxd_tag(SwarmPicked);
    zoxd_tag(SettingSwarmLevel);
    zoxd_tag(SettingSwarmKills);
    zoxd_tag(SettingSwarmSeconds);
    zoxd_tag(SettingSwarmBestLevel);
    zoxd_tag(SettingSwarmCoins);
    zoxd_tag(SettingSwarmSlots);
    zoxd_tag(SettingSwarmClass);
    zoxd_byte(SwarmClass);
    zox_add(zox_id(SwarmClass), Saved);
    zoxd_tag(SwarmGift);
    zoxd_tag(StatChoice);
    zoxd_tag(StatFound);
    zoxd_tag(StatChests);
    zoxd_byte(SwarmChest);
    zoxd_tag(SwarmChestMarker);
    zoxd_tag(SwarmChestLabel);
    zoxd_tag(ActionOpen);
    zoxd_tag(StatTime);
    zoxd_tag(StatKills);
    // a skill picked again hits harder: kept in its run's save
    zox_add(zox_id(SkillDamage), Saved);
    zox_add(zox_id(SkillDamageMax), Saved);
    zoxd_tag(SwarmPunch);
    zox_add(zox_id(SkillCount), Saved);
}
