#include "Level.hpp"

#include "pch.hpp"

Level::Level(const std::string& path, const std::string& dialogPath)
{
    std::ifstream file(path);
    if (!file.is_open())
    {
        std::cerr << "Unable to open file " << path << '\n';
        return;
    }

    if (!dialogPath.empty())
    {
        std::ifstream dialogFile(dialogPath);
        if (!dialogFile.is_open())
        {
            std::cerr << "Unable to open file " << dialogPath << '\n';
            goto loadlev;
        }
        std::ostringstream ss;
        ss << dialogFile.rdbuf();
        std::string content = ss.str();

        constexpr std::string_view DELIMITER = "\n\n";

        auto splitView = std::views::split(content, DELIMITER);

        for (auto&& part : splitView)
        {
            dialog.emplace_back(part.begin(), part.end());
        }
    }

loadlev:
    std::string line;
    int         row            = 0;
    int         numInteractive = -1;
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
            if (block == 'i')
            {
                ++numInteractive;
                map.back().status = numInteractive;
                npcs.push_back(std::make_unique<NPC>());
                npcs.back()->GetHitbox().x = map.back().rect.x;
                npcs.back()->GetHitbox().y = map.back().rect.y;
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
            (e.type == '#' || e.type == '!' || e.type == '<' || e.type == '>' ||
             e.type == '^' || e.type == 'v'))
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

Tile* Level::LocateTouching(const Rectangle& rect, char type)
{
    for (auto& tile : map)
    {
        if (CheckCollisionRecs(rect, tile.rect) && (tile.type == type))
        {
            return &tile;
        }
    }
    // NOTE: null pointer!
    return nullptr;
}

std::vector<Tile>& Level::GetMap()
{
    return map;
}

std::string Level::GetDialog(int idx)
{
    if (idx >= dialog.size())
    {
        return "";
    }
    return dialog.at(idx);
}
