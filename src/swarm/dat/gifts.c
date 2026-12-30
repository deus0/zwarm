// what a level gives a pick of (ui/level.c), each its realm's (eve/stats.c)
#define swarm_choices_most 3        // offered at once
#define swarm_gifts_most 32         // a realm's, at most
#define swarm_slots_most 4          // skills a player has room for, at most
#define swarm_raise 1.25f           // of a skill's damage, picked again
#define swarm_heart_health 25       // a point of vitality's
#define swarm_aim_range 6.0f        // tiles, how near an enemy is to be shot at

// a gift's rarity (rarity_level): its name, how often it's offered against the others, its colour in a theme without one
static const struct { const char* name; byte weight; color fill; } swarm_rarities[5] = {
    { "Common", 12, { 176, 184, 196, 255 } },
    { "Uncommon", 7, { 92, 196, 104, 255 } },
    { "Rare", 4, { 84, 140, 240, 255 } },
    { "Epic", 2, { 176, 96, 232, 255 } },
    { "Legendary", 1, { 248, 168, 56, 255 } }
};

#define swarm_carries 8             // items shown along the bottom

// a skill slot's price in coins, the first is had
static const int swarm_slot_prices[swarm_slots_most] = { 0, 25, 100, 250 };

// a pal, its name its picture's: the first are skills' (swarm_skill's pal), the others are items, each one of it one more out
typedef struct {
    const char* name;
    float size;             // tiles
    float speed;            // of a player's walk
    float health;
    float least, most;      // its bite's damage, its owner's power more
    const char* about;
    byte rarity;
} swarm_pal;

static const swarm_pal swarm_pals[] = {
    { "wolf", 1.5f, 0.85f, 45, 9, 14, "", 0 },
    { "skeleton", 1.4f, 0.75f, 30, 6, 10, "", 0 },
    { "cat", 1.2f, 1.1f, 25, 5, 8, "a quick pal", 1 },
    { "bear", 2.2f, 0.6f, 150, 18, 26, "a big strong pal", 3 }
};
#define swarm_pals_count ((int) (sizeof(swarm_pals) / sizeof(*swarm_pals)))
#define swarm_pals_skills 2          // of them, not items
#define swarm_raised 20             // seconds, how long the undead are up
#define swarm_pal_every 4           // seconds, one that's lost is back by then
#define swarm_pal_lost 14.0f        // tiles from its owner, further it's let go and another comes
#define swarm_pal_grows 0.04f       // larger a level, to swarm_pal_grown
#define swarm_pal_grown 1.4f

// a skill, its icon its name's (res/graphs/textures/<name>.graph, an _ for a space), is used by itself (sys/fire.c), a class starts with one (dat/classes.c)
//  - it shoots at the nearest, cuts all before who has it (all round it, with a whole arc), strikes some round it from above, keeps pals out by it, or shoots and has
//    who falls to its user up again as a pal
typedef enum { swarm_shoots, swarm_cuts, swarm_strikes, swarm_summons, swarm_raises } swarm_skill_kind;

typedef struct {
    const char* name;
    color tint;
    float least, most;      // its damage
    float range;            // tiles, it's as fast as it's far
    double every;           // seconds
    float size;             // of its shot, tiles
    float arc;              // degrees, a cut's
    byte rarity;
    byte kind;
    byte count;             // bolts at once, or pals out: one more each time it's picked again
    const char* more;       // said then
    const char* counted;    // what there are count of
    byte pal;               // which of swarm_pals
    float2 slows;           // who it hits to x of their speed, y seconds
    const char* about;      // said of a new one
} swarm_skill;

static const swarm_skill swarm_skills[] = {
    { "fireball", { 255, 132, 36, 255 }, 8, 13, 6, 0.9, 0.5f, 0, 0 },
    { "spark", { 255, 236, 96, 255 }, 3, 5, 5, 0.35, 0.3f, 0, 1 },
    { "frost ball", { 120, 216, 255, 255 }, 15, 22, 5, 1.8, 0.8f, 0, 2 },
    { "star", { 206, 132, 255, 255 }, 6, 9, 9, 0.9, 0.35f, 0, 3 },
    { "slash", { 226, 236, 255, 255 }, 9, 14, 2.3f, 1.1, 0, 130, 0, swarm_cuts, 0, 0 },
    { "lightning strike", { 190, 220, 255, 255 }, 14, 22, 6, 1.6, 0, 0, 2, swarm_strikes, 2, "one more bolt", "Bolts" },
    { "wolves", { 170, 176, 196, 255 }, 0, 0, 1, swarm_pal_every, 0, 0, 3, swarm_summons, 2, "one more wolf", "Wolves", 0 },
    { "dark arrow", { 150, 240, 130, 255 }, 7, 11, 6, 0.8, 0.45f, 0, 2, swarm_raises, 4, "one more undead", "Undead", 1 },
    { "frost nova", { 150, 220, 255, 255 }, 7, 11, 3.2f, 2.5, 0, 360, 1, swarm_cuts, .slows = { 0.45f, 2 }, .about = "hits all round you, slows" }
};
#define swarm_skills_count ((int) (sizeof(swarm_skills) / sizeof(*swarm_skills)))

// an item adds to its carrier's stat of a name, its icon its picture's (res/graphs/textures/<name>.graph)
typedef struct {
    const char* name;
    const char* stat;
    float amount;
    const char* about;
    byte rarity;
} swarm_item;

static const swarm_item swarm_items[] = {
    { "heart", "vitality", 1, "25 more health", 0 },
    { "amulet", "power", 2, "2 more damage", 1 },
    { "herb", "healing", 0.5f, "heals you slowly", 1 },
    { "ruby", "vitality", 3, "75 more health", 2 },
    { "crown", "power", 8, "8 more damage", 4 }
};
#define swarm_items_count ((int) (sizeof(swarm_items) / sizeof(*swarm_items)))
