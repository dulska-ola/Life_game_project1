#include <iostream>
#include "Organism.h"
#include "Plant.h"
#include "Guarana.h"
#include "World.h"
using namespace std;

Guarana::Guarana(int position_x, int position_y, int age, World *world) : Plant(0, position_x, position_y, 0, world) {}
char Guarana::draw()
{
    return '*';
}
string Guarana::getName()
{
    return "Guarana";
}
Organism *Guarana::newOrgBorn(int babyX, int babyY)
{
    return new Guarana(babyX, babyY, 0, this->world);
}
