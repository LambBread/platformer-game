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
#include "pch.hpp"
namespace cd
{

    class App : public Layer
    {
    public:
        virtual ~App() override = default;
        void Run(int width, int height, const std::string& title);

    protected:
        App() = default;
    };
} // namespace cd
#define RAYAPP_MAIN(mainapp, width, height, title)                             \
    int main(int argc, char** argv)                                            \
    {                                                                          \
        mainapp app;                                                           \
        app.Run((width), (height), (title));                                   \
        return 0;                                                              \
    }
