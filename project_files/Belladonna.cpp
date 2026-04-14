#include <iostream>
#include "Organism.h"
#include "Plant.h"
#include "Belladonna.h"
using namespace std;

Belladonna::Belladonna(int position_x, int position_y, int age, World *world) : Plant(99, position_x, position_y, 0, world) {}
char Belladonna::draw()
{
    return '#';
}
string Belladonna::getName()
{
    return "Belladonna";
}
Organism *Belladonna::newOrgBorn(int babyX, int babyY)
{
    return new Belladonna(babyX, babyY, 0, this->world);
}
