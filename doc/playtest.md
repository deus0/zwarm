# Playtest

Notes from playing zwarm, newest first. How to play one from a shell: zox's `doc/howto/playtest.md`.

## 2026-12-30, by its senses

The same necromancer, slot and frost nova. Steered by what its character sees and hears (the control pipe's `sees`), not by screenshots.

| Lasted | Kills | Level | Coins |
|---|---|---|---|
| 1:49 | 165 | 8 | 38 |

- The best run so far. It took a Dark Arrow first, then a ruby whenever one came.
- The first level up came at 0:23.
- It sees 16 tiles in a cone ahead and hears steps within 8, so what comes from behind is a sound with no name.

## 2026-12-30, with frost nova

A necromancer given a second skill slot and frost nova from the terminal: `/set swarm-slots 2`, `/give skill me frost_nova`.

| Lasted | Kills | Level | Coins | Chests |
|---|---|---|---|---|
| 1:23 | 102 | 6 | 95 | 2 |

- **Two chests**, at about 0:54 and 1:17: a cat, then a heart. 95 coins were left, a gold one found by 1:12.
- Frost nova goes off with nobody in its ring too.
- The script had two faults: it took the middle card each time, passing two rubies, and it stopped after two picks in a row, so the
  end was played stood still.

## 2026-12-30, with a minimap

The same necromancer, script and Meadow, another random map. Chests from 30 coins, silver and gold about twice as often, no score.

| Lasted | Kills | Level | Coins | Chests |
|---|---|---|---|---|
| 1:05 | 61 | 4 | 11 | 1 |

- **A first chest at about 0:55**, for 30 coins: a heart, a herb or a cat. Two silver coins paid for most of it.
- **It died with 100 health.** It takes the middle card whatever it is: two herbs, a heart and one more undead, and passed two rubies.
  The run before it had a ruby, 150 health, and got to 1:30.
- The script doesn't read the minimap. Its arrow was a quarter turn off, its chests too large and faint: fixed after.
- Tests were running beside it, so it may have played slower than usual.

## 2026-12-30, with chests

The same necromancer, script and Meadow as the run before it, now with chests, red hits, and ghouls that start with one a wave.
The script goes to chests it sees and presses E when the price is white. Another random map, so one run each only hints.

| | Lasted | Kills | Level | Coins | Score | Chests |
|---|---|---|---|---|---|---|
| Before | 1:13 | 76 | 6 | 119 | 3808 | - |
| After | 1:30 | 117 | 7 | 36 | 2160 | 0 |

- **No chest opened.** Two were in view at the start and two more by 0:11, with no coins to pay. The tenth coin came at about 0:50, with
  no chest in view, and none was seen after.
- **The better run scored lower.** A coin is 25 points and a kill 10, so the first run's one gold coin (100 coins) was worth 250
  kills. Coins spent on chests would lower the score too.
- Ghouls still ended it, but slowly: half health at about 1:17, over at 1:30. The hits were easy to see.

Ideas: an arrow at the screen's edge to the nearest chest once it can be paid for; a first chest at 5 coins; the score from kills and
time alone.

## 2026-12-30

Fullscreen 2560x1440, no saves, Meadow. Played through the control pipe with a small script that steers by
screenshots: it goes for shards, keeps off enemies and walks round lakes. It's slower than a person, so read the times as low.

| Class | Lasted | Kills | Level | Coins | How it went |
|---|---|---|---|---|---|
| Summoner | 0:32 | 7 | 1 | 0 | an early script, it got stuck on lakes |
| Mage | 0:18 | 7 | 1 | 0 | the same, pinned against a lake |
| Mage | 0:38 | 10 | 1 | 3 | kept away, cornered at the map's edge |
| Warrior | 0:48 | 5 | 1 | 0 | kept away, then stood still for the last 10 seconds |
| Mage | 0:42 | 18 | 2 | 2 | went for shards, took a cat |
| Warrior | 0:26 | 0 | 1 | 0 | charged in |
| Summoner | 1:04 | 31 | 3 | 7 | took an amulet and a heart, the best run of these |
| Necromancer | 1:13 | 76 | 6 | 119 | with the level up cards, the best so far. Ghouls ended it |

The necromancer's script also knew its own skeletons from enemies. It always took the middle card.

Not seen: the boss (wave 30, 1:30), lightning strike, bears, the Pit, the shop.

### What's good

- the necromancer snowballs: 4 skeletons up by 0:18, and they hold enemies off it
- wolves are fun to watch, and they do the work while you run
- New Run looks great fullscreen
- the level up's rarity colours read at a glance
- the end screen says what happened, with the items

### What's wrong

1. **Slash misses what's chasing you.** It cuts the way the warrior faces, and they face where they walk. Running
   away or stuck at an edge, they cut at nothing: 0 kills in 26 seconds.
2. **The start is too hard for one skill.** A slime has 12 health, a fireball does 8 to 13, so most take two. That's
   about 2 slimes every 3 seconds, and the first waves are already 2 every 3 seconds. Any miss and they pile up.
3. **Bats end runs.** They come at about 0:24, faster than slimes and over water. Most runs ended 0:26 to 0:48, at
   level 1.
4. **The first level up is late.** Only two runs of seven got one, at about 0:35 and 0:40.
5. **Edges and lakes are traps.** The map's edge is a flat dark nothing, and it comes up in about 25 seconds of walking.
6. **Being hit is easy to miss.** Health goes from most to none in a few seconds. The only sign is the bar and small
   yellow numbers, the same yellow as the damage you do.
7. **Wolves wander off.** They chase to the screen's edge while something bites the summoner.

8. **Ghouls hit like a wall.** They come at about 1:00. The necromancer went from full health to a fifth in about 7 seconds, with 175 health.

Smaller:

- New Run doesn't show which class or level is picked till one is clicked
- the class's colours on New Run aren't the run's (a pink mage came out purple)
- the start screen says "Cube is End", another game's text
- 8 empty item slots take up much of the bottom from the start
- the end screen has no Play Again, it's back through two menus
- coins sit in the item bar as an item

### Ideas

Biggest first:

1. Slash stays as it is, cutting the way they face (as in Megabonk): the trick is to get a second skill fast that pairs with it. For that a run needs room for two skills, it starts with one slot.
2. Slimes at 8 health for the first waves, so a fireball or slash always kills one.
3. First level up by about 0:15: a cheaper first level, or shards drawn in from further than 1.5 tiles.
4. Bats from wave 12 (about 0:35), one or two at first.
5. Hits you take: red numbers, a red flash at the screen's edge, a short moment you can't be hit again.
6. Pals go for what's closest to their owner first, and stay nearer.
7. A Play Again button.
8. The map's edge as trees or cliffs, or no edge in the Meadow.

After those: tomes, then skill upgrades (count, bounce, damage) from the design.
