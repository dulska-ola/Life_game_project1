#include <iostream>
#include <ctime>
#include "World.h"
#include "Wolf.h"
using namespace std;

int main()
{
    World myWorld(60, 20);
    Wolf *wolf = new Wolf(30, 10, &myWorld);
    myWorld.addOrganism(wolf);
    while (true)
    {
        myWorld.drawWorld();
        myWorld.makeTurn();
        cin.get();
    }
    return 0;
}