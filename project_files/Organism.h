#pragma once
#include <iostream>
#include <string>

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
    virtual void collision(Organism *attackedOrg)=0;
    virtual char draw() = 0;
    virtual std::string getName()=0;
    bool orgMultiplication(int& newX, int& newY);
    virtual Organism* newOrgBorn(int x, int y) = 0;
    int GetX();
    int GetY();
    void SetX(int x);
    void SetY(int y);
    bool getAliveStatus();
    int getStrength();
    int getInitiative();
    int getAge();
    void kill();
    void getOlder();

    virtual ~Organism() = default;
};