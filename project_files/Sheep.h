#pragma once
#include <iostream>
#include "Organism.h"
#include "Animal.h"
#define SheepDefaultColor 15

class Sheep : public Animal
{
public:
    Sheep(int x, int y, World *world);
    Organism *newOrgBorn(int x, int y) override;
    char draw() override;
    std::string getName();
    ~Sheep() = default;
    int getColor() override { return SheepDefaultColor; }
};
