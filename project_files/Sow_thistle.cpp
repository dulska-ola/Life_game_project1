#include <iostream>
#include "Organism.h"
#include "Plant.h"
#include "Sow_thistle.h"
#include "World.h"
using namespace std;

Sow_thistle::Sow_thistle(int position_x, int position_y, int age, World *world) : Plant(0, position_x, position_y, 0, world) {}
char Sow_thistle::draw()
{
    return ':';
}
string Sow_thistle::getName()
{
    return "Sow_thistle";
}
Organism *Sow_thistle::newOrgBorn(int babyX, int babyY)
{
    return new Sow_thistle(babyX, babyY, 0, this->world);
}
void Sow_thistle::action(){
    if (this->getAge() < 3) return;
    for (int i=0;i<3;i++){
        int spreadChance = rand() % 40;
        if(spreadChance==0){
            int newX = this->GetX();
            int newY = this->GetY();

            if(this->orgMultiplication(newX,newY)){
                Organism* babySowThistle = new Sow_thistle(newX,newY,0,world);
                world->addOrganism(babySowThistle);
            }
        }
    }
}