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
    class Resources;
    class DialogueBox : public Layer
    {
    public:
        DialogueBox();
        void        OnEnable() override;
        void        OnDisable() override;
        void        OnCreate() override;
        void        OnUpdate(float fDeltaTime) override;
        void        OnDraw() override;
        bool        waitingForConfirmation = false;
        std::string stringPrinted          = "";
        Resources*  resources;

    private:
        std::vector<std::string> printedLines;
        float                    timer = 0.0f;
        std::string              displayed;
        int                      idx       = -1;
        int                      lineIdx   = 0;
        static constexpr float   INTERVAL  = 0.055f;
        static constexpr int     NUM_LINES = 3;
    };
} // namespace cd
