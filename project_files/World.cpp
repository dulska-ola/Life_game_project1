#include <iostream>
#include <cstdlib>
#include "World.h"
#include "Organism.h"
using namespace std;
// bedzie trzeba dodac wpisywanie organismow do vectora, na razie nie mamy jeszcze zbytnio jak sie do nich odniesc
// uzupelnienie makeTurn, na razie nie mamy klasy human wiec tez nie mamy do czego sie odniesc
World::World(int world_width, int world_height) : world_width(world_width), world_height(world_height)
{
}
void World::drawWorld()
{
    system("cls");
    for (int i = 0; i < world_height; i++)
    {
        for (int j = 0; j < world_width; j++)
        {
            if (i == 0 || i == world_height - 1)
            {
                cout << "-";
            }
            else if (j == 0 || j == world_width - 1)
            {
                cout << "|";
            }
            else
            {
                bool drawn = false;
                for (int k = 0; k < organisms.size(); k++)
                {
                    if (organisms[k]->GetX() == j && organisms[k]->GetY() == i)
                    {
                        organisms[k]->draw();
                        drawn = true;
                        break;
                    }
                    if (!drawn)
                    {
                        cout << " ";
                    }
                }
            }
        }
        cout << endl;
    }
}
void World::makeTurn()
{
    for(int i=0;i<organisms.size();i++){
        organisms[i]->action();
    }
}
void World::addOrganism(Organism *organism)
{
    organisms.push_back(organism);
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