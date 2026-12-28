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
#include "core/pch.hpp"

namespace cd
{
    class MainMenu : public Layer
    {
    public:
        void OnCreate() override;
        void OnUpdate(float fDeltaTime) override;
        void OnDraw() override;
        bool inMainMenu = true;

    private:
        enum class State
        {
            MainMenu = 0,
            Credits  = 1,
            Controls = 2
        };
        enum class ButtonHoveredEnum : int
        {
            None     = 0,
            PlayGame = 1,
            Controls = 2,
            Credits  = 3
        };
        union ButtonHovered
        {
            ButtonHoveredEnum status;
            int               id;
        };
        Rectangle     playButton;
        Rectangle     creditButton;
        Rectangle     controlsButton;
        Rectangle     srcLink;
        ButtonHovered currentButtonHovered;
        float         timer = 0.0f;
        // bool playButtonHovered = false;
        // bool creditButtonHovered = false;
        bool                   inMenu     = false;
        State                  state      = State::MainMenu;
        bool                   usingMouse = true;
        Camera2D               camera = {0.0f, 0.0f, {0.0f, 0.0f}, 0.0f, 0.0f};
        Vector2                title;
        std::string            creditText;
        static constexpr float X_TILES                         = 11.0f;
        static constexpr float Y_TILES                         = 9.0f;
        static constexpr float TIMER_INTERVAL                  = 0.25f;
        static constexpr float SCROLL_SPEED                    = 3000.0f;
        static constexpr float CONTROLLER_SCROLL               = 0.1f;
        static constexpr float CONTROLLER_SCROLL_THRESHOLD     = 0.2f;
        static constexpr float CONTROLLER_NEXTBUTTON_THRESHOLD = 0.95f;

        /*
         * -----------
         * |  TITLE  |
         * -----------
         * | |PlayG| |
         * |         |
         * | |Ctrls| |
         * |         |
         * | |Credi| |
         * -----------
         */
    };
} // namespace cd
