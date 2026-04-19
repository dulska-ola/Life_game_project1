#pragma once
#include <iostream>
#include "Organism.h"
#include "Animal.h"
#define AntelopeDefaultColor 4

class Antelope : public Animal
{
public:
    Antelope(int x, int y, World *world);
    Organism *newOrgBorn(int x, int y) override;
    char draw() override;
    void action() override;
    std::string getName();
    void collision(Organism *attackedOrg) override;
    ~Antelope() = default;
    int getColor() override { return AntelopeDefaultColor; }
};
