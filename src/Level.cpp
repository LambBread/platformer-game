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

    Level::Level(const std::string& path, Resources* resources, Player* player)
    {
        LoadLevel(path);
        for (auto& enemy : enemies)
        {
            enemy->resources = resources;
            enemy->player    = player;
            enemy->OnCreate();
        }
        for (auto& npc : npcs)
        {
            npc->resources = resources;
            npc->OnCreate();
        }
    }

    void Level::LoadLevel(const std::string& path)
    {
        toml::table config = toml::parse_file(path);

        std::stringstream mapStream;
        mapStream << config["map"];
        if (auto* dialogue = config["dialogue"].as_array())
        {
            for (auto& elem : *dialogue)
            {
                if (auto* tbl = elem.as_table())
                {
                    int64_t line   = (*tbl)["line"].value_or(0);
                    int64_t sprite = (*tbl)["sprite"].value_or(-1);

                    m_Dialogue.push_back(
                            {static_cast<int>(line), static_cast<int>(sprite)});
                }
            }
        }

        std::string line;
        int         row            = 0;
        int         numInteractive = -1;
        while (std::getline(mapStream, line))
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
                    npcs.push_back(std::make_unique<NPC>(
                            m_Dialogue.at(static_cast<size_t>(numInteractive))
                                    .sprite));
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
    }

    bool Level::TouchingSolid(const Rectangle& rect)
    {
        for (const auto& e : map)
        {
            if ((e.type == '#' || e.type == '!' || e.type == '<' ||
                 e.type == '>' || e.type == '^' || e.type == 'v' ||
                 e.type == 'k') &&
                CheckCollisionRecs(rect, e.rect))
            {
                return true;
            }
        }
        return false;
    }
    bool Level::Touching(const Rectangle& rect, char type)
    {
        return (LocateTouching(rect, type) != nullptr);
    }

    Tile* Level::LocateTouching(const Rectangle& rect, char type)
    {
        for (auto& tile : map)
        {
            if ((tile.type == type) && CheckCollisionRecs(rect, tile.rect))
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

    DialogueItem Level::GetDialogue(int idx)
    {
        if (idx < 0 || static_cast<size_t>(idx) >= m_Dialogue.size())
        {
            return {0, -1};
        }
        return m_Dialogue.at(static_cast<size_t>(idx));
    }
} // namespace cd
