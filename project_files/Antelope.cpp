#include <iostream>
#include "Animal.h"
#include "Antelope.h"
#include "World.h"
using namespace std;

Antelope::Antelope(int x, int y, World *world) : Animal(4, 4, x, y, 0, world) {}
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
    if (direction == 0)
    {
        finalX = finalX + 2;
    }
    else if (direction == 1)
    {
        finalX = finalX - 2;
    }
    else if (direction == 2)
    {
        finalY = finalY + 2;
    }
    else if (direction == 3)
    {
        finalY = finalY - 2;
    }
    checkingPossitions(finalX, finalY);
}
void Antelope::collision(Organism *attackedOrg)
{
    if (this->getName() == attackedOrg->getName())
    {
        int babyX, babyY;

        if (world->getSpeciesNumber(this->getName()) >= 5)
        { // where 5 is the max number of animals of one species
            world->addcomment("There is no place for a baby " + this->getName() + " at the moment");
        }

        else if (this->orgMultiplication(babyX, babyY))
        {
            Organism *baby = this->newOrgBorn(babyX, babyY);
            world->addOrganism(baby);
            world->addcomment("A new baby " + this->getName() + " was born");
        }
        this->SetX(oldX);
        this->SetY(oldY);
        return;
    }
    int runAway = rand() % 2;
    if (runAway == 0 && attackedOrg->getStrength() > 0)
    {
        int escapeX, escapeY;
        if (this->orgMultiplication(escapeX, escapeY))
        {
            world->addcomment("Antelope runs away from " + attackedOrg->getName());
            this->SetX(escapeX);
            this->SetY(escapeY);
            return;
        }
    }
    if (attackedOrg->getName() == "Turtle" && this->getStrength() < 5)
    {
        world->addcomment("Turtle atacks " + this->getName() + " back");
        this->SetX(oldX);
        this->SetY(oldY);
        return;
    }
    if (attackedOrg->getName() == "Belladonna")
    {
        this->kill();
        attackedOrg->kill();
        world->addcomment(this->getName() + " ATE BELLADONA AND DIED!!!!");
        return;
    }
    if (this->getStrength() >= attackedOrg->getStrength())
    {
        world->addcomment(attackedOrg->getName() + " was killed by " + this->getName());
        if (attackedOrg->getName() == "Guarana")
        {
            this->strength = this->getStrength() + 3;
            world->addcomment(this->getName() + "'s strength increased by 3!!! #Guarana");
        }
        int targetX = attackedOrg->GetX();
        int targetY = attackedOrg->GetY();

        attackedOrg->kill();

        this->SetX(targetX);
        this->SetY(targetY);
    }
    else
    {
        world->addcomment(this->getName() + " was killed by " + attackedOrg->getName());
        this->kill();
    }
}