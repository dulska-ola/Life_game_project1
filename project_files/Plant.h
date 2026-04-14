#pragma once
#include <iostream>
#include "Organism.h"

class Plant : public Organism
{

public:
    int spreadProbabillity;
    Plant(int strength, int position_x, int position_y, int age, World *world);
    void action() override;
    void collision(Organism *attackedOrg) override;
    ~Plant() = default;
};