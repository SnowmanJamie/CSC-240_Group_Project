#ifndef ENTITY_H
#define ENTITY_H

class Entity
{
public:
    // Pre: None. Post: Entity is at (0,0).
    Entity();
    // Pre: None. Post: Entity is at (x,y).
    Entity(int x, int y);
    // Pre: Entity exists. Post: Returns x; entity unchanged.
    int getX() const;
    // Pre: Entity exists. Post: Changes x to the supplied value.
    void setX(int x);
    // Pre: Entity exists. Post: Returns y; entity unchanged.
    int getY() const;
    // Pre: Entity exists. Post: Changes y to the supplied value.
    void setY(int y);
    // Pre: Caller has validated coordinates. Post: Updates position.
    void move(int x, int y);
    // Pre: Caller has validated newPos. Post: Copies newPos's position.
    void move(const Entity& newPos);
    // Pre: Both objects initialized. Post: Returns whether positions match.
    bool operator==(const Entity& other) const;
private:
    int x;
    int y;
};
#endif
