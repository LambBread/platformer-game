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
#include "Level.hpp"
#include "MainMenu.hpp"
#include "Player.hpp"
#include "Resources.hpp"
#include "core/App.hpp"
#include "core/pch.hpp"
namespace cd
{
    class MainApp : public App
    {
    public:
        void OnCreate() override;
        void OnUpdate(float fDeltaTime) override;
        void OnDraw() override;
        void OnDestroy() override;

    private:
        std::unique_ptr<MainMenu>    mainMenu  = std::make_unique<MainMenu>();
        std::unique_ptr<Resources>   resources = std::make_unique<Resources>();
        std::unique_ptr<DialogueBox> diabox = std::make_unique<DialogueBox>();
        std::unique_ptr<Player>      player = std::make_unique<Player>();
        Camera2D camera = {{0.0f, 0.0f}, {0.0f, 0.0f}, 0.0f, 0.0f};
    };
} // namespace cd
