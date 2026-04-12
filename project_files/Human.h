#pragma once
#include <iostream>
#include <string>
#include "Animal.h"

class Human : public Animal
{
protected:
    char direction;

public:
    Human(int position_x, int position_y, int age, World *world);
    void action() override;
    void setDirection(char direction);
    std::string getName();
    char draw() override;
    ~Human() = default;
};
