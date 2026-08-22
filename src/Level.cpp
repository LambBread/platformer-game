#include "Level.hpp"

#include <fstream>
#include <iostream>

Level::Level(const std::string& path)
{
    std::ifstream file(path);
    if (!file.is_open())
    {
        std::cerr << "Unable to open file " << path << '\n';
        return;
    }
    std::string line;
    int         row = 0;
    while (std::getline(file, line))
    {
        for (size_t col = 0; col < line.length(); ++col)
        {
            char block = line.at(col);
            if (block != ' ')
            {
                Rectangle rect;
                rect.x      = static_cast<float>(col * CELL_SIZE);
                rect.y      = static_cast<float>(row * CELL_SIZE);
                rect.width  = static_cast<float>(CELL_SIZE);
                rect.height = static_cast<float>(CELL_SIZE);
                map.push_back(Tile{block, rect});
            }
            if (block == 'c')
            {
                ++numCoins;
            }
        }
        ++row;
    }
}

bool Level::TouchingSolid(const Rectangle& rect)
{
    for (const auto& e : map)
    {
        if (CheckCollisionRecs(rect, e.rect) &&
            (e.type == '#' || e.type == '!' || e.type == '<' || 
             e.type == '>' || e.type == '^' || e.type == 'v'))
        {
            return true;
        }
    }
    return false;
}
bool Level::Touching(const Rectangle& rect, char type)
{
    for (const auto& e : map)
    {
        if (CheckCollisionRecs(rect, e.rect) && (e.type == type))
        {
            return true;
        }
    }
    return false;
}

std::vector<Tile>& Level::GetMap()
{
    return map;
}
