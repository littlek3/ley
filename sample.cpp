// info_space.cpp
// g++ -std=c++17 info_space.cpp -o info_space
#include <bits/stdc++.h>
using namespace std;

/*
  情報空間モデル（簡易実装）
  - InfoItem: 情報ユニット（id, title, content, tags, category, coords）
  - Region: 階層的領域（領域ごとに子領域を持つ。領域は緯度/経度のAABBで表現）
  - InfoSpace: 領域ツリーとアイテム管理。タグ検索・領域検索・近接検索を提供。
*/

// 緯度経度座標（単純表現）
struct Geo {
    double lat = 0.0;   // 緯度
    double lon = 0.0;   // 経度
    double alt = 0.0;   // 高度（任意）
};

// 情報アイテム
struct InfoItem {
    string id;
    string title;
    string content;
    vector<string> tags;
    string category;            // 分野（例: "建築", "歴史", "交通"）
    Geo location;
    // 階層パス（領域ツリー上のパス）例: {"日本", "関東", "東京都", "渋谷区"}
    vector<string> region_path;
};

// Axis-aligned bounding box（緯度経度）
struct GeoAABB {
    double minLat = -90, maxLat = 90;
    double minLon = -180, maxLon = 180;

    bool contains(const Geo &g) const {
        return g.lat >= minLat && g.lat <= maxLat &&
               g.lon >= minLon && g.lon <= maxLon;
    }

    bool intersects(const GeoAABB &other) const {
        return !(other.maxLat < minLat || other.minLat > maxLat ||
                 other.maxLon < minLon || other.minLon > maxLon);
    }
};

// 階層領域（ツリー）
struct Region {
    string name;
    GeoAABB bbox;               // 地理的範囲（必要に応じて無効化可能）
    vector<shared_ptr<Region>> children;
    weak_ptr<Region> parent;

    Region(const string &n = ""): name(n) {}

    // 子領域を追加して共有ポインタを返す
    shared_ptr<Region> add_child(const string &child_name, const GeoAABB &child_bbox = {}) {
        auto child = make_shared<Region>(child_name);
        child->bbox = child_bbox;
        child->parent = shared_from_this(); // compile-time: need enable_shared_from_this
        children.push_back(child);
        return child;
    }

    // 親をルックアップしてパスを返す
    vector<string> path() const {
        vector<string> p;
        // climb parents
        auto cur = shared_from_this();
        // can't call shared_from_this() in const method without enabling, so we'll make helper outside
        return p;
    }
};

// To allow shared_from_this in Region:
struct RegionImpl : Region, enable_shared_from_this<RegionImpl> {
    RegionImpl(const string &n = ""): Region(n) {}
    shared_ptr<RegionImpl> add_child_impl(const string &child_name, const GeoAABB &child_bbox = {}) {
        auto child = make_shared<RegionImpl>(child_name);
        child->bbox = child_bbox;
        child->parent = shared_from_this();
        children.push_back(child);
        return child;
    }
    // return path from root to this region
    vector<string> get_path() {
        vector<string> p;
        shared_ptr<RegionImpl> cur = shared_from_this();
        while (cur) {
            p.push_back(cur->name);
            auto par = cur->parent.lock();
            cur = std::dynamic_pointer_cast<RegionImpl>(par);
        }
        reverse(p.begin(), p.end());
        return p;
    }
};

// ヘルパー: 球面近似での距離（Haversine） — 結果はメートル単位
double haversine_distance_m(const Geo &a, const Geo &b) {
    const double R = 6371000.0; // 地球半径（m）
    auto deg2rad = [](double d){ return d * M_PI / 180.0; };
    double dlat = deg2rad(b.lat - a.lat);
    double dlon = deg2rad(b.lon - a.lon);
    double lat1 = deg2rad(a.lat);
    double lat2 = deg2rad(b.lat);

    double sin_dlat = sin(dlat/2);
    double sin_dlon = sin(dlon/2);
    double h = sin_dlat*sin_dlat + cos(lat1)*cos(lat2)*sin_dlon*sin_dlon;
    double c = 2 * atan2(sqrt(h), sqrt(max(0.0,1-h)));
    return R * c;
}

// 情報空間本体
class InfoSpace {
public:
    InfoSpace() {
        root = make_shared<RegionImpl>("world");
    }

    // 新しい領域をルート下に作る（または指定親に追加）
    shared_ptr<RegionImpl> add_region(const string &name, shared_ptr<RegionImpl> parent = nullptr, const GeoAABB &bbox = {}) {
        if (!parent) parent = root;
        return parent->add_child_impl(name, bbox);
    }

    // アイテムを追加（領域パスは自動で埋めてもよい）
    void add_item(const InfoItem &item) {
        items.push_back(item);
        // タグ逆引きインデックス
        for (auto &t: item.tags) {
            tag_index[t].push_back(&items.back());
        }
    }

