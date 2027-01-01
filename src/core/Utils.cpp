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
#include "pch.hpp"

namespace cd
{

    void DrawTextCenteredRect(const char* text,
                              Rectangle   rect,
                              int         fontSize,
                              bool        hovered)
    {
        int textWidth = MeasureText(text, fontSize);

        int textX = static_cast<int>(
                rect.x + (rect.width - static_cast<float>(textWidth)) / 2.0f);
        int textY = static_cast<int>(
                rect.y + (rect.height - static_cast<float>(fontSize)) / 2.0f);

        DrawRectangleRec(rect, hovered ? LIGHTGRAY : GRAY);
        DrawText(text, textX, textY, fontSize, BLACK);
    }

    std::string WrapText(const std::string& str, int fontSize, int maxWidth)
    {
        std::istringstream paragraphs(str);
        std::string        paragraph;
        std::string        wrappedText;
        bool               firstParagraph = true;

        while (std::getline(paragraphs, paragraph))
        {
            if (!firstParagraph)
            {
                wrappedText += "\n";
            }
            firstParagraph = false;

            std::istringstream words(paragraph);
            std::string        word;
            std::string        currentLine;
            while (words >> word)
            {
                std::string testLine =
                        currentLine.empty() ? word : currentLine + " " + word;
                int lineWidth = MeasureText(testLine.c_str(), fontSize);
                if (lineWidth > maxWidth && !currentLine.empty())
                {
                    wrappedText += currentLine + "\n";
                    currentLine = word;
                }
                else
                {
                    currentLine = testLine;
                }
            }
            wrappedText += currentLine;
        }
        return wrappedText;
    }
} // namespace cd
