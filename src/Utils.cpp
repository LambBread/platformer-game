#include "Utils.hpp"

#include "pch.hpp"

bool IsCollidingRecVec(Rectangle                x,
                       const std::vector<Tile>& rects,
                       char                     expected)
{
    for (const auto& e : rects)
    {
        if (CheckCollisionRecs(x, e.rect) && e.type == expected)
        {
            return true;
        }
    }
    return false;
}
