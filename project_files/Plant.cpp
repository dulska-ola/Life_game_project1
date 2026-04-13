#include <iostream>
#include "Organism.h"
#include "Plant.h"
#include "World.h"

Plant::Plant(int strength, int position_x, int position_y, int age, World *world) : Organism(strength, 0, position_x, position_y, age, world)
{
}
void Plant::action(){
    if (this->getAge() < 3) return;
    int spreadChance = rand() % 40;
    if(spreadChance==0){
        int newX = this->GetX();
        int newY = this->GetY();

        if(this->orgMultiplication(newX,newY)){
            Organism* babyPlant = this->newOrgBorn(newX,newY);
            this->world->addOrganism(babyPlant);
        }
    }
}
void Plant::collision(Organism *attackedOrg){}