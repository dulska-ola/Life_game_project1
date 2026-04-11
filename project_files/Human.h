#pragma once
#include <iostream>
#include "Animal.h"

class Human : public Animal
{
protected:
    char direction;

public:
    Human(int position_x, int position_y, int age, World *world);
    void action() override;
    void collision() override;
    void setDirection(char direction);
    char draw() override;
    ~Human() = default;
};
