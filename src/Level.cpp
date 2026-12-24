/*
    Copyright (c) 2026 LambBread

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */
#include "Level.hpp"

#include "core/pch.hpp"

namespace cd
{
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

            constexpr std::string_view DELIMITER = "$\n\n";

            auto splitView = std::views::split(content, DELIMITER);

            for (auto&& part : splitView)
            {
                dialog.emplace_back(part.begin(), part.end());
            }
        }

        // evil goto

loadlev:
        std::string line;
        int         row            = 0;
        int         numInteractive = -1;
        // for (int i = 0; i < 5; ++i)
        //{
        //     enemies.push_back(std::make_unique<Enemy>());
        // }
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
                    if (rect.x <= minX)
                    {
                        minX = rect.x;
                    }
                    if (rect.x >= maxX)
                    {
                        maxX = rect.x;
                    }
                    if (rect.y <= minY)
                    {
                        minY = rect.y;
                    }
                    if (rect.y >= maxY)
                    {
                        maxY = rect.y;
                    }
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
                if (block == 'e')
                {
                    enemies.push_back(std::make_unique<Enemy>());
                    enemies.back()->GetHitbox().x = map.back().rect.x;
                    enemies.back()->GetHitbox().y = map.back().rect.y;
                }
            }
            ++row;
        }
        // std::cout << minX << " " << maxX << "\n";
        // std::cout << minY << " " << maxY << "\n\n";
    }

    bool Level::TouchingSolid(const Rectangle& rect)
    {
        for (const auto& e : map)
        {
            if (CheckCollisionRecs(rect, e.rect) &&
                (e.type == '#' || e.type == '!' || e.type == '<' ||
                 e.type == '>' || e.type == '^' || e.type == 'v' ||
                 e.type == 'k'))
            {
                return true;
            }
        }
        return false;
    }
    bool Level::Touching(const Rectangle& rect, char type)
    {
        // for (const auto& e : map)
        //{
        //     if (CheckCollisionRecs(rect, e.rect) && (e.type == type))
        //     {
        //         return true;
        //     }
        // }
        // return false;
        return (LocateTouching(rect, type) != nullptr);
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
        return nullptr;
    }

    Enemy* Level::LocateEnemyTouching(const Rectangle& rect)
    {
        for (auto& enemy : enemies)
        {
            if (CheckCollisionRecs(enemy->GetHitbox(), rect))
            {
                return enemy.get();
            }
        }
        return nullptr;
    }

    std::vector<Tile>& Level::GetMap()
    {
        return map;
    }

    std::string Level::GetDialog(int idx)
    {
        if (idx < 0 || static_cast<size_t>(idx) >= dialog.size())
        {
            return "";
        }
        return dialog.at(static_cast<size_t>(idx));
    }
} // namespace cd
