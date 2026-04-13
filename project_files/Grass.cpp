#include <iostream>
#include "Organism.h"
#include "Plant.h"
#include "Grass.h"
using namespace std;

Grass::Grass(int position_x, int position_y, int age, World *world) : Plant(0, position_x, position_y, age, world) {}
char Grass::draw()
{
    return ',';
}
string Grass::getName()
{
    return "Grass";
}
Organism *Grass::newOrgBorn(int babyX, int babyY)
{
    return new Grass(babyX, babyY, 0, this->world);
}