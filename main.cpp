// Main file
// Added Nov 8, 2026
// Finalized Nov 29, 2026
// Jamie Listner

#include <iostream>
#include "entity.h"
#include "enemy.h"
#include "maze.h"

using namespace std;

int main()
{
    // Define player, enemy, and exit locations
    Enemy enemy(1,1);
    Entity player(1, 5);
    Entity exit(1, 3);
    Maze board;

    // Define essential game variables
    string playerMove;
    Entity newMove;
    bool playing = true;  //false when game ends
    int enemyCounter = 0; //counts turns to determine if enemy should move

    // Main game loop
    while(playing)
    {
        newMove.move(0,0); //reset newMove
        board.display(player, enemy, exit);

        // Get player move
        do
        {
            cout << "Enter move (L, R, U, D): ";
            cin >> playerMove;

            if(playerMove == "L")      //left
            {
                newMove.move((player.getX()-1), player.getY());
            }
            else if(playerMove == "R") //right
            {
                newMove.move((player.getX()+1), player.getY());
            }
            else if(playerMove == "U") //up
            {
                newMove.move(player.getX(), (player.getY()+1));
            }
            else if(playerMove == "D") //down
        {
            newMove.move(player.getX(), (player.getY()-1));
        }

        } while (!(board.isValidMove(newMove.getX(), newMove.getY())));
    
        player.move(newMove); //only runs when above loop terminates

        // Only move the enemy every other turn
        if(enemyCounter % 2 == 0)
            enemy.updateEnemy(board, player);
        enemyCounter++;

        cout << endl;

        // Check game end conditions
        if (enemy == player) //lose
        {
            cout << "You have been caught!\nGAME OVER!" << endl;
            playing = false;
        }
        else if (player == exit) //win
    {
        cout << "You made it to the exit!\nGAME OVER!" << endl;
        playing = false;
    }
    }

  return 0;
}
