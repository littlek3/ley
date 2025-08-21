#include "coords.h"

float lon_to_x(double lon) {
    return (lon - 122.0) / (154.0 - 122.0) * 2.0f - 1.0f;
}
float lat_to_y(double lat) {
    return (lat - 20.0) / (46.0 - 20.0) * 2.0f - 1.0f;
}