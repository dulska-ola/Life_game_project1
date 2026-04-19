#include <iostream>
#include "Animal.h"
#include "Turtle.h"
#include "World.h"
using namespace std;
#define TurtleStrength 2
#define TurtleInitiative 1

Turtle::Turtle(int x, int y, World *world) : Animal(TurtleStrength, TurtleInitiative, x, y,0, world) {}
char Turtle::draw()
{
    return 'T';
}
string Turtle::getName()
{
    return "Turtle";
}
Organism *Turtle::newOrgBorn(int x, int y)
{
    return new Turtle(x, y, this->world);
}
void Turtle::action(){
    int moving = rand() % 4;    //turtle has 75% probability of staying in one place
    if(moving==0){
        Animal::action();
    }
    else{
        return;
    }
}