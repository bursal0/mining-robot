# Mining Robot

**An autonomous mining-robot simulator in C with pluggable decision policies,
pathfinding and an optional SDL2 view.**

A robot starts at a base inside a 2D mine full of hazards and ore. Each turn a
*policy* (a function pointer) looks at the map and picks the next move; the
controller applies it, collects ore and spends energy until the mine is empty,
energy runs out or the step limit is hit.

## Policies

| Policy | Strategy |
|---|---|
| `greedy` | **BFS shortest path** to the nearest *reachable* ore — never oscillates around obstacles or chases walled-off ore |
| `cautious` | **Risk-aware Dijkstra**: entering a cell costs `1 + 4 × neighbouring hazards`, so the robot takes longer but safer routes |
| `explorer` | Prefers unexplored cells, hazard count as tie-breaker |
| `random` | Random safe neighbour |

Results on the bundled `maps/mine1.txt` (11 ore, 200 energy):

| Policy | Steps | Ore collected |
|---|---|---|
| greedy | 52 | 11 / 11 |
| cautious | 62 | 11 / 11 |
| explorer | 100 | 11 / 11 |

## Features

- Map loading with validation (single base, safe base cell, no stray data)
  and seeded random map generation
- Minesweeper-style hazard sensor and flood-fill reveal
- Policy table of names → function pointers
- Strict CLI argument parsing (`strtol` with range checks instead of `atoi`)
- Shared model/controller for CLI and SDL2 GUI; the GUI keeps the final state
  on screen until you close it

## Build & run

```sh
make
./minerobot --map maps/mine1.txt --policy greedy
./minerobot --rows 12 --cols 16 --hazard 12 --ore 8 --seed 7 --policy cautious
```

GUI (requires SDL2 and pkg-config):

```sh
make gui
./minerobot_gui --map maps/mine1.txt --policy cautious --gui --delay 120
```

Colours: green robot, red hazard, yellow ore, blue base, light grey explored,
dark grey unexplored.

## Layout

```text
model.c       map, loading, random generation, sensors, flood fill
robot.c       movement rules
policy.c      greedy (BFS), cautious (Dijkstra), explorer, random
controller.c  simulation step / CLI loop
view_cli.c    terminal renderer
view_gui.c    SDL2 renderer
main.c        CLI options
```

## Context

Built for BIL 322 System Programming at Istanbul Medeniyet University on top of
a course-provided skeleton. More detail in [report.md](report.md).
