#pragma once
#include <string>
#include <vector>
#include "Geo.h"
using namespace std;
// 情報アイテム
struct InfoItem {
    string id;
    string title;
    string content;
    vector<string> tags;
    string category; // 分野（例: "建築", "歴史", "交通"）
    Geo location;
    vector<string> region_path;// 階層パス（領域ツリー上のパス）例: {"日本", "関東", "東京都", "渋谷区"}
};