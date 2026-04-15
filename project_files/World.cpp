#include <iostream>
#include <string>
#include <cstdlib>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <Windows.h>
#include "World.h"
#include "Organism.h"
#include "Wolf.h"
#include "Sheep.h"
#include "Grass.h"
#include "Fox.h"
#include "Antelope.h"
#include "Turtle.h"
#include "Sow_thistle.h"
#include "Guarana.h"
#include "Belladonna.h"
#include "Sosnowsky.h"
#include "CyberSheep.h"
#include "Human.h"

using namespace std;
// bedzie trzeba dodac wpisywanie organismow do vectora, na razie nie mamy jeszcze zbytnio jak sie do nich odniesc
// uzupelnienie makeTurn, na razie nie mamy klasy human wiec tez nie mamy do czego sie odniesc

bool whoIsOlder(Organism *a, Organism *b)
{
    if (a->getInitiative() != b->getInitiative())
    {
        return a->getInitiative() > b->getInitiative();
    }
    return a->getAge() > b->getAge();
}

World::World(int world_width, int world_height) : world_width(world_width), world_height(world_height)
{
}
int World::getWidth()
{
    return world_width;
}
int World::getHeight()
{
    return world_height;
}
string getAnsiColor(int code) {
    switch (code) {
        case 2:  return "\033[32m"; // Ciemnozielony (Żółw)
        case 4:  return "\033[31m"; // Ciemnoczerwony (Lis)
        case 5:  return "\033[35m"; // Magenta (Wilcza Jagoda)
        case 6:  return "\033[33m"; // Brązowy / Ciemnożółty (Zwierzęta)
        case 9:  return "\033[94m"; // Jasnoniebieski (Cyber-Owca)
        case 10: return "\033[92m"; // Jasnozielony (Trawa/Rośliny)
        case 11: return "\033[96m"; // Jasny cyjan (Człowiek)
        case 12: return "\033[91m"; // Jasnoczerwony (Barszcz)
        case 14: return "\033[93m"; // Żółty (Superman)
        default: return "\033[0m";  // Reset do domyślnego koloru konsoli
    }
}
void World::drawWorld()
{
    string game_board="";
    string resetColor = "\033[0m";
    for (int i = 0; i < world_height; i++)
    {
        for (int j = 0; j < world_width; j++)
        {
            if ((i == 0 && j == 0) || (i == 0 && j == world_width - 1) ||
                (i == world_height - 1 && j == 0) || (i == world_height - 1 && j == world_width - 1))
            {
                game_board += "+";
            }
            else if (i == 0 || i == world_height - 1)
            {
                game_board += "-";
            }
            else if (j == 0 || j == world_width - 1)
            {
                game_board += "|";
            }
            else
            {
                bool drawn = false;
                for (int k = 0; k < organisms.size(); k++)
                {
                    if (organisms[k]->GetX() == j && organisms[k]->GetY() == i && organisms[k]->getAliveStatus())
                    {
                        game_board += getAnsiColor(organisms[k]->getColor());
                        game_board += organisms[k]->draw();
                        game_board += resetColor;                       
                        drawn = true;
                        break;
                    }
                }
                if (!drawn)
                {
                    game_board += " ";
                }
            }
        }
        game_board += "\n";
    }
    system("cls");
    cout<<"Game of life by Aleksandra Dulska s208030"<<endl;
    cout<<game_board;
    cout << "~~~~~~~Game updates~~~~~~~" << endl;
    for (int i = 0; i < comments.size(); i++)
    {
        cout << "~~" << comments[i] << "~~" << endl;
    }
}
void World::makeTurn()
{
    sort(organisms.begin(), organisms.end(), whoIsOlder);
    int organismsCountBefore = organisms.size();
    for (int i = 0; i < organismsCountBefore; i++)
    {
        if (organisms[i]->getAliveStatus())
        {
            organisms[i]->getOlder();
            organisms[i]->action();
        }
    }
    for (int i = 0; i < organisms.size(); i++)
    {
        if (!organisms[i]->getAliveStatus())
        {
            delete organisms[i];
            organisms.erase(organisms.begin() + i);
            i--;
        }
    }
}
bool World::GameOverCom()
{
    for (int i = 0; i < organisms.size(); i++)
    {
        if (organisms[i]->getName() == "Human")
        {
            return false;
        }
    }
    addcomment("~~~~GAME OVER~~~~");
    return true;
}
void World::addOrganism(Organism *organism)
{
    organisms.push_back(organism);
}
Organism *World::getOrganismPossition(int x, int y)
{
    for (int i = 0; i < organisms.size(); i++)
    {
        if (organisms[i]->GetX() == x && organisms[i]->GetY() == y && organisms[i]->getAliveStatus())
        {
            return organisms[i];
        }
    }
    return nullptr;
}
void World::addcomment(string com)
{
    comments.push_back(com);
    if (comments.size() > 7)
    {
        comments.erase(comments.begin());
    }
}
void World::getRandomFreePositions(int &randX, int &randY)
{
    do
    {
        randX = (rand() % (world_width - 2)) + 1;
        randY = (rand() % (world_height - 2)) + 1;
    } while (getOrganismPossition(randX, randY) != nullptr);
}
void World::spawnOrganisms()
{
    int randX, randY;
    getRandomFreePositions(randX, randY);

    int wolves = (rand() % 4) + 1;
    for (int i = 0; i < wolves; i++)
    {
        getRandomFreePositions(randX, randY);
        addOrganism(new Wolf(randX, randY, this));
    }
    int sheeps = (rand() % 5) + 1;
    for (int i = 0; i < sheeps; i++)
    {
        getRandomFreePositions(randX, randY);
        addOrganism(new Sheep(randX, randY, this));
    }
    int grass = (rand() % 11) + 10;
    for (int i = 0; i < grass; i++)
    {
        getRandomFreePositions(randX, randY);
        addOrganism(new Grass(randX, randY, 0, this));
    }
    int thistles = (rand() % 5) + 1;
    for (int i = 0; i < thistles; i++)
    {
        getRandomFreePositions(randX, randY);
        addOrganism(new Sow_thistle(randX, randY, 0, this));
    }
    int guarans = (rand() % 4) + 1;
    for (int i = 0; i < guarans; i++)
    {
        getRandomFreePositions(randX, randY);
        addOrganism(new Guarana(randX, randY, 0, this));
    }
    int bella = (rand() % 2) + 1;
    for (int i = 0; i < bella; i++)
    {
        getRandomFreePositions(randX, randY);
        addOrganism(new Belladonna(randX, randY, 0, this));
    }
    int sosnowskys = (rand() % 2) + 1;
    for (int i = 0; i < sosnowskys; i++)
    {
        getRandomFreePositions(randX, randY);
        addOrganism(new Sosnowsky(randX, randY, 0, this));
    }
    int cybers = (rand() % 2) + 1;
    for (int i = 0; i < cybers; i++)
    {
        getRandomFreePositions(randX, randY);
        addOrganism(new CyberSheep(randX, randY, this));
    }
    int foxes = (rand() % 3) + 1;
    for (int i = 0; i < foxes; i++)
    {
        getRandomFreePositions(randX, randY);
        addOrganism(new Fox(randX, randY, this));
    }
    int antelopes = (rand() % 3) + 1;
    for (int i = 0; i < antelopes; i++)
    {
        getRandomFreePositions(randX, randY);
        addOrganism(new Antelope(randX, randY, this));
    }
    int turtles = (rand() % 3) + 1;
    for (int i = 0; i < turtles; i++)
    {
        getRandomFreePositions(randX, randY);
        addOrganism(new Turtle(randX, randY, this));
    }
}
int World::getSpeciesNumber(string speciesName)
{
    int sum = 0;
    for (int i = 0; i < organisms.size(); i++)
    {
        if (organisms[i]->getName() == speciesName)
        {
            sum++;
        }
    }
    return sum;
}
vector<Organism *> World::getOrganisms()
{
    return organisms;
}

