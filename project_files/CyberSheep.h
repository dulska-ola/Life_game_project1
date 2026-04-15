#pragma once
#include <iostream>
#include "Organism.h"
#include "Animal.h"
#include <Windows.h>

class CyberSheep : public Animal
{
public:
    CyberSheep(int x, int y, World *world);
    Organism *newOrgBorn(int x, int y) override;
    char draw() override;
    std::string getName();
    void action() override;
    void collision(Organism* other) override;
    ~CyberSheep()=default;
    int getColor() override { return 9; }
};
