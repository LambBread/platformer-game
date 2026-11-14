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
#include "Textbox.hpp"
#include "core/pch.hpp"

struct Tile;
class Player : public Entity
{
public:
    void OnDraw() override;
    void OnCreate() override;
    void OnUpdate(float fDeltaTime) override;

    Textbox* textbox;

private:
    void                   OnMaxSpeed() override;
    void                   SmashLogicHoriz() override;
    void                   SmashLogicVerti() override;
    void                   MovementControls(float fDeltaTime) override;
    void                   GoHome();
    void                   ClearTileTouching(char                              tile,
                                             const std::function<void(Tile&)>& func,
                                             bool                              condition = true);
    static constexpr float SMASH_SPEED = 100.0f;
    static constexpr float JUMP_SPEED  = 400.0f;
    static constexpr float SPEED       = 1000.0f;
};
