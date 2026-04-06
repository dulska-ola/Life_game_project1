#include <iostream>
#include <cstdlib>
#include "Wolf.h"
using namespace std;

Wolf::Wolf(int position_x, int position_y, World *world) : Animal(9, 5, position_x, position_y, 0, world) {}

void Wolf::draw()
{
    cout << "W";
}
void Wolf::action()
{
    int direction = rand() % 4;
    if (direction == 0)
    {
        SetX(GetX() + 1);
    }
    else if (direction == 1)
    {
        SetX(GetX() - 1);
    }
    else if (direction == 2)
    {
        SetY(GetY() + 1);
    }
    else if (direction == 3)
    {
        SetY(GetY() - 1);
    }
}
void Wolf::collision() {}
