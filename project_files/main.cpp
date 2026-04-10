#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>
#include "World.h"
#include "Wolf.h"
using namespace std;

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
    myWorld.addOrganism(wolf);
    while (true)
    {
        myWorld.drawWorld();
        myWorld.makeTurn();
        char key = _getch();
        if(key=='q' || key=='Q'){
            break;
        }
    }
    return 0;
}