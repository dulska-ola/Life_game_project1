#include <iostream>
#include <string>
#include "Organism.h"
#include "Plant.h"
#include "Sosnowsky.h"
#include "World.h"
using namespace std;
#define SosnowskyStrength 10

Sosnowsky::Sosnowsky(int position_x, int position_y, int age, World *world) : Plant(SosnowskyStrength, position_x, position_y, 0, world) {}
char Sosnowsky::draw()
{
    return '$';
}
string Sosnowsky::getName()
{
    return "Sosnowsky";
}
Organism *Sosnowsky::newOrgBorn(int babyX, int babyY)
{
    return new Sosnowsky(babyX, babyY, 0, this->world);
}
void Sosnowsky::killAllAnimalsAround()
{
    int nowX = this->GetX();
    int nowY = this->GetY();

    int dx[] = {-1, 0, 1, -1, 1, -1, 0, 1};
    int dy[] = {-1, -1, -1, 0, 0, 1, 1, 1};

    for (int i = 0; i < 8; i++)
    {
        int checkX = nowX + dx[i];
        int checkY = nowY + dy[i];

        Organism *neighbour = world->getOrganismPossition(checkX, checkY);
        if (neighbour != nullptr)
        {
            if (neighbour->isAnimal() == true && neighbour->getName() != "CyberSheep")
            {
                world->addcomment(neighbour->getName() + " KILLED BY SOSNOWSKY (Liked Sosnowskies personal space too much)");
                neighbour->kill();
            }
        }
    }
}
void Sosnowsky::action()
{
    killAllAnimalsAround();
    Plant::action();
}
