#ifndef ENTITY_H
#define ENTITY_H

class Entity
{
public:
    // Func: Default constructor for Entity
    // Pre:  Entity is not initialized
    // Post: Entity is initialized with x=0, y=0
    Entity();
    // Func: Paramaterized constructor for Entity
    // Pre:  Entity is not initialized
    // Post: Entity is initialized with x=x, y=y
    Entity(int x, int y); //constructor

    // Func: Returns x
    int getX() const;
    void setX(const int x);
    // Func: Returns y
    int getY() const;
    void setY(const int y);

    // Func: Returns if this and other share the same x and y values
    // Pre:  Both this and other anre initialized
    bool operator==(const Entity& other) const;

private:
    int x; //x-coord
    int y; //y-coord
};

#endif