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
    // before changing the possition we need to check if there is a different organism on that possition already
    int finalX = GetX();
    int finalY = GetY();
    if (direction == 'w' || direction == 'W')
    {
        finalY--;
    }
    else if (direction == 's' || direction == 'S')
    {
        finalY++;
    }
    else if (direction == 'a' || direction == 'A')
    {
        finalX--;
    }
    else if (direction == 'd' || direction == 'D')
    {
        finalX++;
    }
    direction = ' ';
    checkingPossitions(finalX, finalY);
}
