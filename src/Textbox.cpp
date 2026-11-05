#include "Textbox.hpp"

#include "Utils.hpp"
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
        if (numNewlines >= 3)
        {
            printedLines.push_back(line);
            line.clear();
            numNewlines = 0;
        }
    }
    printedLines.push_back(line);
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

    if (GAME_PRESSING_Z && waitingForConfirmation)
    {
        if (lineIdx + 1 < printedLines.size())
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
        if (idx < printedLines.at(lineIdx).size())
        {
            displayed.push_back(printedLines.at(lineIdx).at(idx));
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
