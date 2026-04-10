#include <iostream>
#include "Organism.h"
#include "Animal.h"

Animal::Animal(int strength, int initiative, int position_x, int position_y, int age, World *world) : Organism(strength, initiative, position_x, position_y, age, world)
{
}
void Animal::action()
{
    int direction = rand() % 4;
    if (direction == 0)
    {
        SetX(GetX() + 1);
    }
    else if (direction == 1)
    {
        SetX(GetX() - 1);
    }
    else if (direction == 2)
    {
        SetY(GetY() + 1);
    }
    else if (direction == 3)
    {
        SetY(GetY() - 1);
    }
}