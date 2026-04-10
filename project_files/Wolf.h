#pragma once
#include <iostream>
#include "Animal.h"

class Wolf : public Animal
{
public:
    Wolf(int position_x, int position_y, World *world);
    void collision() override;
    char draw() override;
    ~Wolf() = default;
};