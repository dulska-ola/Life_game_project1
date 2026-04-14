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
    checkingPossitions(finalX, finalY);
}
void Animal::collision(Organism* other){
    if(this->getName()==other->getName()){
        int babyX,babyY;
        
        if(world->getSpeciesNumber(this->getName())>=5){//where 5 is the max number of animals of one species
            world->addcomment("There is no place for a baby "+this->getName()+" at the moment");
        }

        else if(this->orgMultiplication(babyX,babyY)){
            Organism* baby = this->newOrgBorn(babyX,babyY);
            world->addOrganism(baby);
            world->addcomment("A new baby "+this->getName()+" was born");
        }
        this->SetX(oldX);
        this->SetY(oldY);
        return;
    }

    if (this->getStrength() >= other->getStrength())
    {
        world->addcomment(other->getName() + " was killed by " + this->getName());
        other->kill();
    }
    else
    {
        world->addcomment(this->getName() + " was killed by " + other->getName());
        this->kill();
    }    
}