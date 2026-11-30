#include "enemy.h"
#include <climits>
#include <cstdlib>
#include <functional>
#include <queue>
#include <vector>

Enemy::Enemy() : Enemy(0, 0) {}
Enemy::Enemy(int x, int y) : Entity(x, y) {}

void Enemy::updateEnemy(const Maze& maze, const Entity& player)
{
    move(getMove(maze, player));
}

Entity Enemy::getMove(const Maze& maze, const Entity& player) const
{
    const Entity start(getX(), getY());
    if (start == player || !maze.isValidMove(start.getX(), start.getY()) ||
        !maze.isValidMove(player.getX(), player.getY())) return start;

    const int rows = maze.getRows();
    const int cols = maze.getCols();
    const int dx[] = {1, -1, 0, 0};
    const int dy[] = {0, 0, 1, -1};
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> frontier;
    std::vector<std::vector<int>> best(rows, std::vector<int>(cols, INT_MAX));
    std::vector<std::vector<Entity>> previous(rows, std::vector<Entity>(cols));
    int initialH = std::abs(getX() - player.getX()) +
                   std::abs(getY() - player.getY());
    frontier.push(Node(getX(), getY(), 0, initialH));
    best[getY()][getX()] = 0;

    while (!frontier.empty())
    {
        Node current = frontier.top();
        frontier.pop();
        int x = current.getX(), y = current.getY();
        if (current.g != best[y][x]) continue; // stale queue entry
        if (x == player.getX() && y == player.getY())
        {
            Entity step = player;
            while (!(previous[step.getY()][step.getX()] == start))
                step = previous[step.getY()][step.getX()];
            return step;
        }
        for (int i = 0; i < 4; ++i)
        {
            int nx = x + dx[i], ny = y + dy[i];
            if (!maze.isValidMove(nx, ny)) continue;
            int proposedG = current.g + 1;
            if (proposedG < best[ny][nx])
            {
                best[ny][nx] = proposedG;
                previous[ny][nx] = Entity(x, y);
                int heuristic = std::abs(nx - player.getX()) +
                                std::abs(ny - player.getY());
                frontier.push(Node(nx, ny, proposedG, heuristic));
            }
        }
    }
    return start; // no route: stay in place, never jump to (0,0)
}
