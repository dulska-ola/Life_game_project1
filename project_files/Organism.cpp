#include <iostream>
#include "Organism.h"

Organism::Organism(int strength, int initiative, int position_x, int position_y, int age, World *world) : strength(strength), initiative(initiative), position_x(position_x), position_y(position_y), age(age), world(world)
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
    position_x = x;
}
void Organism::SetY(int y)
{
    position_y = y;
}
