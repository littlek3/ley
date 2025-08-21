#pragma once
#include <vector>
#include <unordered_map>
#include <string>
#include <memory>
#include "InfoItem.h"
#include "Region.h"
#include "Geo.h"
// あなたの既存データ構造（既にある)

class InfoSpace {
public:
    InfoSpace();

    std::shared_ptr<Region> add_region(const std::string &name,
                                       std::shared_ptr<Region> parent = nullptr,
                                       const GeoAABB &bbox = {});

    void add_item(const InfoItem &item);

    std::vector<const InfoItem*> find_by_tag(const std::string &tag) const;
    std::vector<const InfoItem*> find_in_region(std::shared_ptr<Region> region) const;
    std::vector<const InfoItem*> find_nearby(const Geo &pos, double radius_m) const;
    std::vector<const InfoItem*> search_text(const std::string &kw) const;

    std::string export_all_json() const;

    std::shared_ptr<Region> get_root() const;

private:
    std::vector<InfoItem> items;
    std::shared_ptr<Region> root;
    std::unordered_map<std::string, std::vector<const InfoItem*>> tag_index;

    static std::string escape_json(const std::string &s);
};