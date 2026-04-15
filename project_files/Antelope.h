#pragma once
#include <iostream>
#include "Organism.h"
#include "Animal.h"

class Antelope : public Animal
{
public:
    Antelope(int x, int y, World *world);
    Organism *newOrgBorn(int x, int y) override;
    char draw() override;
    void action() override;
    std::string getName();
    void collision(Organism* attackedOrg) override;
    ~Antelope()=default;
    int getColor() override { return 4; }
};
