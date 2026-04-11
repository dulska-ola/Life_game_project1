#include <iostream>
#include <cstdlib>
#include "Organism.h"
#include "Human.h"

Human::Human(int position_x, int position_y, int age, World *world) : Animal(5, 4, position_x, position_y, age, world) {}

char Human::draw()
{
    return 'H';
}
void Human::setDirection(char dir)
{
    direction = dir;
}
void Human::action()
{
    if (direction == 'w' || direction == 'W')
    {
        SetY(GetY() - 1);
    }
    else if (direction == 's' || direction == 'S')
    {
        SetY(GetY() + 1);
    }
    else if (direction == 'a' || direction == 'A')
    {
        SetX(GetX() - 1);
    }
    else if (direction == 'd' || direction == 'D')
    {
        SetX(GetX() + 1);
    }
    direction = ' ';
}
void Human::collision() {}