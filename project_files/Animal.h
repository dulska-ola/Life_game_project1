#pragma once
#include <iostream>
#include "Organism.h"

class Animal : public Organism
{
public:
    Animal(int strength, int initiative, int position_x, int position_y, int age, World *world);
    void action() override;
    void collision() override;
    ~Animal() = default;
};