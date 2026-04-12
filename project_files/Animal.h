#pragma once
#include <iostream>
#include "Organism.h"

class Animal : public Organism
{
public:
    Animal(int strength, int initiative, int position_x, int position_y, int age, World *world);
    void checkingPossitions(int finalX, int finalY);
    ~Animal() = default;
    void action() override;
};