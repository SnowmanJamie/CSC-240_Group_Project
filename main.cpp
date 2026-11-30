// Main file
// Added Nov 8, 2026
// There's nothing in here, this was written in a text editor, it hasn't even been tested yet.

#include <iostream>
#include "entity.h"
#include "enemy.h"
#include "maze.h"

using namespace std;

int main()
{
  Enemy enemy(1,1);
  Entity player(1, 5);
  Entity exit(1, 3);
  Maze board;
  string playerMove;
  Entity newMove;
  bool playing = true;

  while(playing)
  {
    newMove.move(0,0);
    board.display(player, enemy, exit);

    do
    {
        cout << "Enter move (L, R, U, D): ";
        cin >> playerMove;

        if(playerMove == "L")
        {
            newMove.move((player.getX()-1), player.getY());
        }
        else if(playerMove == "R")
        {
            newMove.move((player.getX()+1), player.getY());
        }
        else if(playerMove == "U")
        {
            newMove.move(player.getX(), (player.getY()+1));
        }
        else if(playerMove == "D")
        {
            newMove.move(player.getX(), (player.getY()-1));
        }

    } while (!(board.isValidMove(newMove.getX(), newMove.getY())));
    
    player.move(newMove);

    cout << endl;
    enemy.updateEnemy(board, player);

    if (enemy == player)
    {
        cout << "You have been caught!\nGAME OVER!" << endl;
        playing = false;
    }
    else if (player == exit)
    {
        cout << "You made it to the exit!\nGAME OVER!" << endl;
        playing = false;
    }
  }

  return 0;
}
