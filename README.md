# Match 3 (raylib)

A tiny C++ match-3 prototype built with [raylib](https://www.raylib.com/). It opens an 800×450 window, draws a 10×8 grid of tiles, and lets you swap adjacent tiles to clear matches and earn points.

## Gameplay
- Grid: 10 columns × 8 rows, 5 tile types (colored and lettered).
- Objective: Swap adjacent tiles to form horizontal or vertical runs of 3+.
- Flow: After a valid swap, matches clear, score increases, tiles fall, and new tiles spawn.
- Scoring: 10 points per tile, scaled by combo count when multiple cascades occur.
- Controls: Left-click to select a tile, then left-click an adjacent tile to attempt a swap.

## Build and Run
Prereqs: CMake, a C++17 compiler, and raylib installed/locatable by CMake.

```bash
# Configure and build
mkdir -p build && cd build
cmake ..
cmake --build .

# Run
./match3
```

## Project Layout
- src/main.cpp — boots the game and enters the loop.
- src/game.hpp / src/game.cpp — game state, rendering, input, matching, gravity, and scoring.

## Notes and Ideas
- Add a proper swap animation and use the `SWAPPING` state.
- Add sounds, particle feedback, and a game-over/goal condition.
- Prevent starting boards with immediate matches, or add reshuffle logic.
- Add UI for moves left, high scores, and pause/reset.
