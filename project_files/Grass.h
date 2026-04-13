#pragma once
#include "Plant.h"
#include <iostream>

class Grass : public Plant
{
public:
    Grass(int position_x, int position_y, int age, World *world);
    Organism *newOrgBorn(int x, int y) override;
    char draw() override;
    std::string getName();
    ~Grass() = default;
};