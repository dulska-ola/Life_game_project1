#pragma once
#include <iostream>
#include "Animal.h"

class Human : public Animal
{
public:
    Human(int strength, int initiative, int position_x, int position_y, int age, World *world);
    void action() override;
    char draw() override;
    ~Human() = default;
};
