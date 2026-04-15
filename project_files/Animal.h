#pragma once
#include <iostream>
#include <string>
#include <Windows.h>
#include "Organism.h"

class Animal : public Organism
{
public:
    Animal(int strength, int initiative, int position_x, int position_y, int age, World *world);
    void checkingPossitions(int finalX, int finalY);
    std::string getName()=0;
    void collision(Organism* attackedOrg) override;
    ~Animal() = default;
    void action() override;
    bool isAnimal() override { return true; }
    int getColor() override { return 6; }
};