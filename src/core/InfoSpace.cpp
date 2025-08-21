#include "InfoSpace.h"
#include <sstream>
#include <cmath>
#include <algorithm>

static double deg2rad(double d) {
    return d * M_PI / 180.0;
}

static double haversine_distance_m(const Geo &a, const Geo &b) {
    const double R = 6371000.0;
    double dlat = deg2rad(b.lat - a.lat);
    double dlon = deg2rad(b.lon - a.lon);
    double lat1 = deg2rad(a.lat);
    double lat2 = deg2rad(b.lat);

    double sin_dlat = sin(dlat / 2);
    double sin_dlon = sin(dlon / 2);
    double h = sin_dlat * sin_dlat + cos(lat1) * cos(lat2) * sin_dlon * sin_dlon;
    double c = 2 * atan2(sqrt(h), sqrt(std::max(0.0, 1 - h)));
    return R * c;
}

InfoSpace::InfoSpace() {
    root = std::make_shared<Region>("world");
}

std::shared_ptr<Region> InfoSpace::add_region(const std::string &name,
                                             std::shared_ptr<Region> parent,
                                             const GeoAABB &bbox) {
    if (!parent) parent = root;
    return parent->add_child(name, bbox);
}

void InfoSpace::add_item(const InfoItem &item) {
    items.push_back(item);
    for (auto &t : item.tags) {
        tag_index[t].push_back(&items.back());
    }
}

std::vector<const InfoItem*> InfoSpace::find_by_tag(const std::string &tag) const {
    std::vector<const InfoItem*> out;
    auto it = tag_index.find(tag);
    if (it != tag_index.end()) {
        for (auto p : it->second) out.push_back(p);
    }
    return out;
}

std::vector<const InfoItem*> InfoSpace::find_in_region(std::shared_ptr<Region> region) const {
    std::vector<const InfoItem*> out;
    if (!region) return out;
    const GeoAABB &b = region->bbox;
    for (const auto &it : items) {
        if (b.contains(it.location)) out.push_back(&it);
    }
    return out;
}

std::vector<const InfoItem*> InfoSpace::find_nearby(const Geo &pos, double radius_m) const {
    std::vector<const InfoItem*> out;
    for (const auto &it : items) {
        double d = haversine_distance_m(pos, it.location);
        if (d <= radius_m) out.push_back(&it);
    }
    return out;
}

std::vector<const InfoItem*> InfoSpace::search_text(const std::string &kw) const {
    std::vector<const InfoItem*> out;
    for (const auto &it : items) {
        if (it.title.find(kw) != std::string::npos || it.content.find(kw) != std::string::npos)
            out.push_back(&it);
    }
    return out;
}

std::string InfoSpace::export_all_json() const {
    std::ostringstream oss;
    oss << "[\n";
    for (size_t i = 0; i < items.size(); ++i) {
        const auto &it = items[i];
        oss << "  {\n";
        oss << "    \"id\": \"" << escape_json(it.id) << "\",\n";
        oss << "    \"title\": \"" << escape_json(it.title) << "\",\n";
        oss << "    \"category\": \"" << escape_json(it.category) << "\",\n";
        oss << "    \"lat\": " << it.location.lat << ", \"lon\": " << it.location.lon << ",\n";
        oss << "    \"tags\": [";
        for (size_t k = 0; k < it.tags.size(); ++k) {
            if (k) oss << ", ";
            oss << "\"" << escape_json(it.tags[k]) << "\"";
        }
        oss << "],\n";
        oss << "    \"region_path\": [";
        for (size_t k = 0; k < it.region_path.size(); ++k) {
            if (k) oss << ", ";
            oss << "\"" << escape_json(it.region_path[k]) << "\"";
        }
        oss << "]\n";
        oss << "  }" << (i + 1 < items.size() ? "," : "") << "\n";
    }
    oss << "]\n";
    return oss.str();
}

std::string InfoSpace::escape_json(const std::string &s) {
    std::string out;
    for (char c : s) {
        switch (c) {
        case '\\': out += "\\\\"; break;
        case '\"': out += "\\\""; break;
        case '\n': out += "\\n"; break;
        case '\r': out += "\\r"; break;
        case '\t': out += "\\t"; break;
        default: out += c;
        }
    }
    return out;
}

std::shared_ptr<Region> InfoSpace::get_root() const {
    return root;
}