    // タグで検索（部分一致含む）
    vector<const InfoItem*> find_by_tag(const string &tag) const {
        vector<const InfoItem*> out;
        auto it = tag_index.find(tag);
        if (it != tag_index.end()) {
            for (auto p: it->second) out.push_back(p);
        }
        return out;
    }

    // 領域（RegionImpl）内にあるアイテムを探す（AABBに含まれるもの）
    vector<const InfoItem*> find_in_region(shared_ptr<RegionImpl> region) const {
        vector<const InfoItem*> out;
        if (!region) return out;
        const GeoAABB &b = region->bbox;
        for (const auto &it : items) {
            if (b.contains(it.location)) out.push_back(&it);
        }
        return out;
    }

    // 指定地点の近傍検索（半径 m）
    vector<const InfoItem*> find_nearby(const Geo &pos, double radius_m) const {
        vector<const InfoItem*> out;
        for (const auto &it : items) {
            double d = haversine_distance_m(pos, it.location);
            if (d <= radius_m) out.push_back(&it);
        }
        return out;
    }

    // 単純な全文検索（タイトル or content がキーワードを含む）
    vector<const InfoItem*> search_text(const string &kw) const {
        vector<const InfoItem*> out;
        for (const auto &it : items) {
            if (it.title.find(kw) != string::npos || it.content.find(kw) != string::npos)
                out.push_back(&it);
        }
        return out;
    }

    // デバッグ用: すべてのアイテムを出力（簡易JSON風）
    string export_all_json() const {
        ostringstream oss;
        oss << "[\n";
        for (size_t i=0;i<items.size();++i) {
            const auto &it = items[i];
            oss << "  {\n";
            oss << "    \"id\": \"" << escape_json(it.id) << "\",\n";
            oss << "    \"title\": \"" << escape_json(it.title) << "\",\n";
            oss << "    \"category\": \"" << escape_json(it.category) << "\",\n";
            oss << "    \"lat\": " << it.location.lat << ", \"lon\": " << it.location.lon << ",\n";
            oss << "    \"tags\": [";
            for (size_t k=0;k<it.tags.size();++k) {
                if (k) oss << ", ";
                oss << "\"" << escape_json(it.tags[k]) << "\"";
            }
            oss << "],\n";
            oss << "    \"region_path\": [";
            for (size_t k=0;k<it.region_path.size();++k) {
                if (k) oss << ", ";
                oss << "\"" << escape_json(it.region_path[k]) << "\"";
            }
            oss << "]\n";
            oss << "  }" << (i+1<items.size() ? ",":"") << "\n";
        }
        oss << "]\n";
        return oss.str();
    }

    shared_ptr<RegionImpl> get_root() const { return root; }

private:
    vector<InfoItem> items;
    shared_ptr<RegionImpl> root;
    unordered_map<string, vector<const InfoItem*>> tag_index;

    static string escape_json(const string &s) {
        string out;
        for (char c: s) {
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
};

// --- デモ ---
int main(){
    InfoSpace space;

    // 1) 領域ツリーの作成（世界 -> 日本 -> 関東 -> 東京都 -> 渋谷区）
    auto world = space.get_root();
    // make_shared_cast to RegionImpl
    auto japan = space.add_region("Japan", world, GeoAABB{20.0, 46.0, 122.0, 154.0});
    auto kanto = space.add_region("Kanto", japan, GeoAABB{34.0, 37.0, 138.0, 141.0});
    auto tokyo = space.add_region("Tokyo", kanto, GeoAABB{35.5, 35.9, 139.5, 139.9});
    auto shibuya = space.add_region("Shibuya", tokyo, GeoAABB{35.642, 35.665, 139.691, 139.709});

    // 2) 情報アイテムを追加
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

    // 3) クエリ例: タグ検索
    cout << "=== タグ: 建築 の検索 ===\n";
    auto res1 = space.find_by_tag("建築");
    for (auto p : res1) {
        cout << " - " << p->id << " : " << p->title << "\n";
    }

    // 4) 近傍検索（渋谷駅付近 1km）
    Geo shibuya_station{35.6580, 139.7016, 0.0};
    cout << "\n=== 渋谷駅から1km以内 ===\n";
    auto near = space.find_nearby(shibuya_station, 1000.0);
    for (auto p : near) {
        double d = haversine_distance_m(shibuya_station, p->location);
        cout << " - " << p->id << " : " << p->title << " (" << int(d) << " m)\n";
    }

    // 5) 領域内検索（渋谷領域）
    cout << "\n=== Shibuya領域内のアイテム ===\n";
    auto ritems = space.find_in_region(shibuya);
    for (auto p : ritems) cout << " - " << p->id << " : " << p->title << "\n";

    // 6) JSONエクスポート（デバッグ用）
    cout << "\n=== JSON Export ===\n";
    cout << space.export_all_json() << endl;

    return 0;
}