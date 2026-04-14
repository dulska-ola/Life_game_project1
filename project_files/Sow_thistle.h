#pragma once
#include "Plant.h"
#include <iostream>

class Sow_thistle : public Plant
{
public:
    Sow_thistle(int position_x, int position_y, int age, World *world);
    Organism *newOrgBorn(int x, int y) override;
    char draw() override;
    void action() override;
    std::string getName();
    ~Sow_thistle() = default;
};