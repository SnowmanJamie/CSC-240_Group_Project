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

    // Func: Changes position of Entity to given coordinates, does not
    //       provide any bounds checking
    // Pre:  Entity is initialized
    // Post: Entity's x and y have been set to new x and y
    void move(const int x, const int y);
    // Func: Changes position of Entity to the position of another entity
    // Pre:  Entity and newPos are initialized
    // Post: Entity's x and y have been set to newPos x and y
    void move(const Entity newPos);


    // Func: Returns if this and other share the same x and y values
    // Pre:  Both this and other anre initialized
    bool operator==(const Entity& other) const;

private:
    int x; //x-coord
    int y; //y-coord
};

#endif