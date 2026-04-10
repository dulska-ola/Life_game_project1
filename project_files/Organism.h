#pragma once
#include <iostream>

class World;

class Organism
{
protected:
    int strength;
    int initiative;
    int position_x, position_y;
    int age;
    World *world;

public:
    Organism(int strength, int initiative, int position_x, int position_y, int age, World *world);
    virtual void action() = 0;
    virtual void collision() = 0;
    virtual char draw() = 0;
    int GetX();
    int GetY();
    void SetX(int x);
    void SetY(int y);
    virtual ~Organism() = default;
};