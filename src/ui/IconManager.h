#ifndef ICON_MANAGER_H
#define ICON_MANAGER_H

#include "Icon.h"
#include "IconProvider.h"
#include <cstdint>
#include <vector>
#include <memory>
#include <mutex>

/// ページ単位でアイコンを取得するための構造
struct IconPage {
    std::uint64_t offset = 0;      // 開始ID
    std::vector<Icon> items;       // 生成されたアイコン
};

/// IconProvider を使ってオンデマンドに IconPage を返す管理クラス
/// スレッドセーフに fetch を呼べるように mutex を持つ（簡易実装）
class IconManager {
public:
    explicit IconManager(IconProvider provider = IconProvider());
    ~IconManager();

    // offset から count 個のアイコンを生成して返す
    IconPage fetch(std::uint64_t offset, std::size_t count) const;

    // （オプション）一時的に生成済みページをキャッシュする簡易API
    // void prefetch(std::uint64_t offset, std::size_t count);

private:
    IconProvider provider_;
    // 将来的にキャッシュを入れるためのメンバ（未使用だが用意）
    // mutable std::map<std::uint64_t, IconPage> cache_;
    // mutable std::mutex cache_mtx_;
};

#endif // ICON_MANAGER_H