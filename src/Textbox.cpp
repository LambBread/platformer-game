#include "Textbox.hpp"

#include "pch.hpp"

Textbox::Textbox()
{
    m_Enabled = false;
}

void Textbox::OnEnable()
{
    timer                  = 0.0f;
    idx                    = -1;
    displayed              = "";
    waitingForConfirmation = false;
}
void Textbox::OnDisable()
{
    waitingForConfirmation = false;
}
void Textbox::OnCreate()
{
}

void Textbox::OnUpdate(float fDeltaTime)
{
    if (!m_Enabled && waitingForConfirmation)
    {
        waitingForConfirmation = false;
    }
    if (!m_Enabled)
    {
        return;
    }

    if (IsKeyDown(KEY_Z) && waitingForConfirmation)
    {
        Disable();
    }

    timer += fDeltaTime;
    if (timer >= INTERVAL)
    {
        timer = 0.0f;
        ++idx;
        if (idx < stringPrinted.size())
        {
            displayed.push_back(stringPrinted.at(idx));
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

void Textbox::OnDraw()
{
    if (!m_Enabled)
    {
        return;
    }
    DrawRectangle(0, GetScreenHeight() - 150, GetScreenWidth(), 150, BLACK);
    DrawText(displayed.c_str(), 30, GetScreenHeight() - 120, 30, WHITE);
}
