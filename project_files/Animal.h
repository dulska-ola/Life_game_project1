#pragma once
#include <iostream>
#include <string>
#include "Organism.h"

class Animal : public Organism
{
public:
    Animal(int strength, int initiative, int position_x, int position_y, int age, World *world);
    void checkingPossitions(int finalX, int finalY);
    std::string getName()=0;
    void collision(Organism* attackedOrg) override;
    virtual Organism* newOrgBorn(int x, int y) =0;
    ~Animal() = default;
    void action() override;
};