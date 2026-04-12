#include <iostream>
#include "Organism.h"
#include "World.h"

Organism::Organism(int strength, int initiative, int position_x, int position_y, int age, World *world) : strength(strength), initiative(initiative), position_x(position_x), position_y(position_y), age(age), isAlive(true), world(world)
{
}
int Organism::GetX()
{
    return position_x;
}
int Organism::GetY()
{
    return position_y;
}
void Organism::SetX(int x)
{
    if (x >= 1 && x <= world->getWidth() - 2)
    {
        position_x = x;
    }
}
void Organism::SetY(int y)
{
    if (y >= 1 && y <= world->getHeight() - 2)
    {
        position_y = y;
    }
}
bool Organism::getAliveStatus()
{
    return isAlive;
}
void Organism::kill()
{
    isAlive = false;
}
int Organism::getStrength()
{
    return strength;
}
int Organism::getInitiative(){
    return initiative;
}
int Organism::getAge(){
    return age;
}
void Organism::getOlder(){
    age++;
}
void Organism::collision(Organism *attackedOrg)
{
    if (this->getStrength() >= attackedOrg->getStrength())
    {
        world->addcomment(attackedOrg->getName() + " was killed by " + this->getName());
        attackedOrg->kill();
    }
    else
    {
        world->addcomment(this->getName() + " was killed by " + attackedOrg->getName());
        this->kill();
    }
}
