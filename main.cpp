// CSC 240 Group Lab - Maze Escape
// Integrates player control, A* enemy chasing, BFS hints and stack-based undo.
#include "enemy.h"
#include "entity.h"
#include "game_history.h"
#include "maze.h"
#include <cctype>
#include <iostream>
#include <string>

int main()
{
    Maze board;
    Entity player(1, 5);
    Enemy enemy(1, 1);
    Entity exit(1, 3);
    GameHistory history;
    int turns = 0;

    std::cout << "MAZE ESCAPE: Reach O before X catches you.\n"
              << "Controls: L/R/U/D move, Z undo, H hint, Q quit.\n";
    while (true)
    {
        board.display(player, enemy, exit);
        std::cout << "Turn " << turns << " | Moves to undo: " << history.size()
                  << "\nEnter command: ";
        std::string input;
        if (!(std::cin >> input)) return 0;
        if (input.size() != 1)
        {
            std::cout << "Please enter one command.\n";
            continue;
        }
        const char command = static_cast<char>(std::toupper(
            static_cast<unsigned char>(input[0])));
        if (command == 'Q')
        {
            std::cout << "Thanks for playing!\n";
            break;
        }
        if (command == 'H')
        {
            std::cout << "Hint: " << board.hintDirection(player, exit) << "\n";
            continue;
        }
        if (command == 'Z')
        {
            if (history.undo(player, enemy, turns))
                std::cout << "Last turn undone.\n";
            else
                std::cout << "No moves to undo.\n";
            continue;
        }

        int x = player.getX(), y = player.getY();
        if (command == 'L') --x;
        else if (command == 'R') ++x;
        else if (command == 'U') ++y;
        else if (command == 'D') --y;
        else
        {
            std::cout << "Unknown command.\n";
            continue;
        }
        if (!board.isValidMove(x, y))
        {
            std::cout << "That move hits a wall or leaves the maze.\n";
            continue;
        }

        // Snapshot first: undo always restores the entire preceding turn.
        history.save(player, enemy, turns);
        player.move(x, y);
        ++turns;
        if (player == exit)
        {
            board.display(player, enemy, exit);
            std::cout << "You made it to the exit! YOU WIN!\n";
            break;
        }
        if (player == enemy)
        {
            board.display(player, enemy, exit);
            std::cout << "You have been caught! GAME OVER!\n";
            break;
        }
        // Enemy takes one step after every second valid player move.
        if (turns % 2 == 0) enemy.updateEnemy(board, player);
        if (player == enemy)
        {
            board.display(player, enemy, exit);
            std::cout << "You have been caught! GAME OVER!\n";
            break;
        }
    }
    return 0;
}
