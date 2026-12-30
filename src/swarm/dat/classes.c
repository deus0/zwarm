// who a player is: its picture (res/graphs/textures/<name>.graph) and the skill it starts with. Picked as a run starts
typedef struct {
    const char* name;
    const char* skill;
    const char* about;
    float health;
    float armor;        // off each hit it takes
} swarm_class;

static const swarm_class swarm_classes[] = {
    { "mage", "fireball", "throws fire at the nearest", 80, 0 },
    { "warrior", "slash", "cuts all before it", 140, 2 },
    { "summoner", "wolves", "wolves fight beside it", 90, 0 },
    { "necromancer", "dark arrow", "raises who it kills", 75, 0 }
};
#define swarm_classes_count ((int) (sizeof(swarm_classes) / sizeof(*swarm_classes)))
