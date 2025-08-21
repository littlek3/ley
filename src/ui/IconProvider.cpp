#include "IconProvider.h"
#include <sstream>
#include <iomanip>

Icon IconProvider::make(std::uint64_t id) const {
    // シンプルな生成ルール（アプリ次第で拡張）
    // 名前は "Item <id>"、仮想パスは "/virtual/<bucket>/<id>"
    std::ostringstream name_ss, path_ss, badge_ss;

    name_ss << "Item " << id;

    // bucket は視覚的にまとまりを作るための分割（例：1000 個ごと）
    std::uint64_t bucket = id / 1000;
    path_ss << "/virtual/collection/" << bucket << "/" << id;

    // バッジを条件で付与（例：偶数は "E", 5 の倍数は "F"）
    if (id % 5 == 0) badge_ss << "fav";
    else if (id % 2 == 0) badge_ss << "even";

    return Icon(id, name_ss.str(), path_ss.str(), badge_ss.str());
}