#ifndef ICON_PROVIDER_H
#define ICON_PROVIDER_H

#include "Icon.h"
#include <cstdint>
#include <string>

/// Icon をオンデマンドで生成する責務を持つクラスのインターフェース/実装
/// 実際のアプリではここを拡張してアイコン画像やメタデータを読み込む。
class IconProvider {
public:
    IconProvider() = default;
    ~IconProvider() = default;

    // 指定された仮想IDに対応する Icon を生成して返す。
    // 実装は決定論的であるべき（同じ id を与えれば同じ Icon を返す）。
    Icon make(std::uint64_t id) const;
};

#endif // ICON_PROVIDER_H