#ifndef MAZE_H
#define MAZE_H

#include "entity.h"
#include <string>

// The Maze owns its fixed grid by value, so no raw pointers are shared.
class Maze
{
public:
    // Pre: None. Post: Creates the fixed maze layout.
    Maze();
    // Pre: Positions are initialized. Post: Prints maze and entities.
    void display(const Entity& player, const Entity& enemy, const Entity& exit) const;
    // Pre: None. Post: Returns true only for a walkable in-bounds cell.
    bool isValidMove(int x, int y) const;
    // Pre: Maze initialized. Post: Returns row count (legacy method).
    int getSize() const;
    // Pre: Maze initialized. Post: Returns row count.
    int getRows() const;
    // Pre: Maze initialized. Post: Returns column count.
    int getCols() const;
    // Pre: Both points initialized. Post: Returns the direction of the
    // shortest route to the exit, or a status if none exists.
    std::string hintDirection(const Entity& player, const Entity& exit) const;
private:
    static const int ROWS = 7;
    static const int COLS = 9;
    unsigned char grid[ROWS][COLS] = {
        {1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,1},
        {1,0,1,1,1,0,1,0,1},
        {1,0,0,0,1,0,1,0,1},
        {1,1,1,0,1,0,0,0,1},
        {1,0,0,0,0,0,1,0,1},
        {1,1,1,1,1,1,1,1,1}
    };
};
#endif
