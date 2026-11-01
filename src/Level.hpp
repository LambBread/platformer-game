#pragma once
#include "NPC.hpp"
#include "pch.hpp"

struct Tile
{
    char      type;
    Rectangle rect;
    int       status = -1;
};

class Level
{
public:
    Level(const std::string& path, const std::string& dialogPath = "");
    std::vector<Tile>& GetMap();
    std::string        GetDialog(int idx);
    bool               TouchingSolid(const Rectangle& rect);
    bool               Touching(const Rectangle& rect, char type);
    Tile*              LocateTouching(const Rectangle& rect, char type);
    int                numCoins = 0;
    std::vector<std::unique_ptr<NPC>> npcs;

private:
    std::vector<std::string> dialog;
    std::vector<Tile>        map;
    static constexpr int     CELL_SIZE = 50;
};
