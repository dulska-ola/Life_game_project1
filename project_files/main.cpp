#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>
#include <cstdlib>
#include "World.h"
#include "Wolf.h"
#include "Human.h"
using namespace std;

bool handleInput(Human *human, bool butDidYouDie)
{
    char key = _getch();
    if (key == 'q' || key == 'Q')
    {
        return false;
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
    World myWorld(60, 20);
    Wolf *wolf = new Wolf(30, 10, &myWorld);
    Human *human = new Human(10, 10, 0, &myWorld);
    myWorld.addOrganism(wolf);
    myWorld.addOrganism(human);
    bool isHumanDead = false;
    isHumanDead = myWorld.GameOverCom();
    while (true)
    {
        myWorld.drawWorld();
        if (!handleInput(human, isHumanDead))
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