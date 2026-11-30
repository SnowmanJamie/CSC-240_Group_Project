#include "maze.h"
#include <iostream>
#include <queue>
#include <vector>

Maze::Maze() = default;

void Maze::display(const Entity& player, const Entity& enemy, const Entity& exit) const
{
    for (int row = ROWS - 1; row >= 0; --row)
    {
        for (int col = 0; col < COLS; ++col)
        {
            if (row == enemy.getY() && col == enemy.getX()) std::cout << 'X';
            else if (row == player.getY() && col == player.getX()) std::cout << 'P';
            else if (row == exit.getY() && col == exit.getX()) std::cout << 'O';
            else std::cout << (grid[row][col] == 1 ? '#' : ' ');
        }
        std::cout << '\n';
    }
}

bool Maze::isValidMove(int x, int y) const
{
    return y >= 0 && y < ROWS && x >= 0 && x < COLS && grid[y][x] == 0;
}

int Maze::getSize() const { return ROWS; }
int Maze::getRows() const { return ROWS; }
int Maze::getCols() const { return COLS; }

std::string Maze::hintDirection(const Entity& player, const Entity& exit) const
{
    if (!isValidMove(player.getX(), player.getY()) ||
        !isValidMove(exit.getX(), exit.getY())) return "No valid route available.";
    if (player == exit) return "You are already at the exit.";

    // BFS: queue explores equal-cost moves in distance order.
    std::queue<Entity> frontier;
    std::vector<std::vector<bool>> visited(ROWS, std::vector<bool>(COLS, false));
    std::vector<std::vector<Entity>> previous(ROWS, std::vector<Entity>(COLS));
    const int dx[] = {1, -1, 0, 0};
    const int dy[] = {0, 0, 1, -1};
    frontier.push(player);
    visited[player.getY()][player.getX()] = true;
    while (!frontier.empty())
    {
        Entity current = frontier.front();
        frontier.pop();
        if (current == exit) break;
        for (int i = 0; i < 4; ++i)
        {
            int x = current.getX() + dx[i];
            int y = current.getY() + dy[i];
            if (isValidMove(x, y) && !visited[y][x])
            {
                visited[y][x] = true;
                previous[y][x] = current;
                frontier.push(Entity(x, y));
            }
        }
    }
    if (!visited[exit.getY()][exit.getX()]) return "No path to the exit.";
    Entity step = exit;
    while (!(previous[step.getY()][step.getX()] == player))
        step = previous[step.getY()][step.getX()];
    if (step.getX() > player.getX()) return "RIGHT";
    if (step.getX() < player.getX()) return "LEFT";
    if (step.getY() > player.getY()) return "UP";
    return "DOWN";
}
