#include "GeoAABB.h"

bool GeoAABB::contains(const Geo& g) const {
    return g.lat >= this->min.lat && g.lat <= this->max.lat &&
           g.lon >= this->min.lon && g.lon <= this->max.lon &&
           g.alt >= this->min.alt && g.alt <= this->max.alt;
}
