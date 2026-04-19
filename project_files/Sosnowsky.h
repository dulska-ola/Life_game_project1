#pragma once
#include "Plant.h"
#include <iostream>
#include <Windows.h>
#define SosnowskyDefaultColor 12


class Sosnowsky : public Plant
{
public:
    Sosnowsky(int position_x, int position_y, int age, World *world);
    Organism *newOrgBorn(int x, int y) override;
    char draw() override;
    std::string getName();
    void action() override;
    ~Sosnowsky() = default;
    int getColor() override { return SosnowskyDefaultColor; }
    void killAllAnimalsAround();
};