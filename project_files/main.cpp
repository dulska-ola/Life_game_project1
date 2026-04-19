#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>
#include <cstdlib>
#include "World.h"
#include "Wolf.h"
#include "Human.h"
using namespace std;

bool handleInput(Human *&human, bool butDidYouDie, World *world)
{
    int key = _getch();
    if (key == 224 || key == 0)
    {
        key = _getch();
        if (key == 72)
            key = 'w';
        else if (key == 80)
            key = 's';
        else if (key == 75)
            key = 'a';
        else if (key == 77)
            key = 'd';
    }
    if (key == 'q' || key == 'Q')
    {
        return false;
    }
    if (key == 'k' || key == 'K')
    {
        world->saveToFile("savegame.txt");
    }
    if (key == 'l' || key == 'L')
    {
        world->loadFromFile("savegame.txt");

        vector<Organism *> organisms = world->getOrganisms();
        for (int i = 0; i < organisms.size(); i++)
        {
            if (organisms[i]->getName() == "Human")
            {
                human = (Human *)organisms[i];
                break;
            }
        }
    }
    if (!butDidYouDie)
    {
        human->setDirection(key);
    }
    return true;
}
int main()
{
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);

    srand(time(NULL));
    World myWorld(80, 20);
    int humanX, humanY;
    myWorld.getRandomFreePositions(humanX, humanY);
    Human *human = new Human(humanX, humanY, 0, &myWorld);
    myWorld.addOrganism(human);
    myWorld.spawnOrganisms();
    bool isHumanDead = false;
    isHumanDead = myWorld.GameOverCom();
    while (true)
    {
        myWorld.drawWorld();
        if (!handleInput(human, isHumanDead, &myWorld))
        {
            break;
        }
        myWorld.makeTurn();
        if (isHumanDead == false)
        {
            isHumanDead = myWorld.GameOverCom();
        }
    }
    myWorld.drawWorld();
    return 0;
}