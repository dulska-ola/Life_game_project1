#include <iostream>
#include "Organism.h"
#include "Plant.h"

Plant::Plant(int strength, int position_x, int position_y, int age, World *world) : Organism(strength, 0, position_x, position_y, age, world)
{
}