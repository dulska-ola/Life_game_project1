#include <iostream>
#include <vector>
#include "Animal.h"
#include "CyberSheep.h"
#include "World.h"
using namespace std;
#define CybersheepStrength 11
#define CybersheepInitiative 4
#define min_distance_n 200

CyberSheep::CyberSheep(int x, int y, World *world) : Animal(CybersheepStrength, CybersheepInitiative, x, y, 0, world) {}
char CyberSheep::draw()
{
    return 'C';
}
string CyberSheep::getName()
{
    return "CyberSheep";
}
Organism *CyberSheep::newOrgBorn(int x, int y)
{
    return new CyberSheep(x, y, this->world);
}
Organism *CyberSheep::findNearestSosnowsky()
{
    Organism *nearest = nullptr;
    int minDistance = min_distance_n;
    int CyberX = this->GetX();
    int CyberY = this->GetY();
    vector<Organism *> allOrganisms = world->getOrganisms();
    for (int i = 0; i < allOrganisms.size(); i++)
    {
        Organism *broski = allOrganisms[i];
        if (broski->getName() == "Sosnowsky" && broski->getAliveStatus() == true)
        {
            int distance = abs(broski->GetX() - CyberX) + abs(broski->GetY() - CyberY);
            if (distance < minDistance)
            {
                minDistance = distance;
                nearest = broski;
            }
        }
    }
    return nearest;
}
void CyberSheep::action()
{
    int CyberX = this->GetX();
    int CyberY = this->GetY();

    Organism *findSosnowsky = findNearestSosnowsky();

    if (findSosnowsky != nullptr)
    {
        int targetX = CyberX;
        int targetY = CyberY;
        if (CyberX < findSosnowsky->GetX())
        {
            targetX++;
        }
        else if (CyberX > findSosnowsky->GetX())
        {
            targetX--;
        }
        else if (CyberY < findSosnowsky->GetY())
        {
            targetY++;
        }
        else if (CyberY > findSosnowsky->GetY())
        {
            targetY--;
        }
        checkingPossitions(targetX, targetY);
    }
    else
    {
        Animal::action();
    }
}
void CyberSheep::collision(Organism *other)
{
    if (other->getName() == "Sosnowsky")
    {
        world->addcomment("CYBERSHEEPS MISSION ACCOMPLISHED, SOSNOWSKY WENT DOWN");

        int targetX = other->GetX();
        int targetY = other->GetY();

        other->kill();

        this->SetX(targetX);
        this->SetY(targetY);
    }
    else
    {
        Animal::collision(other);
    }
}