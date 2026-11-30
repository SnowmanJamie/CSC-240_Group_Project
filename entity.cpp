#include "entity.h"

Entity::Entity() : Entity(0,0) {} //default
Entity::Entity(int x, int y) : x(x), y(y) {} //parameterized

int Entity::getX() const
{
    return x;
}
void Entity::setX(const int x)
{
    this->x = x;
}
int Entity::getY() const
{
    return y;
}
void Entity::setY(const int y)
{
    this->y = y;
}

void Entity::move(const int x, const int y)
{
    setX(x);
    setY(y);
}
void Entity::move(const Entity newPos)
{
    setX(newPos.getX());
    setY(newPos.getY());
}

bool Entity::operator==(const Entity& other) const
{
    return (x == other.x && y == other.y);
}