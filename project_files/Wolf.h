#pragma once
#include <iostream>
#include "Animal.h"

class Wolf : public Animal
{
public:
    Wolf(int position_x, int position_y, World *world);
    char draw() override;
    ~Wolf() = default;
};