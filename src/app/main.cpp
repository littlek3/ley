#include <iostream>
#include "InfoSpace.h"

int main() {
    InfoSpace space;

    auto world = space.get_root();
    auto japan = space.add_region("Japan", world, GeoAABB{20.0, 46.0, 122.0, 154.0});
    auto kanto = space.add_region("Kanto", japan, GeoAABB{34.0, 37.0, 138.0, 141.0});
    auto tokyo = space.add_region("Tokyo", kanto, GeoAABB{35.5, 35.9, 139.5, 139.9});
    auto shibuya = space.add_region("Shibuya", tokyo, GeoAABB{35.642, 35.665, 139.691, 139.709});

    InfoItem i1;
    i1.id = "item-001";
    i1.title = "渋谷スクランブル交差点";
    i1.content = "世界的に有名な交差点。建築・都市計画の観点でも重要。";
    i1.tags = {"観光", "建築", "交差点"};
    i1.category = "都市/観光";
    i1.location = Geo{35.6595, 139.7006, 0.0};
    i1.region_path = {"Japan","Kanto","Tokyo","Shibuya"};
    space.add_item(i1);

    InfoItem i2;
    i2.id = "item-002";
    i2.title = "代々木公園";
    i2.content = "イベント・自然の拠点。周辺の交通網と一緒に扱うと便利。";
    i2.tags = {"公園","自然","イベント"};
    i2.category = "レジャー";
    i2.location = Geo{35.6728, 139.6949, 0.0};
    i2.region_path = {"Japan","Kanto","Tokyo","Shibuya"};
    space.add_item(i2);

    // 検索例などは省略可能

    std::cout << "=== タグ: 建築 の検索 ===\n";
    auto res1 = space.find_by_tag("建築");
    for (auto p : res1) {
        std::cout << " - " << p->id << " : " << p->title << "\n";
    }

    // JSON出力なども可能
    std::cout << "\n=== JSON Export ===\n";
    std::cout << space.export_all_json() << std::endl;

    return 0;
}