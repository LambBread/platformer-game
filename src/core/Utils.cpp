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

#ifndef __EMSCRIPTEN__
#    include <filesystem>
#endif

#ifdef __APPLE__
#    include <mach-o/dyld.h>
#endif

#ifdef __FreeBSD__
#    include <sys/sysctl.h>
#    include <sys/types.h>
#endif

namespace cd
{

    void MoveToResDir()
    {
#ifndef __EMSCRIPTEN__
        namespace fs = std::filesystem;
        fs::path exePath;
#    ifdef __linux__
        exePath = fs::canonical("/proc/self/exe");
#    elif defined(_WIN32)
        std::vector<wchar_t> buffer(MAX_PATH);
        while (true)
        {
            DWORD length =
                    GetModuleFileNameW(nullptr,
                                       buffer.data(),
                                       static_cast<DWORD>(buffer.size()));
            if (length == 0)
            {
                throw std::runtime_error("GetModuleFileNameW failed");
            }
            if (length < buffer.size())
            {
                exePath = fs::canonical(
                        fs::path(buffer.data(), buffer.data() + length));
                break;
            }
            buffer.resize(buffer.size() * 2);
        }
#    elif defined(__APPLE__)
        uint32_t size = 0;
        _NSGetExecutablePath(nullptr, &size);
        std::string buffer(size, '\0');
        if (_NSGetExecutablePath(buffer.data(), &size) != 0)
        {
            throw std::runtime_error("_NSGetExecutablePath failed");
        }
        exePath = fs::canonical(buffer.c_str());
#    elif defined(__FreeBSD__)
        int    mib[4] = {CTL_KERN, KERN_PROC, KERN_PROC_PATHNAME, -1};
        size_t len    = 0;
        if (sysctl(mib, 4, nullptr, &len, nullptr, 0) != 0)
        {
            throw std::runtime_error(
                    "sysctl KERN_PROC_PATHNAME size query failed");
        }
        std::string buffer(len, '\0');
        if (sysctl(mib, 4, buffer.data(), &len, nullptr, 0) != 0)
        {
            throw std::runtime_error("sysctl KERN_PROC_PATHNAME failed");
        }
        exePath = fs::canonical(buffer.c_str());
#    else
        // fallback
        // e.g. Open/Net/Dragonfly BSD, Haiku, etc
        exePath = fs::current_path();
#    endif
        fs::path exeDir = exePath.parent_path();
        exeDir /= "../share/CubeDungeon";
        fs::current_path(exeDir);
#endif
    }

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
