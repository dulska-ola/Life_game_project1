#pragma once
#include <iostream>
#include <vector>
#include <string>

class Organism;

class World
{
protected:
    int world_width, world_height;
    std::vector<Organism *> organisms;
    std::vector<std::string> comments;

public:
    World(int world_width, int world_height);
    int getWidth(),getHeight();
    void drawWorld();
    void makeTurn();
    void addOrganism(Organism *organism);
    void addcomment(std::string com);
    bool GameOverCom();
    void spawnOrganisms();
    int getSpeciesNumber(std::string speciesName);
    Organism* getOrganismPossition(int x, int y);
    void getRandomFreePositions(int& x, int& y);
    std::vector<Organism*> getOrganisms();
    ~World();

    void saveToFile(std::string filename);
    void loadFromFile(std::string filename);
};
