#pragma once
#include "Plant.h"
#include <iostream>

class Guarana : public Plant
{
public:
    Guarana(int position_x, int position_y, int age, World *world);
    Organism *newOrgBorn(int x, int y) override;
    char draw() override;
    std::string getName();
    ~Guarana() = default;
};