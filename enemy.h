/***************************************************************************************
* The code for the enemy class (primarily in the A* implementation) relies heavily upon
  the works povided on GitHub by the following source:

*    Title: A-Star-Pathfinding
*    Author: JDSherbert
*    Date: 2024
*    Availability: www.github.com/JDSherbert/A-Star-Pathfinding
***************************************************************************************/

#ifndef ENEMY_H
#define ENEMY_H

#include "entity.h"
#include "maze.h"

struct Node : Entity
{
    int f;
    int g;
    int h;

    Node(int x, int y, int f, int g, int h) : Entity(x, y)
    {
        this->f = f;
        this->g = g;
        this->h = h;
    }
    Node(int x, int y) : Node(x, y, 0, 0, 0) {}
    Node() : Node(0, 0) {}

    // Func: Returns if f value of this is greater than f value of other
    // Pre:  This and other are initialized
    bool operator>(const Node& other) const
    {
        return (this->f > other.f);
    }
};

class Enemy : public Entity
{
public:
    Enemy();
    Enemy(int x,int y);

    void updateEnemy(const Maze maze, const Entity& player);
    Entity getMove(const Maze maze, const Entity& player);
};


#endif