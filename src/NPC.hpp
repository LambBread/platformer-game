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
    class NPC : public Entity
    {
    public:
        NPC(int typeInp = -1);
        void OnCreate() override;
        void OnDraw() override;

    private:
        int         type = 17;
        inline void OnMaxSpeed() override
        {
        }
        inline void SmashLogicHoriz() override
        {
        }
        inline void SmashLogicVerti() override
        {
        }
        inline void MovementControls(float) override
        {
        }
        static constexpr int MIN_SPRITE = 15; // player
        static constexpr int MAX_SPRITE = 17; // mscube
    };
} // namespace cd
