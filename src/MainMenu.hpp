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
        Rectangle playButton;
        Rectangle creditButton;
        Rectangle controlsButton;
        Rectangle srcLink;
        int       currentButtonHovered = 1;
        float     timer                = 0.0f;
        // bool playButtonHovered = false;
        // bool creditButtonHovered = false;
        bool     inMenu     = false;
        int      state      = 0;
        bool     usingMouse = true;
        Camera2D camera     = {0.0f, 0.0f, {0.0f, 0.0f}, 0.0f, 0.0f};
        Vector2  title;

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
