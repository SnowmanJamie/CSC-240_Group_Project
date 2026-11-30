#include "entity.h"
Entity::Entity() : Entity(0, 0) {}
Entity::Entity(int x, int y) : x(x), y(y) {}
int Entity::getX() const { return x; }
int Entity::getY() const { return y; }
void Entity::setX(int newX) { x = newX; }
void Entity::setY(int newY) { y = newY; }
void Entity::move(int newX, int newY) { x = newX; y = newY; }
void Entity::move(const Entity& position) { move(position.getX(), position.getY()); }
bool Entity::operator==(const Entity& other) const { return x == other.x && y == other.y; }
