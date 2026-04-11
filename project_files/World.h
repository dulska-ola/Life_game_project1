#pragma once
#include <iostream>
#include <vector>

class Organism;

class World
{
private:
    int world_width, world_height;
    std::vector<Organism *> organisms;

public:
    World(int world_width, int world_height);
    int getWidth(),getHeight();
    void drawWorld();
    void makeTurn();
    void addOrganism(Organism *organism);
    Organism* getOrganismPossition(int x, int y);
    ~World();
};
