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
namespace cd
{
    class Layer
    {
    public:
        virtual ~Layer() = default;
        virtual void OnBeforeCreate();
        virtual void OnDestroy();
        virtual void OnAfterDestroy();
        virtual void OnEnable();
        virtual void OnDisable();
        virtual void OnCreate()                 = 0;
        virtual void OnUpdate(float fDeltaTime) = 0;
        virtual void OnDraw()                   = 0;
        bool         IsEnabled() const;
        int&         GetStatus();
        // std::any&    GetData();
        void    Enable();
        void    Disable();
        Vector2 virtMouse = {0};

    protected:
        bool m_Enabled = true;
        int  m_Status  = 0;
        // std::any m_Data; //probably unnecessary
        Layer() = default;
    };
} // namespace cd
