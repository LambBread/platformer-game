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
#include "DialogueBox.hpp"
#include "Entity.hpp"
#include "core/pch.hpp"

namespace cd
{
    struct Tile;
    class Player : public Entity
    {
    public:
        void OnDraw() override;
        void OnCreate() override;
        void OnUpdate(float fDeltaTime) override;

        DialogueBox* diabox;
        float        speed = 1000.0f;

    private:
        void                   OnMaxSpeed() override;
        void                   SmashLogicHoriz() override;
        void                   SmashLogicVerti() override;
        void                   MovementControls(float fDeltaTime) override;
        void                   GoHome();
        static constexpr float SMASH_SPEED               = 100.0f;
        static constexpr float JUMP_SPEED                = 400.0f;
        static constexpr float SPEED_REWARD              = 40.0f;
        static constexpr float SEMILADDER_TIME           = 5.0f;
        static constexpr float CONTROLLER_DOWN_THRESHOLD = 0.2f;
    };
} // namespace cd
