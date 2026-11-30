# CSC 240 Group Project — Maze Escape

A turn-based C++ maze game. Reach the exit (`O`) before the enemy (`X`) catches the player (`P`).

## Build and run

From the repository root (GCC or Clang with C++17):

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp maze.cpp entity.cpp enemy.cpp game_history.cpp -o maze_game
./maze_game
```

Controls: **L/R/U/D** move, **Z** undo the previous successful move, **H** show the next shortest-path direction to the exit, and **Q** quit. Input is case insensitive. An invalid move does not consume a turn. The enemy moves after every second valid player turn. Reaching `O` wins; colliding with `X` loses.

## Data structures and design

- `Maze`: owns the fixed 7-by-9 grid; validates coordinates and displays the board.
- `Entity`: holds x/y coordinates; `Enemy` inherits from `Entity`.
- `Enemy`: uses **A*** with a `std::priority_queue<Node>` to select the next step toward the player, with Manhattan-distance heuristic.
- `GameHistory`: uses **`std::stack<GameState>`** for last-in-first-out undo, restoring player position, enemy position and turn count together. Snapshots are values, not raw pointers.
- `Maze::hintDirection`: uses **BFS with `std::queue<Entity>`** to return the next move on a shortest path to the exit.

Earlier A* work in the group repository credited JDSherbert (2024), https://github.com/JDSherbert/A-Star-Pathfinding; preserve this acknowledgement in all submitted versions.

The maze owns its grid by value and the history stack owns copied game-state snapshots. There are no shared owning raw pointers or manual `delete` operations.

## Run tests

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -fsanitize=address,undefined -fno-omit-frame-pointer tests/test_maze.cpp maze.cpp entity.cpp enemy.cpp game_history.cpp -o maze_tests
./maze_tests
```

Tests cover boundaries and walls, shortest-path hint, A* movement and no-path behavior, and multiple undo snapshots.

## Collaboration

Repository: https://github.com/SnowmanJamie/CSC-240_Group_Project

Use a named feature branch for each change, request teammate review, discuss decisions in the pull request, and merge only after testing. The required final documentation is distributed separately alongside the source archive. Record actual individual contributions and any AI assistance in the assignment's disclosure document.
