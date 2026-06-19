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
            if (block == '#' || block == '@' || block == 'c')
            {
                Rectangle rect;
                rect.x      = static_cast<float>(col * CELL_SIZE);
                rect.y      = static_cast<float>(row * CELL_SIZE);
                rect.width  = static_cast<float>(CELL_SIZE);
                rect.height = static_cast<float>(CELL_SIZE);
                map.push_back(Tile{block, rect});
            }
        }
        ++row;
    }
}

std::vector<Tile>& Level::GetMap()
{
    return map;
}
