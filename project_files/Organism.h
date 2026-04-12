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
    bool isAlive;
    World *world;

public:
    Organism(int strength, int initiative, int position_x, int position_y, int age, World *world);
    virtual void action() = 0;
    virtual void collision(Organism *attackedOrg);
    virtual char draw() = 0;
    int GetX();
    int GetY();
    void SetX(int x);
    void SetY(int y);
    bool getAliveStatus();
    int getStrength();
    void kill();
    virtual ~Organism() = default;
};