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
/*spawnSpecificOrganism("Wolf", (rand() % 4) + 1);
    spawnSpecificOrganism("Sheep", (rand() % 5) + 1);
    spawnSpecificOrganism("Grass", (rand() % 11) + 10);
    spawnSpecificOrganism("Sow_thistle", (rand() % 5) + 1);
    spawnSpecificOrganism("Guarana", (rand() % 4) + 1);
    spawnSpecificOrganism("Belladonna", (rand() % 2) + 1);
    spawnSpecificOrganism("Sosnowsky", (rand() % 2) + 1);
    spawnSpecificOrganism("CyberSheep", (rand() % 2) + 1);
    spawnSpecificOrganism("Fox", (rand() % 3) + 1);
    spawnSpecificOrganism("Antelope", (rand() % 3) + 1);
    spawnSpecificOrganism("Turtle", (rand() % 3) + 1);*/

#define WolfAppearanceChance 4
#define SheepAppearanceChance 5
#define GrassAppearanceChance 11
#define SowThistleAppearanceChance 5
#define GuaranaAppearanceChance 4 
#define BelladonnaAppearanceChance 2
#define SosnowskyAppearanceChance 2
#define CyberSheepAppearanceChance 2
#define FoxAppearanceChance 3
#define AntelopeAppearanceChance 3
#define TurtleAppearanceChance 3

#define MaxNumberofCommentsOnScreen 7

using namespace std;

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
string getAnsiColor(int code)
{
    switch (code)
    {
    case 2:
        return "\033[32m"; // Ciemnozielony (Żółw)
    case 4:
        return "\033[31m"; // Ciemnoczerwony (Lis)
    case 5:
        return "\033[35m"; // Magenta (Belladonna)
    case 6:
        return "\033[33m"; // Brązowy / Ciemnożółty (Animals)
    case 9:
        return "\033[94m"; // Jasnoniebieski (Cyber Owca)
    case 10:
        return "\033[92m"; // Jasnozielony (Roślinki)
    case 11:
        return "\033[96m"; // Jasny cyjan (Human)
    case 12:
        return "\033[91m"; // Jasnoczerwony (Sosnowsky)
    case 14:
        return "\033[93m"; // Żółty (Superman)
    default:
        return "\033[0m"; // Reset do domyślnego koloru konsoli
    }
}
string World::prepareBoardBeforeDrawing(int j, int i)
{
    if ((i == 0 && j == 0) || (i == 0 && j == world_width - 1) ||
        (i == world_height - 1 && j == 0) || (i == world_height - 1 && j == world_width - 1))
    {
        return "+";
    }
    if (i == 0 || i == world_height - 1)
    {
        return "-";
    }
    if (j == 0 || j == world_width - 1)
    {
        return "|";
    }
    Organism *org = getOrganismPossition(j, i);
    if (org != nullptr && org->getAliveStatus() == true)
    {
        string resetColor = "\033[0m";
        return getAnsiColor(org->getColor()) + string(1, org->draw()) + resetColor;
    }
    return " ";
}
void World::drawWorld()
{
    string game_board = "";
    string resetColor = "\033[0m";
    for (int i = 0; i < world_height; i++)
    {
        for (int j = 0; j < world_width; j++)
        {
            game_board += prepareBoardBeforeDrawing(j, i);
        }
        game_board += "\n";
    }
    system("cls");
    cout << "Game of life by Aleksandra Dulska s208030" << endl;
    cout << game_board;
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
    if (comments.size() > MaxNumberofCommentsOnScreen)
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
Organism *World::createSpecificOrganism(string name, int x, int y, int age)
{
    if (name == "Wolf")
        return new Wolf(x, y, this);
    if (name == "Sheep")
        return new Sheep(x, y, this);
    if (name == "Fox")
        return new Fox(x, y, this);
    if (name == "Turtle")
        return new Turtle(x, y, this);
    if (name == "Antelope")
        return new Antelope(x, y, this);
    if (name == "CyberSheep")
        return new CyberSheep(x, y, this);
    if (name == "Grass")
        return new Grass(x, y, age, this);
    if (name == "Sow_thistle")
        return new Sow_thistle(x, y, age, this);
    if (name == "Guarana")
        return new Guarana(x, y, age, this);
    if (name == "Belladonna")
        return new Belladonna(x, y, age, this);
    if (name == "Sosnowsky")
        return new Sosnowsky(x, y, age, this);
    return nullptr;
}
void World::spawnSpecificOrganism(string name, int count)
{
    int randX, randY;
    for (int i = 0; i < count; i++)
    {
        getRandomFreePositions(randX, randY);
        Organism *newOrg = createSpecificOrganism(name, randX, randY, 0);
        if (newOrg != nullptr)
        {
            addOrganism(newOrg);
        }
    }
}
void World::spawnOrganisms()
{
    spawnSpecificOrganism("Wolf", (rand() % WolfAppearanceChance) + 1);
    spawnSpecificOrganism("Sheep", (rand() % SheepAppearanceChance) + 1);
    spawnSpecificOrganism("Grass", (rand() % GrassAppearanceChance) + 10);
    spawnSpecificOrganism("Sow_thistle", (rand() % SowThistleAppearanceChance) + 1);
    spawnSpecificOrganism("Guarana", (rand() % GuaranaAppearanceChance) + 1);
    spawnSpecificOrganism("Belladonna", (rand() % BelladonnaAppearanceChance) + 1);
    spawnSpecificOrganism("Sosnowsky", (rand() % SosnowskyAppearanceChance) + 1);
    spawnSpecificOrganism("CyberSheep", (rand() % CyberSheepAppearanceChance) + 1);
    spawnSpecificOrganism("Fox", (rand() % FoxAppearanceChance) + 1);
    spawnSpecificOrganism("Antelope", (rand() % AntelopeAppearanceChance) + 1);
    spawnSpecificOrganism("Turtle", (rand() % TurtleAppearanceChance) + 1);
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
void World::loadFromFile(string fileName)
{
    ifstream file(fileName);
    if (!file.is_open())
    {
        addcomment("Couldnt open the file");
        return;
    }

    for (int i = 0; i < organisms.size(); i++)
    {
        delete organisms[i];
    }
    organisms.clear();
    comments.clear();


    int newWidth, newHeight;
    file >> newWidth >> newHeight;
    string name;
    int x, y, strength, age;
    while (file >> name >> x >> y >> strength >> age)
    {
        Organism *newOrg = nullptr;
        if (name == "Human")
        {
            int purificationCooling;
            file >> purificationCooling;
            newOrg = new Human(x, y, age, this);
            ((Human *)newOrg)->setPurificationState(purificationCooling);
        }
        else{
            newOrg = createSpecificOrganism(name,x,y,age);
        }
        if (newOrg != nullptr)
        {
            newOrg->setStrength(strength); // Przywracamy mu zapisaną siłę
            addOrganism(newOrg);
        }
    }
    file.close();
    addcomment("Game loaded from " + fileName);
}