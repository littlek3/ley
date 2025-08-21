#pragma once
#include "Geo.h"

struct GeoAABB {
    Geo min; // 最小座標
    Geo max; // 最大座標

    bool contains(const Geo& g) const;
};