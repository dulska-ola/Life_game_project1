#include <iostream>
#include "Animal.h"
#include "Sheep.h"
using namespace std;

Sheep::Sheep(int x, int y, World *world) : Animal(4, 4, x, y, 0, world) {}
char Sheep::draw()
{
    return 'S';
}
string Sheep::getName()
{
    return "Sheep";
}
Organism *Sheep::newOrgBorn(int x, int y)
{
    return new Sheep(x, y, this->world);
}