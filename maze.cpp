#include "maze.h"
#include <iostream>

// Constructor
Maze::Maze() {};

// Display the maze
void Maze::display(const Entity& player, const Entity& enemy, const Entity& exit) const
{
    for (int row=(ROWS-1); row>=0; row--)
    {
        std::string rowToPrint = "";

        for (int col=0; col < COLS; col++)
        {
            if(row==enemy.getY() && col==enemy.getX()) //check for enemy loc
            {
                rowToPrint.append("X");
                continue;
            }
            if(row==player.getY() && col==player.getX()) //check for player loc
            {
                rowToPrint.append("P");
                continue;
            }
            if(row==exit.getY() && col==exit.getX()) //check for exit loc
            {
                rowToPrint.append("O");
                continue;
            }

            unsigned char cell = grid[row][col];
            
            if(cell == 0) //hallway
            {
                rowToPrint.append(" ");
            }
            else if (cell == 1) //wall
            {
                rowToPrint.append("#");
            }
        }

        std::cout << rowToPrint << std::endl;
    }
}

// Check if a move is valid
bool Maze::isValidMove(int x, int y) const
{
    if (y < 0 || y >= ROWS)
        return false;

    if (x < 0 || x >= COLS)
        return false;

    // Subtract y from rows for bottom-left indexing
    return (grid[y][x] != grid[0][0]);
}

// Return the size (to-do)
int Maze::getSize() const
{
    return SIZE;
}
int Maze::getRows() const
{
    return ROWS;
}
int Maze::getCols() const
{
    return COLS;
}
