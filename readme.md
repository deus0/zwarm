# ZWARM

**A 2D game seen from above: one hero, a wide land, and soon the swarm.**

![Language: C](https://img.shields.io/badge/Language-C-555555?style=flat-square&logo=c&logoColor=white)
[![Engine: Zoxel](https://img.shields.io/badge/Engine-Zoxel-7B2CBF?style=flat-square)](https://github.com/deus0/zoxel)
[![ECS: Flecs](https://img.shields.io/badge/ECS-Flecs-168AAD?style=flat-square)](https://github.com/SanderMertens/flecs)
[![License: GPL](https://img.shields.io/badge/License-GPL-6A994E?style=flat-square)](license)
[![Build](https://img.shields.io/github/actions/workflow/status/deus0/zwarm/build.yml?branch=master&style=flat-square&label=build&logo=github)](https://github.com/deus0/zwarm/actions/workflows/build.yml)

[**Download**](#download) · [Play](#play) · [Build](#build-from-source) · [Layout](#layout)

![The hero on a wide green land, sand and soil about](img/land.png)

Zwarm is young. There is a new land for every seed to walk, with water and rock in the way. The swarm is still to come.

## Download

The newest build of each platform is on the [releases](https://github.com/deus0/zwarm/releases) page: Linux, Windows, Android and web.

## Play

| Key | Does |
| :--- | :--- |
| W, A, S, D | walk |
| Shift | run |

## Build from Source

```bash
git clone https://github.com/deus0/zwarm
cd zwarm
make run
```

- Linux needs git, make, gcc, cmake and what `bash zox/bsh/deps.sh` lists (apt's names); on Windows use git bash
- The first run gets the engine, its [submodule](https://git-scm.com/docs/git-submodule), and what that builds with

| Command | Does |
| :--- | :--- |
| `make run` | builds it and starts it |
| `make dev` | builds it for debugging |
| `make test` | runs its tests |
| `make package` | makes a zip in `zox/zip/` |

## Layout

| Folder | Holds |
| :--- | :--- |
| `src/` | zwarm: its tiles, its land, its tests, its icons |
| `zox/` | the engine, at the commit zwarm was tested with |

Its code is small, a good one to start your own from: [how to make a game](https://github.com/deus0/zoxel/blob/master/doc/howto/game.md).

## License

Free and open source under the GPL, as the engine is ([license](license)).
