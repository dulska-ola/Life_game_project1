#pragma once
#include <iostream>
#include <string>
#include <Windows.h>
#include "Animal.h"

class Human : public Animal
{
protected:
    char direction;
    int purificationState;
public:
    Human(int position_x, int position_y, int age, World *world);
    void action() override;
    void setDirection(char direction);
    std::string getName();
    int getPurificationState();
    void setPurificationState(int x);
    char draw() override;
    Organism *newOrgBorn(int x, int y) override;
    int getColor() override;
    ~Human() = default;
};
