#include <iostream>
#include "Animal.h"
#include "Turtle.h"
#include "World.h"
using namespace std;

Turtle::Turtle(int x, int y, World *world) : Animal(2, 1, x, y,0, world) {}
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
    int moving = rand() % 4;
    if(moving==0){
        Animal::action();
    }
    else{
        return;
    }
}