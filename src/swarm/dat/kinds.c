#define swarm_seconds 600     // the timer's, past it what comes doubles in strength each swarm_doubles seconds till the player falls
#define swarm_doubles 60
#define swarm_grown 3.0f      // what comes as the timer ends is this times as strong as the first
#define swarm_boss_waves 30   // a boss in each wave of so many
#define swarm_boss_size 2     // of its kind's
#define swarm_boss_health 12
#define swarm_boss_xp 10
#define swarm_boss_coins 5
#define swarm_boss_pal 50      // in a hundred, a pal waits where it fell
#define swarm_pal_drop 1.0f     // tiles
#define swarm_every 3.0     // seconds between waves
#define swarm_soon 2.0      // before the first
#define swarm_first 2       // enemies in it, one more for each level a player should have by then (swarm_level)
#define swarm_taken 0.7f    // of the experience that's come, what they're thought to have picked up
#define swarm_most 100      // alive at once
#define swarm_near 7.0f     // tiles from the player they come at, the view's edge and just past it
#define swarm_far 10.0f

// what one leaves
#define swarm_reach_out 1.5f        // tiles from a player's middle it's drawn to it
#define swarm_shard_size 0.6f       // tiles
#define swarm_coin_size 0.6f
#define swarm_coin_chance 25        // in a hundred, one coin

#define swarm_reach 0.25f       // tiles past where they push each other off, a punch's
#define swarm_punch_every 1.0   // seconds
#define swarm_punch_arc 140     // degrees

#define swarm_puffs 12      // bits of dust one comes in

// what comes, its name its picture's (res/graphs/textures/<name>.graph)
typedef struct {
    const char* name;
    float size;     // of its picture, in tiles
    float speed;    // of a player's walk
    float damage;   // its punch's
    float health;
    float xp;       // its shard's
    byte from;      // the first wave it's in
    byte flies;     // over water and rock
    byte builds;    // waves till one more of it can be in one, a single one in its first; 0 any number
} swarm_kind;

static const swarm_kind swarm_kinds[] = {
    { "slime", 1.4f, 0.36f, 5, 12, 1, 1, 0 },
    { "bat", 1.5f, 0.58f, 4, 7, 2, 8, 1 },
    { "ghoul", 1.9f, 0.44f, 10, 30, 4, 20, 0, 4 }
};
#define swarm_kinds_count ((int) (sizeof(swarm_kinds) / sizeof(*swarm_kinds)))
