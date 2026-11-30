#ifndef GAME_HISTORY_H
#define GAME_HISTORY_H
#include "entity.h"
#include <stack>
#include <cstddef>

// Value snapshots: no raw pointers, ownership is handled by std::stack.
struct GameState
{
    Entity player;
    Entity enemy;
    int turns;
};

class GameHistory
{
public:
    // Pre: Positions and turn count are valid. Post: Saves snapshot to stack.
    void save(const Entity& player, const Entity& enemy, int turns);
    // Pre: References exist. Post: Restores most recent snapshot if present;
    // returns false and changes nothing if history is empty.
    bool undo(Entity& player, Entity& enemy, int& turns);
    // Pre: None. Post: Returns whether no snapshots have been saved.
    bool empty() const;
    // Pre: None. Post: Returns number of saved snapshots.
    std::size_t size() const;
private:
    std::stack<GameState> snapshots;
};
#endif
