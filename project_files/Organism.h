#pragma once
#include <iostream>
#include <string>
#include <Windows.h>
#define DefaultOrganismColor 15

class World;

class Organism
{
protected:
    int strength;
    int initiative;
    int position_x, position_y;
    int oldX, oldY;
    int age;
    bool isAlive;
    World *world;

public:
    Organism(int strength, int initiative, int position_x, int position_y, int age, World *world);
    virtual void action() = 0;
    virtual void collision(Organism *attackedOrg) = 0;
    virtual char draw() = 0;
    virtual std::string getName() = 0;
    bool FindFreeAdjacentSpot(int &newX, int &newY);
    virtual Organism *newOrgBorn(int x, int y) = 0;
    int GetX(), GetOldX();
    int GetY(), GetOldY();
    void SetX(int x), SetOldX(int x);
    void SetY(int y), SetOldY(int y);
    bool getAliveStatus();
    int getStrength();
    void setStrength(int x);
    int getInitiative();
    int getAge();
    void kill();
    void getOlder();
    virtual bool isAnimal() { return false; }
    virtual int getColor() { return DefaultOrganismColor; }
    virtual ~Organism() = default;
};