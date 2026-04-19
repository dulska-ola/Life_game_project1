#include <iostream>
#include <cstdlib>
#include "Wolf.h"
using namespace std;
#define WolfStrength 9
#define WolfInitiative 5

Wolf::Wolf(int position_x, int position_y, World *world) : Animal(WolfStrength, WolfInitiative, position_x, position_y, 0, world) {}

char Wolf::draw()
{
    return 'W';
}
string Wolf::getName()
{
    return "Wolf";
}
Organism *Wolf::newOrgBorn(int babyX, int babyY)
{
    return new Wolf(babyX, babyY, this->world);
}