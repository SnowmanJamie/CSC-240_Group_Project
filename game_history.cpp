#include "game_history.h"
void GameHistory::save(const Entity& player, const Entity& enemy, int turns)
{
    snapshots.push(GameState{player, enemy, turns});
}
bool GameHistory::undo(Entity& player, Entity& enemy, int& turns)
{
    if (snapshots.empty()) return false;
    GameState previous = snapshots.top();
    snapshots.pop();
    player.move(previous.player);
    enemy.move(previous.enemy);
    turns = previous.turns;
    return true;
}
bool GameHistory::empty() const { return snapshots.empty(); }
std::size_t GameHistory::size() const { return snapshots.size(); }
