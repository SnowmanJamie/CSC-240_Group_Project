#include "../maze.h"
#include "../enemy.h"
#include "../game_history.h"
#include <cassert>
#include <iostream>

int main()
{
    Maze maze;
    assert(maze.getRows() == 7 && maze.getCols() == 9);
    assert(maze.isValidMove(1, 5));
    assert(!maze.isValidMove(0, 0));
    assert(!maze.isValidMove(-1, 5));
    assert(!maze.isValidMove(1, 7));
    assert(!maze.isValidMove(1, 4));
    assert(maze.hintDirection(Entity(1, 5), Entity(1, 3)) == "RIGHT");
    assert(maze.hintDirection(Entity(1, 3), Entity(1, 3)) == "You are already at the exit.");
    assert(maze.hintDirection(Entity(0, 0), Entity(1, 3)) == "No valid route available.");

    Enemy enemy(1, 1);
    Entity player(1, 5);
    Entity first = enemy.getMove(maze, player);
    assert(maze.isValidMove(first.getX(), first.getY()));
    assert(first.getX() == 1 && first.getY() == 2);
    enemy.updateEnemy(maze, player);
    assert(enemy.getX() == 1 && enemy.getY() == 2);
    Enemy trapped(1, 1);
    Entity badGoal(0, 0);
    Entity unchanged = trapped.getMove(maze, badGoal);
    assert(unchanged == trapped);

    GameHistory history;
    int turns = 0;
    assert(!history.undo(player, enemy, turns));
    history.save(player, enemy, turns);
    player.move(2, 5);
    enemy.move(1, 3);
    ++turns;
    history.save(player, enemy, turns);
    player.move(3, 5);
    turns = 2;
    assert(history.size() == 2);
    assert(history.undo(player, enemy, turns));
    assert(player == Entity(2, 5) && enemy == Entity(1, 3) && turns == 1);
    assert(history.undo(player, enemy, turns));
    assert(player == Entity(1, 5) && enemy == Entity(1, 2) && turns == 0);
    assert(!history.undo(player, enemy, turns));
    std::cout << "All maze, A*, BFS, and undo tests passed.\n";
}
