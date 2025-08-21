#pragma once
#include <memory>
#include <string>
#include <vector>
#include "GeoAABB.h"
using namespace std;

// 階層領域（ツリー）

struct Region : enable_shared_from_this<Region> {
    string name;
    GeoAABB bbox; // 地理的範囲（必要に応じて無効化可能）
    vector<shared_ptr<Region>> children;
    weak_ptr<Region> parent;

    Region(const string &n = "");
    // 子領域を追加して共有ポインタを返す
    shared_ptr<Region> add_child(const string &child_name, const GeoAABB &child_bbox = {});
    // 親をルックアップしてパスを返す
    vector<string> path() const;
};