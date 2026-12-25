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
#include "DialogueBox.hpp"

#include "Resources.hpp"
#include "core/pch.hpp"
namespace cd
{
    DialogueBox::DialogueBox()
    {
        m_Enabled = false;
    }

    void DialogueBox::OnEnable()
    {
        timer                  = 0.0f;
        idx                    = -1;
        lineIdx                = 0;
        displayed              = "";
        waitingForConfirmation = false;
        printedLines.clear();
        int         numNewlines = 0;
        std::string line;

        for (const auto& letter : stringPrinted)
        {
            line.push_back(letter);
            if (letter == '\n')
            {
                ++numNewlines;
            }
            if (numNewlines >= NUM_LINES)
            {
                printedLines.push_back(line);
                line.clear();
                numNewlines = 0;
            }
        }
        printedLines.push_back(line);
    }
    void DialogueBox::OnDisable()
    {
        waitingForConfirmation = false;
    }
    void DialogueBox::OnCreate()
    {
    }

    void DialogueBox::OnUpdate(float fDeltaTime)
    {
        if (!m_Enabled && waitingForConfirmation)
        {
            waitingForConfirmation = false;
        }
        if (!m_Enabled)
        {
            return;
        }

        if (CD_PRESSING_Z && waitingForConfirmation)
        {
            if (static_cast<size_t>(lineIdx + 1) < printedLines.size())
            {
                ++lineIdx;
                waitingForConfirmation = false;
                idx                    = -1;
                displayed              = "";
            }
            else
            {
                Disable();
                lineIdx = 0;
            }
        }

        timer += fDeltaTime;
        if (timer >= INTERVAL)
        {
            timer = 0.0f;
            ++idx;
            if (static_cast<size_t>(idx) <
                printedLines.at(static_cast<size_t>(lineIdx)).size())
            {
                char printed = printedLines.at(static_cast<size_t>(lineIdx))
                                       .at(static_cast<size_t>(idx));
                displayed.push_back(printed);
                if (printed != ' ' && printed != '\n')
                {
                    PlaySound(*(resources->GetSound(0)));
                }
            }
            else
            {
                // m_Enabled = false;
                waitingForConfirmation = true;
            }
            // else
            //{
            //     idx = -1;
            //     displayed = "";
            // }
        }
    }

    void DialogueBox::OnDraw()
    {
        if (!m_Enabled)
        {
            return;
        }
        DrawRectangle(0,
                      TYPICAL_HEIGHT - ((NUM_LINES + 2) * 30),
                      TYPICAL_WIDTH,
                      ((NUM_LINES + 2) * 30),
                      BLACK);
        DrawText(displayed.c_str(),
                 30,
                 TYPICAL_HEIGHT - ((NUM_LINES + 1) * 30),
                 30,
                 WHITE);
    }
} // namespace cd
