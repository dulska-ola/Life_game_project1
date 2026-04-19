#pragma once
#include <iostream>
#include "Organism.h"
#include "Animal.h"
#include <Windows.h>
#define TurtleDefaultColor 2

class Turtle : public Animal
{
public:
    Turtle(int x, int y, World *world);
    Organism *newOrgBorn(int x, int y) override;
    char draw() override;
    void action() override;
    std::string getName();
    ~Turtle() = default;
    int getColor() override { return TurtleDefaultColor; }
};
