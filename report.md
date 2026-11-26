# Autonomous Mining Robot Exploration

**Course:** BIL 322 System Programming  
**Name:** Ahmet Yusuf Bursal

## Design

The project uses the instructor's modular C skeleton. `main.c` reads command-line options, loads or generates a map, initializes sensor values and the robot, and selects a policy. `model.c` stores hazards, ore, explored cells, and neighboring hazard counts in separate two-dimensional arrays inside `Map`.

`robot.c` checks and applies movement. `policy.c` chooses a direction without moving the robot. Policies are selected through a table of names and function pointers; `controller_step` calls `p->choose(m, r)`. After a successful movement, the controller marks the destination explored, collects any ore, and decreases energy once. The CLI loop stops when the robot becomes inactive, the step limit is reached, or no ore remains.

The CLI and SDL2 GUI use the same model and controller. The GUI draws 32-pixel cells: green for the robot, red for hazards, yellow for ore, blue for the base, light gray for explored safe cells, and dark gray for unexplored safe cells. The robot is drawn with priority over the underlying cell. The GUI closes when the simulation finishes, when its window is closed, or when Escape is pressed.

## Implemented policies

### Explorer

Explorer checks the four neighboring cells and rejects hazards and out-of-bounds positions. An unexplored candidate starts with score 0, and an explored candidate starts with score 100. Its `hazard_count` is added to that score. The candidate with the lowest score is selected, so unexplored cells take priority and nearby hazard counts distinguish otherwise similar candidates.

### Greedy

Greedy uses the supplied `find_nearest_ore` helper to select the ore cell with the smallest Manhattan distance from the robot. Manhattan distance is the absolute row difference plus the absolute column difference. It then selects the safe neighboring cell with the smallest Manhattan distance to that target. If there is no ore or no valid neighbor, it returns `MOVE_NONE`.

Both policies preserve the first candidate when scores are equal. The direction table order is up, down, left, right. Greedy's target search also preserves the first equally close ore found while scanning rows and columns.

The instructor-provided random policy is retained. Greedy now uses breadth-first search over safe cells, and cautious uses a hazard-weighted Dijkstra search, so both always move along a real path to reachable ore.

## Example commands and actual outputs

Build the terminal program:

```sh
make
```

The following runs use the same instructor-provided `maps/mine1.txt` map, with the default maximum of 200 steps and initial energy of 200. I ran both commands locally and checked their final summaries.

```sh
./minerobot --map maps/mine1.txt --policy greedy
```

```text
Robot active: yes
Steps: 52
Ore collected: 11
Remaining ore: 0
Energy: 148
```

```sh
./minerobot --map maps/mine1.txt --policy explorer
```

```text
Robot active: yes
Steps: 100
Ore collected: 11
Remaining ore: 0
Energy: 100
```

Both policies collected all 11 ore cells in this map. Greedy used fewer steps in this example; this does not establish that it is better on every map. `Robot active: yes` means the robot still had energy and had not encountered a stopping movement condition. The simulation stopped because no ore remained.

To generate a reproducible random map and run the supplied random policy:

```sh
./minerobot --rows 10 --cols 14 --hazard 12 --ore 8 --seed 42 --policy random
```

Build and run the GUI with SDL2 and pkg-config installed:

```sh
make gui
./minerobot_gui --map maps/mine1.txt --policy explorer --gui --delay 150
```

Additional Codex-run checks covered sensor counts, random-map repeatability and base safety, invalid dimensions, policy decisions, controller state updates, and GUI cell colors and positions. I ran the two CLI examples above and verified that the GUI closes with Escape and the window-close button. A GUI simulation also ran to normal completion on macOS.

## Known limitations

- Explorer and random can revisit cells and do not guarantee collecting every ore cell. Greedy and cautious collect all reachable ore given enough energy.
- Random maps do not guarantee that all ore is reachable. Policies can access the full map; fog of war, recharging, flood-fill, and multiple robots are not implemented.
- The local SDL2 installation also produced macOS deployment-target linker warnings, but the GUI built and ran on the current machine.

## AI usage disclosure

I used OpenAI Codex for explanations, debugging, testing, and report preparation. It also contributed to code
