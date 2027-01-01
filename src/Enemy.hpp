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
#include "Entity.hpp"
#include "core/pch.hpp"
namespace cd
{
    class Player;
    class Level;
    enum class EnemyChoice
    {
        Idle      = 0,
        Left      = 1,
        Right     = 2,
        Jump      = 3,
        JumpLeft  = 4,
        JumpRight = 5
    };
    class Enemy : public Entity
    {
    public:
        Enemy() = default;
        void OnCreate() override;
        void OnUpdate(float fDeltaTime) override;
        void OnDraw() override;
        // void        RandomPosition(Level* lev);
        Player*     player;
        inline void OnMaxSpeed() override
        {
            dying = true;
        }

    private:
        void                   SmashLogicHoriz() override;
        void                   SmashLogicVerti() override;
        EnemyChoice            GetChoice();
        void                   MovementControls(float fDeltaTime) override;
        float                  timer           = 0.0f;
        EnemyChoice            currentChoice   = EnemyChoice::Idle;
        float                  waitTime        = 0.2f;
        float                  deathTimer      = 0.0f;
        bool                   dying           = false;
        static constexpr float SMASH_SPEED     = 100.0f;
        static constexpr float JUMP_SPEED      = 400.0f;
        static constexpr float DEATH_TIME      = 0.3f;
        static constexpr float DETECTION_RANGE = 110.0f;
        static constexpr float JUMP_DISTANCE   = 60.0f;
        static constexpr float MIN_SPEED       = 800.0f;
        static constexpr float MAX_SPEED       = 1200.0f;
        static constexpr float MIN_DEATHTIME   = 0.1f;
        static constexpr float MAX_DEATHTIME   = 0.2f;
        float                  speed           = 1000.0f;
        std::uniform_real_distribution<float> deathTimeDist{MIN_DEATHTIME,
                                                            MAX_DEATHTIME};
    };
} // namespace cd
