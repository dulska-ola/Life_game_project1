#pragma once
#include <iostream>
#include <string>
#include "Animal.h"

class Wolf : public Animal
{
public:
    Wolf(int position_x, int position_y, World *world);
    char draw() override;
    std::string getName();
    Organism *newOrgBorn(int x, int y) override;
    ~Wolf() = default;
};