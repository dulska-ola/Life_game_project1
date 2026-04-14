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
        }
    }
}
void Animal::action()
{
    this->oldX = this->position_x;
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
    checkingPossitions(finalX, finalY);
}
void Animal::collision(Organism *other)
{
    if (this->getName() == other->getName())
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
    if (other->getName() == "Antelope" && rand() % 2 == 0)
    {
        int escapeX, escapeY;
        if (this->orgMultiplication(escapeX, escapeY))
        {
            world->addcomment("Antelope runs away from " + this->getName());
            int oldAntelopeX = other->GetX();
            int oldAntelopeY = other->GetY();

            other->SetX(escapeX);
            other->SetY(escapeY);

            this->SetX(oldAntelopeX);
            this->SetY(oldAntelopeY);
            return;
        }
    }

    if (other->getName() == "Turtle" && this->getStrength() < 5)
    {
        world->addcomment("Turtle atacks " + this->getName() + " back");
        this->SetX(oldX);
        this->SetY(oldY);
        return;
    }
    if(other->getName()=="Belladonna" || other->getName()=="Sosnowsky"){
        if(this->getName() != "CyberSheep"){
            this->kill();
            other->kill();
            world->addcomment(this->getName()+" ATE "+other->getName()+" AND DIED!!!!");
        }
        return;
    }

    if (this->getStrength() >= other->getStrength())
    {
        world->addcomment(other->getName() + " was killed by " + this->getName());
        if(other->getName()=="Guarana"){
            this->strength=this->getStrength()+3;
            world->addcomment(this->getName()+"'s strength increased by 3!!! #Guarana");
        }
        int targetX = other->GetX();
        int targetY = other->GetY();
        other->kill();
        this->SetX(targetX);
        this->SetY(targetY);
    }
    else
    {
        world->addcomment(this->getName() + " was killed by " + other->getName());
        this->kill();
    }
}