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
    void Layer::OnBeforeCreate()
    {
    }
    void Layer::OnDestroy()
    {
    }
    void Layer::OnAfterDestroy()
    {
    }
    void Layer::OnEnable()
    {
    }
    void Layer::OnDisable()
    {
    }
    int& Layer::GetStatus()
    {
        return m_Status;
    }
    bool Layer::IsEnabled() const
    {
        return m_Enabled;
    }
    // std::any& Layer::GetData()
    //{
    //     return m_Data;
    // }
    void Layer::Enable()
    {
        OnEnable();
        m_Enabled = true;
    }
    void Layer::Disable()
    {
        OnDisable();
        m_Enabled = false;
    }
} // namespace cd
