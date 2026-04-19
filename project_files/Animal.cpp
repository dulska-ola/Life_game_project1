#include <iostream>
#include <string>
#include "Organism.h"
#include "Animal.h"
#include "World.h"
#define MAX_N_OF_ANIMALS_OF_ONE_SPECIES 5
#define safe_from_turtle 5
#define guarana_effect 3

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
    switch (direction)
    {
    case 0:
        finalX++;
        break;
    case 1:
        finalX--;
        break;
    case 2:
        finalY++;
        break;
    case 3:
        finalY--;
        break;
    }
    checkingPossitions(finalX, finalY);
}
void Animal::handleBreeding(Organism *other)
{
    int babyX, babyY;
    if (world->getSpeciesNumber(this->getName()) >= MAX_N_OF_ANIMALS_OF_ONE_SPECIES)
    { // where 5 is the max number of animals of one species
        world->addcomment("There is no place for a baby " + this->getName() + " at the moment");
    }
    else if (this->FindFreeAdjacentSpot(babyX, babyY))
    {
        Organism *baby = this->newOrgBorn(babyX, babyY);
        world->addOrganism(baby);
        world->addcomment("A new baby " + this->getName() + " was born");
    }
    this->SetX(oldX);
    this->SetY(oldY);
    return;
}
void Animal::AntelopeRunaway(Organism *other)
{
    int escapeX, escapeY;
    if (this->FindFreeAdjacentSpot(escapeX, escapeY))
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
void Animal::TurtleContra(Organism *other)
{
    world->addcomment("Turtle atacks " + this->getName() + " back");
    this->SetX(oldX);
    this->SetY(oldY);
    return;
}
void Animal::Belladonna_Sosnowsky_terminators(Organism *other)
{
    if (this->getName() != "CyberSheep")
    {
        this->kill();
        other->kill();
        world->addcomment(this->getName() + " ATE " + other->getName() + " AND DIED!!!!");
    }
    return;
}
void Animal::HandleFights_Guarana(Organism *other)
{
    if (other->getName() == "Guarana")
    {
        this->strength = this->getStrength() + guarana_effect;
        world->addcomment(this->getName() + "'s strength increased by 3!!! #Guarana");
    }
    if (other->getName() != "Grass" && other->getName() != "Guarana" && other->getName() != "Sow_thistle")
    {
        world->addcomment(other->getName() + " was killed by " + this->getName());
    }
    int targetX = other->GetX();
    int targetY = other->GetY();
    other->kill();
    this->SetX(targetX);
    this->SetY(targetY);
}
void Animal::collision(Organism *other)
{
    if (this->getName() == other->getName())
    {
        handleBreeding(other);
        return;
    }
    if (other->getName() == "Antelope" && rand() % 2 == 0)
    {
        AntelopeRunaway(other);
        return;
    }
    if (other->getName() == "Turtle" && this->getStrength() < safe_from_turtle)
    {
        TurtleContra(other);
        return;
    }
    if (other->getName() == "Belladonna" || other->getName() == "Sosnowsky")
    {
        Belladonna_Sosnowsky_terminators(other);
        return;
    }

    if (this->getStrength() >= other->getStrength())
    {
        HandleFights_Guarana(other);
    }
    else
    {
        if (this->getName() != "Grass" && this->getName() != "Sow_thistle" && this->getName() != "Guarana")
        {
            world->addcomment(this->getName() + " was killed by " + other->getName());
            this->kill();
        }
    }
}