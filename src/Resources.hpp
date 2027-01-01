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

#include "Level.hpp"
#include "core/pch.hpp"

namespace cd
{

    class Resources : public Layer
    {
    public:
        void OnCreate() override;
        void OnDraw() override;
        void OnUpdate(float fDeltaTime) override;
        void OnDestroy() override;

        inline Texture2D* GetTexture(int idx)
        {
            return &(m_Texs.at(static_cast<size_t>(idx)));
        }
        inline Sound* GetSound(int idx)
        {
            return &(m_Snds.at(static_cast<size_t>(idx)));
        }
        inline Level& GetLevel()
        {
            return m_Lvls.at(static_cast<size_t>(level));
        }
        inline std::string GetDialogue(int idx)
        {
            return m_Dialogue.at(static_cast<size_t>(idx));
        }
        inline int& CurrentLevel()
        {
            return level;
        }
        inline int& GetCoins()
        {
            return GetLevel().currentCoins;
        }
        inline int NumLevels()
        {
            return NUM_LEVELS;
        }
        inline int NumCoins()
        {
            return GetLevel().numCoins;
        }
        bool         debugMode = false;
        Player*      player;
        std::mt19937 gen;

    private:
        // TODO: auto detect level count
        // std::filesystem? (or raylib functions?)
        static constexpr int          NUM_LEVELS = 15;
        int                           level      = 0;
        std::vector<int>              coins;
        std::vector<Level>            m_Lvls;
        std::vector<Texture2D>        m_Texs;
        std::vector<Sound>            m_Snds;
        std::vector<std::string>      m_Dialogue;
        std::unordered_map<char, int> tileMap = {{'#', 0},
                                                 {'c', 1},
                                                 {'@', 2},
                                                 {'p', 3},
                                                 {'!', 5},
                                                 {'<', 6},
                                                 {'>', 7},
                                                 {'x', 8},
                                                 {'v', 9},
                                                 {'^', 10},
                                                 {'l', 11},
                                                 {'L', 12},
                                                 {'$', 13},
                                                 {'%', 14},
                                                 {'k', 5}};
    };
} // namespace cd
