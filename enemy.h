// Earlier Enemy/A* implementation in this group repository credited:
// JDSherbert, "A-Star-Pathfinding" (2024),
// https://github.com/JDSherbert/A-Star-Pathfinding
// This development version revises the search and indexing logic.
#ifndef ENEMY_H
#define ENEMY_H
#include "entity.h"
#include "maze.h"

// Each Node describes an A* search frontier state.
struct Node : Entity
{
    int f, g, h;
    Node(int x, int y, int cost, int heuristic)
        : Entity(x, y), f(cost + heuristic), g(cost), h(heuristic) {}
    // Pre: Both nodes initialized. Post: Compares priorities.
    bool operator>(const Node& other) const { return f > other.f; }
};

class Enemy : public Entity
{
public:
    // Pre: None. Post: Enemy initialized at (0,0).
    Enemy();
    // Pre: None. Post: Enemy initialized at (x,y).
    Enemy(int x, int y);
    // Pre: Maze/player initialized. Post: Enemy advances at most one cell.
    void updateEnemy(const Maze& maze, const Entity& player);
    // Pre: Maze/player initialized. Post: Returns the next A* step,
    // or the enemy's current position if no path is available.
    Entity getMove(const Maze& maze, const Entity& player) const;
};
#endif
