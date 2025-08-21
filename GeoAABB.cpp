#include "GeoAABB.h"

bool GeoAABB::contains(const Geo &g) const {
    return g.lat >= minLat && g.lat <= maxLat &&
           g.lon >= minLon && g.lon <= maxLon;
}

bool GeoAABB::intersects(const GeoAABB &other) const {
    return !(other.maxLat < minLat || other.minLat > maxLat ||
             other.maxLon < minLon || other.minLon > maxLon);
}