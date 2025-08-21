#include "Region.h"
#include <algorithm>

Region::Region(const string &n) : name(n) {}
 // 子領域を追加して共有ポインタを返す
shared_ptr<Region> Region::add_child(const string &child_name, const GeoAABB &child_bbox) {
    auto child = make_shared<Region>(child_name);
    child->bbox = child_bbox;
    child->parent = shared_from_this();
    children.push_back(child);
    return child;
}
// 親をルックアップしてパスを返す
vector<string> Region::path() const {
    vector<string> p;
    auto cur = const_cast<Region*>(this)->shared_from_this();
    while (cur) {
        p.push_back(cur->name);
        auto par = cur->parent.lock();
        cur = par;
    }
    reverse(p.begin(), p.end());
    return p;
}