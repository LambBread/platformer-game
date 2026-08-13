#pragma once
#include <raylib.h>
#include <string>
#include <vector>

struct Tile
{
    char      type;
    Rectangle rect;
};

class Level
{
public:
    Level(const std::string& path);
    std::vector<Tile>& GetMap();
    bool               TouchingSolid(const Rectangle& rect);
    bool               Touching(const Rectangle& rect, char type);
    int                numCoins = 0;

private:
    std::vector<Tile>    map;
    static constexpr int CELL_SIZE = 50;
};