World::~World()
{
    // memory deallocation
    for (int i = 0; i < organisms.size(); i++)
    {
        delete organisms[i];
    }
    organisms.clear();
}

void World::saveToFile(string fileName)
{
    ofstream file(fileName);
    if (!file.is_open())
    {
        addcomment("Couldnt open the file");
        return;
    }
    file << world_width << "  " << world_height << "  " << endl;
    for (int i = 0; i < organisms.size(); i++)
    {
        Organism *organ = organisms[i];
        if (organ->getAliveStatus() == true)
        {
            file << organ->getName() << " " << organ->GetX() << " " << organ->GetY() << " " << organ->getStrength() << " " << organ->getAge();
            if (organ->getName() == "Human")
            {
                file << " " << ((Human *)organ)->getPurificationState();
            }
            file << endl;
        }
    }
    file.close();
    addcomment("Game state saved to " + fileName);
}
void World::loadFromFile(string fileName){
    ifstream file(fileName);
    if (!file.is_open())
    {
        addcomment("Couldnt open the file");
        return;
    }
    for (int i = 0; i < organisms.size(); i++) {
        delete organisms[i];
    }
    organisms.clear();
    int newWidth, newHeight;
    file >> newWidth >> newHeight;
    string name;
    int x, y, strength, age;
    while (file >> name >> x >> y >> strength >> age) {
        Organism* newOrg = nullptr;
        if (name == "Wolf") newOrg = new Wolf(x, y,this);
        else if (name == "Sheep") newOrg = new Sheep(x, y, this);
        else if (name == "Fox") newOrg = new Fox(x, y,this);
        else if (name == "Turtle") newOrg = new Turtle(x, y, this);
        else if (name == "Antelope") newOrg = new Antelope(x, y,this);
        else if (name == "CyberSheep") newOrg = new CyberSheep(x, y, this);
        else if (name == "Grass") newOrg = new Grass(x, y, age, this);
        else if (name == "Sow_thistle") newOrg = new Sow_thistle(x, y, age, this);
        else if (name == "Guarana") newOrg = new Guarana(x, y, age, this);
        else if (name == "Belladonna") newOrg = new Belladonna(x, y, age, this);
        else if (name == "Sosnowsky") newOrg = new Sosnowsky(x, y, age, this);
        else if (name == "Human") {
            int purificationCooling;
            file>>purificationCooling;
            newOrg = new Human(x, y, age, this);
            ((Human*)newOrg)->setPurificationState(purificationCooling);
        }
        if (newOrg != nullptr) {
            newOrg->setStrength(strength); // Przywracamy mu zapisaną siłę
            addOrganism(newOrg);
        }
    }
    file.close();
    addcomment("Game loaded from " + fileName);
}