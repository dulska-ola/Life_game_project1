#include <iostream>
#include "Animal.h"
#include "Antelope.h"
#include "World.h"
using namespace std;
#define AntelopeStrength 4
#define AntelopeInitiative 4

Antelope::Antelope(int x, int y, World *world) : Animal(AntelopeStrength, AntelopeInitiative, x, y, 0, world) {}
char Antelope::draw()
{
    return 'A';
}
string Antelope::getName()
{
    return "Antelope";
}
Organism *Antelope::newOrgBorn(int x, int y)
{
    return new Antelope(x, y, this->world);
}
void Antelope::action()
{
    this->oldX = this->position_x;
    this->oldY = this->position_y;
    int finalX = GetX();
    int finalY = GetY();
    int direction = rand() % 4;
    switch (direction)
    {
    case 0:
        finalX = finalX + 2;
        break;
    case 1:
        finalX = finalX - 2;
        break;
    case 2:
        finalY = finalY + 2;
        break;
    case 3:
        finalY = finalY - 2;
        break;
    }
    checkingPossitions(finalX, finalY);
}
void Antelope::collision(Organism *attackedOrg)
{
    if (this->getName() == attackedOrg->getName())
    {
        Animal::collision(attackedOrg);
        return;
    }

    int runAway = rand() % 2;
    if (runAway == 0 && attackedOrg->getStrength() > 0)
    {
        int escapeX, escapeY;
        if (this->FindFreeAdjacentSpot(escapeX, escapeY))
        {
            world->addcomment("Antelope runs away from " + attackedOrg->getName());
            this->SetX(escapeX);
            this->SetY(escapeY);
            return;
        }
    }
    Animal::collision(attackedOrg);
}