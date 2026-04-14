#pragma once
#include "Plant.h"
#include <iostream>

class Sosnowsky : public Plant
{
public:
    Sosnowsky(int position_x, int position_y, int age, World *world);
    Organism *newOrgBorn(int x, int y) override;
    char draw() override;
    std::string getName();
    void action() override;
    ~Sosnowsky() = default;
};