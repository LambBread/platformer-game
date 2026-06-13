#include "Utils.hpp"

bool IsCollidingRecVec(Rectangle x, const std::vector<Tile>& rects)
{
    for (const auto& e : rects)
    {
        if (CheckCollisionRecs(x, e.rect))
        {
            return true;
        }
    }
    return false;
}
