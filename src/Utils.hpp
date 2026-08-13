#pragma once
#include <raylib.h>
#include <sstream>
#include <string>
#include <vector>

#include "Level.hpp"

template <typename T> std::string ToString(const T& x)
{
    std::stringstream ss;
    ss << x;
    return ss.str();
}

bool IsCollidingRecVec(Rectangle                x,
                       const std::vector<Tile>& rects,
                       char                     expected);
