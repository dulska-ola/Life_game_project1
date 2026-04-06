#include <iostream>
#include "Wolf.h"
using namespace std;

Wolf::Wolf(int position_x, int position_y, World *world) : Animal(9, 5, position_x, position_y, 0, world) {}

void Wolf::draw()
{
    cout << "W";
}
void Wolf::action() {}
void Wolf::collision() {}
