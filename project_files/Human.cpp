#include <iostream>
#include <cstdlib>
#include <string>
#include <Windows.h>
#include "Organism.h"
#include "Human.h"
#include "World.h"
#define HumanStrength 5
#define HumanInitiative 4
#define PurificationProcess 10  //5 turns active and 5 turns of cooldown
#define PurificationEffectLength 5
#define SupermanColor 14
#define HumanColor 11
Human::Human(int position_x, int position_y, int age, World *world) : Animal(HumanStrength, HumanInitiative, position_x, position_y, age, world) {
    this->purificationState =0;
}

char Human::draw()
{
    return 'H';
}
void Human::setDirection(char dir)
{
    direction = dir;
}
std::string Human::getName()
{
    return "Human";
}
void Human::HandleSupermanAura(){
    int nowX = this->GetX();
        int nowY = this->GetY();

        int dx[] = {-1, 0, 1, -1, 1, -1, 0, 1};
        int dy[] = {-1, -1, -1, 0, 0, 1, 1, 1};
        //8 because we are checnik 8 directions(with diagonals)
        for (int i = 0; i < 8; i++)
        {
            int checkX = nowX + dx[i];
            int checkY = nowY + dy[i];

            Organism *neighbour = world->getOrganismPossition(checkX, checkY);
            if (neighbour != nullptr)
            {
                world->addcomment(neighbour->getName() + " KILLED BY SUPERMAN(not enough aura)");
                neighbour->kill();
            }
        }
}
void Human::PurificationActivation(){
    if ((direction == 'p' || direction == 'P'))
    {
        if (purificationState == 0)
        {
            purificationState = PurificationProcess; // 5 tur działania + 5 tur ładowania
            world->addcomment("SUPERMAN MODE ACTIVATED!");
        }
        else
        {
            world->addcomment("Purification is on cooldown! Wait " + std::to_string(purificationState) + " turns.");
        }
        direction = ' ';
    }
}
void Human::action()
{
    PurificationActivation();

    int finalX = GetX();
    int finalY = GetY();
    if (direction == 'w' || direction == 'W')
    {
        finalY--;
    }
    else if (direction == 's' || direction == 'S')
    {
        finalY++;
    }
    else if (direction == 'a' || direction == 'A')
    {
        finalX--;
    }
    else if (direction == 'd' || direction == 'D')
    {
        finalX++;
    }
    direction = ' ';
    checkingPossitions(finalX, finalY);

    if (purificationState >= PurificationEffectLength)
    {
       HandleSupermanAura();
    }
    if (purificationState > 0)
    {
        purificationState--;
    }
}
Organism *Human::newOrgBorn(int babyX, int babyY)
{
    return nullptr;
}
int Human::getPurificationState(){
    return purificationState;
}
void Human::setPurificationState(int x){
    purificationState=x;
}
int Human::getColor(){
    if(this->purificationState >=PurificationEffectLength){
        return SupermanColor;
    }
    return HumanColor;
}
