#pragma once
#include <raylib.h>
#include <vector>

#include "Level.hpp"

bool IsCollidingRecVec(Rectangle                x,
                       const std::vector<Tile>& rects,
                       char                     expected);
