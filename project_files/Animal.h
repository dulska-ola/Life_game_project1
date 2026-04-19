#pragma once
#include <iostream>
#include <string>
#include <Windows.h>
#include "Organism.h"
#define AnimalDefaultColor 6 // brązowy

class Animal : public Organism
{
public:
    Animal(int strength, int initiative, int position_x, int position_y, int age, World *world);
    void checkingPossitions(int finalX, int finalY);
    std::string getName() = 0;
    void collision(Organism *attackedOrg) override;
    ~Animal() = default;
    void action() override;
    bool isAnimal() override { return true; }
    int getColor() override { return AnimalDefaultColor; }
    void handleBreeding(Organism *other);
    void AntelopeRunaway(Organism *other);
    void TurtleContra(Organism *other);
    void Belladonna_Sosnowsky_terminators(Organism *other);
    void HandleFights_Guarana(Organism *other);
};