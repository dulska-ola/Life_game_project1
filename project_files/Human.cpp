#include <iostream>
#include <conio.h>
#include <cstdlib>
#include "Organism.h"
#include "Human.h"

Human::Human(int strength, int initiative, int position_x, int position_y, int age, World *world) : Animal(strength, initiative, position_x, position_y, age, world) {}

char Human::draw()
{
    return 'H';
}
void Human::action()
{
    bool moved = false;
}