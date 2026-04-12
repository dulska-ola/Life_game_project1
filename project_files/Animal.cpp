#include <iostream>
#include <string>
#include "Organism.h"
#include "Animal.h"
#include "World.h"

Animal::Animal(int strength, int initiative, int position_x, int position_y, int age, World *world) : Organism(strength, initiative, position_x, position_y, age, world)
{
}
void Animal::checkingPossitions(int finalX, int finalY)
{
    if (finalX != GetX() || finalY != GetY())
    {
        Organism *checkedOrganism = world->getOrganismPossition(finalX, finalY);
        if (checkedOrganism == nullptr)
        {
            SetX(finalX);
            SetY(finalY);
        }
        else
        {
            this->collision(checkedOrganism);
            if (this->getAliveStatus())
            {
                SetX(finalX);
                SetY(finalY);
            }
        }
    }
}
void Animal::action()
{
    int finalX = GetX();
    int finalY = GetY();
    int direction = rand() % 4;
    if (direction == 0)
    {
        finalX = finalX + 1;
    }
    else if (direction == 1)
    {
        finalX = finalX - 1;
    }
    else if (direction == 2)
    {
        finalY = finalY + 1;
    }
    else if (direction == 3)
    {
        finalY = finalY - 1;
    }
    checkingPossitions(finalX, finalY);
}