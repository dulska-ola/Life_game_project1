#include <iostream>
#include "Organism.h"
#include "Animal.h"

Animal::Animal(int strength, int initiative, int position_x, int position_y, int age, World *world) : Organism(strength, initiative, position_x, position_y, age, world)
{
}