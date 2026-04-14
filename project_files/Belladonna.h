#pragma once
#include "Plant.h"
#include <iostream>

class Belladonna : public Plant
{
public:
    Belladonna(int position_x, int position_y, int age, World *world);
    Organism *newOrgBorn(int x, int y) override;
    char draw() override;
    std::string getName();
    ~Belladonna() = default;
};