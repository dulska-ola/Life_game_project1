#include <iostream>
#include "Organism.h"
#include "World.h"

Organism::Organism(int strength, int initiative, int position_x, int position_y, int age, World *world) : strength(strength), initiative(initiative), position_x(position_x), position_y(position_y), age(age), isAlive(true), world(world)
{
}
int Organism::GetX()
{
    return position_x;
}
int Organism::GetY()
{
    return position_y;
}
void Organism::SetX(int x)
{
    if (x >= 1 && x <= world->getWidth() - 2)
    {
        position_x = x;
    }
}
void Organism::SetY(int y)
{
    if (y >= 1 && y <= world->getHeight() - 2)
    {
        position_y = y;
    }
}
int Organism::GetOldX()
{
    return oldX;
}
int Organism::GetOldY()
{
    return oldY;
}
void Organism::SetOldX(int x)
{
    if (x >= 1 && x <= world->getWidth() - 2)
    {
        oldX = x;
    }
}
void Organism::SetOldY(int y)
{
    if (y >= 1 && y <= world->getHeight() - 2)
    {
        oldY = y;
    }
}
bool Organism::getAliveStatus()
{
    return isAlive;
}
void Organism::kill()
{
    isAlive = false;
}
int Organism::getStrength()
{
    return strength;
}
void Organism::setStrength(int x){
    strength = x;
}
int Organism::getInitiative(){
    return initiative;
}
int Organism::getAge(){
    return age;
}
void Organism::getOlder(){
    age++;
}
bool Organism::FindFreeAdjacentSpot(int& newX, int& newY){

    int dx[] = {-1, 0, 1, -1, 1, -1, 0, 1};
    int dy[] = {-1, -1, -1, 0, 0, 1, 1, 1};

    int startIndex = rand() % 8;

    for(int i =0;i<8;i++){
        int indexOfCheckedPos = (indexOfCheckedPos+i) % 8;
        int checkedX = this->GetX() + dx[indexOfCheckedPos];
        int checkedY = this->GetY() + dy[indexOfCheckedPos];

        if(checkedX>0 && checkedX<world->getWidth()-1 && checkedY>0 && checkedY<world->getHeight()-1){
            if (world->getOrganismPossition(checkedX,checkedY)==nullptr){
                newX=checkedX;
                newY=checkedY;
                return true;
            }
        }
    }
    return false;
}
void Organism::collision(Organism *attackedOrg)
{}
