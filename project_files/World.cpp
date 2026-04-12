#include <iostream>
#include <string>
#include <cstdlib>
#include "World.h"
#include "Organism.h"
using namespace std;
// bedzie trzeba dodac wpisywanie organismow do vectora, na razie nie mamy jeszcze zbytnio jak sie do nich odniesc
// uzupelnienie makeTurn, na razie nie mamy klasy human wiec tez nie mamy do czego sie odniesc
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
void World::drawWorld()
{
    string game_board = "";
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
                        game_board += organisms[k]->draw();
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
    cout << game_board;
}
void World::makeTurn()
{
    for (int i = 0; i < organisms.size(); i++)
    {
        if (organisms[i]->getAliveStatus())
        {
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
World::~World()
{
    // memory deallocation
    for (int i = 0; i < organisms.size(); i++)
    {
        delete organisms[i];
    }
    organisms.clear();
}