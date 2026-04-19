#pragma once
#include <iostream>
#include "Organism.h"
#include "Animal.h"
#include <Windows.h>
#define FoxDefaultColor 4

class Fox : public Animal
{
public:
    Fox(int x, int y, World *world);
    Organism *newOrgBorn(int x, int y) override;
    char draw() override;
    void action() override;
    std::string getName();
    ~Fox() = default;
    int getColor() override { return FoxDefaultColor; }
};
