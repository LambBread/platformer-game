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
#include "Resources.hpp"

#include "Player.hpp"
#include "core/pch.hpp"

namespace cd
{
    void Resources::OnCreate()
    {
        gen.seed(std::random_device{}());
        InitAudioDevice();
        m_Snds.push_back(LoadSound("res/snd/blip.wav"));
        m_Snds.push_back(LoadSound("res/snd/coin.wav"));
        m_Snds.push_back(LoadSound("res/snd/break.wav"));
        m_Snds.push_back(LoadSound("res/snd/hurt.wav"));
        m_Texs.push_back(LoadTexture("res/spr/tile.png"));
        m_Texs.push_back(LoadTexture("res/spr/coin.png"));
        m_Texs.push_back(LoadTexture("res/spr/next.png"));
        m_Texs.push_back(LoadTexture("res/spr/prev.png"));
        m_Texs.push_back(LoadTexture("res/spr/home.png"));
        m_Texs.push_back(LoadTexture("res/spr/tile_cracked.png"));
        m_Texs.push_back(LoadTexture("res/spr/tile_left.png"));
        m_Texs.push_back(LoadTexture("res/spr/tile_right.png"));
        m_Texs.push_back(LoadTexture("res/spr/shock.png"));
        m_Texs.push_back(LoadTexture("res/spr/tile_down.png"));
        m_Texs.push_back(LoadTexture("res/spr/tile_up.png"));
        m_Texs.push_back(LoadTexture("res/spr/ladder.png"));
        m_Texs.push_back(LoadTexture("res/spr/key_ladder.png"));
        m_Texs.push_back(LoadTexture("res/spr/next_area.png"));
        m_Texs.push_back(LoadTexture("res/spr/prev_area.png"));
        m_Texs.push_back(LoadTexture("res/spr/player.png"));
        m_Texs.push_back(LoadTexture("res/spr/mrcube.png"));
        m_Texs.push_back(LoadTexture("res/spr/mscube.png"));
        m_Texs.push_back(LoadTexture("res/spr/playerblink.png"));
        m_Texs.push_back(LoadTexture("res/spr/enemy.png"));

        for (int i = 0; i < NUM_LEVELS; ++i)
        {
            m_Lvls.emplace_back(std::string("res/levels/level") + ToString(i) +
                                        ".txt",
                                std::string("res/text/level") + ToString(i) +
                                        ".txt");
            for (auto& enemy : m_Lvls.back().enemies)
            {
                enemy->resources = this;
                enemy->player    = player;
                enemy->OnCreate();
                // enemy->RandomPosition(&m_Lvls.back());
            }
            for (auto& npc : m_Lvls.back().npcs)
            {
                npc->resources = this;
                npc->OnCreate();
            }
        }
    }

    void Resources::OnDraw()
    {
        for (auto& npc : GetLevel().npcs)
        {
            npc->OnDraw();
        }
        for (auto& enemy : GetLevel().enemies)
        {
            if (enemy->IsEnabled())
            {
                enemy->OnDraw();
            }
        }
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
        for (const auto& e : m_Lvls.at(static_cast<size_t>(level)).GetMap())
        {
            for (const auto& [key, value] : tileMap)
            {
                if (e.type == key)
                {
                    DrawTextureV(m_Texs.at(static_cast<size_t>(value)),
                                 {e.rect.x, e.rect.y},
                                 WHITE);
                }
            }
        }
    }

    void Resources::OnUpdate(float fDeltaTime)
    {
        for (auto& npc : GetLevel().npcs)
        {
            npc->OnUpdate(fDeltaTime);
        }
        for (auto& enemy : GetLevel().enemies)
        {
            if (enemy->IsEnabled())
            {
                enemy->OnUpdate(fDeltaTime);
            }
        }
        // o or "Select" button
        if (CD_GAMEPAD_IS_PRESSED(GAMEPAD_BUTTON_MIDDLE_LEFT) ||
            IsKeyDown(KEY_O))
        {
            // If one resets after getting the ladder key,
            // it is intentional they keep it.
            // GoHome() is automatically called elsewhere.
            player->speed -= GetLevel().speedRewardAccumed;
            GetLevel() = Level(std::string("res/levels/level") +
                                       ToString(level) + ".txt",
                               std::string("res/text/level") + ToString(level) +
                                       ".txt");
            for (auto& npc : GetLevel().npcs)
            {
                npc->resources = this;
                npc->OnCreate();
            }
            for (auto& enemy : GetLevel().enemies)
            {
                enemy->player    = player;
                enemy->resources = this;
                enemy->OnCreate();
            }
        }
    }

    void Resources::OnDestroy()
    {
        for (auto& snd : m_Snds)
        {
            UnloadSound(snd);
        }
        for (auto& tex : m_Texs)
        {
            UnloadTexture(tex);
        }
        CloseAudioDevice();
    }
} // namespace cd
