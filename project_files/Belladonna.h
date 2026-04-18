#pragma once
#include "Plant.h"
#include <iostream>
#include <Windows.h>
#define BelladonnaDefaultColor 5

class Belladonna : public Plant
{
public:
    Belladonna(int position_x, int position_y, int age, World *world);
    Organism *newOrgBorn(int x, int y) override;
    char draw() override;
    std::string getName();
    ~Belladonna() = default;
    int getColor() override { return BelladonnaDefaultColor; }
};