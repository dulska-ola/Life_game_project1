#include <iostream>
#include "World.h"
using namespace std;

int main()
{
    World myWorld(60, 20);
    myWorld.drawWorld();
    cin.get();
    return 0;
}