#include <iostream>
#include "World.h"
#include "Wolf.h"
using namespace std;

int main()
{
    World myWorld(60, 20);
    Wolf *wolf = new Wolf(30, 10, &myWorld);
    myWorld.addOrganism(wolf);
    myWorld.drawWorld();
    cin.get();
    return 0;
}