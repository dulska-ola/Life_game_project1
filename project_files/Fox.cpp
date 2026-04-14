#include <iostream>
#include "Animal.h"
#include "Fox.h"
#include "World.h"
using namespace std;

Fox::Fox(int x, int y, World *world) : Animal(3, 7, x, y,0, world) {}
char Fox::draw()
{
    return 'F';
}
string Fox::getName()
{
    return "Fox";
}
Organism *Fox::newOrgBorn(int x, int y)
{
    return new Fox(x, y, this->world);
}
void Fox::action(){
    this->oldX= this->position_x;
    this->oldY = this->position_y;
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
    Organism* isSomebodyThere = world->getOrganismPossition(finalX,finalY);
    if(isSomebodyThere != nullptr){
        if(isSomebodyThere->getStrength() > this->getStrength()){
            return;
        }
    }
    checkingPossitions(finalX, finalY);
}