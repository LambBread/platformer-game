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
#pragma once
#include "Enemy.hpp"
#include "NPC.hpp"
#include "core/pch.hpp"

namespace cd
{
    struct Tile
    {
        char      type;
        Rectangle rect;
        int       status = -1;
        float     timer  = 0.0f;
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
        Enemy*             LocateEnemyTouching(const Rectangle& rect);
        int                currentCoins       = 0;
        int                numCoins           = 0;
        float              speedRewardAccumed = 0.0f;
        std::vector<std::unique_ptr<NPC>>   npcs;
        std::vector<std::unique_ptr<Enemy>> enemies;
        float                               minX = HUGE_NUMBER;
        float                               maxX = 0.0f;
        float                               minY = HUGE_NUMBER;
        float                               maxY = 0.0f;

    private:
        std::vector<std::string>          dialog;
        std::vector<Tile>                 map;
        static constexpr int              CELL_SIZE = 50;
        static constexpr std::string_view DELIMITER = "$\n\n";
    };
} // namespace cd
