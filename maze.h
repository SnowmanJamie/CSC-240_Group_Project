#ifndef MAZE_H
#define MAZE_H

#include "entity.h"
#include <string>
#include <vector>

class Maze
{
public:
    // Pre: None
    // Post: Creates a maze with a starting layout
    Maze();

    // Pre: None
    // Post: Displays the current maze
    void display(const Entity& player, const Entity& enemy, const Entity& exit) const;

    // Pre: x and y represent coordinates to check
    // Post: Returns true if the position is inside the maze
    //       and is not a wall
    bool isValidMove(int x, int y) const;

    // Pre:  Maze is initialized
    // Post: Returns the NxN size of the maze
    int getSize() const; //to-do
    int getRows() const;
    int getCols() const;

private:
    static const int ROWS{7}; //the number of rows in the maze
    static const int COLS{9}; //the number of columns in the maze
    static const int SIZE{10};//the NxN size of the maze (to-do)
    unsigned char grid[ROWS][COLS] = {
        {1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,1},
        {1,0,1,1,1,0,1,0,1},
        {1,0,0,0,1,0,1,0,1},
        {1,1,1,0,1,0,0,0,1},
        {1,0,0,0,0,0,1,0,1},
        {1,1,1,1,1,1,1,1,1}
    }; //maze representation
};

#endif
