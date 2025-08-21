#include "IconManager.h"
#include <stdexcept>

IconManager::IconManager(IconProvider provider)
    : provider_(std::move(provider)) {}

IconManager::~IconManager() = default;

IconPage IconManager::fetch(std::uint64_t offset, std::size_t count) const {
    IconPage page;
    page.offset = offset;
    page.items.reserve(count);
    // 安全のため上限を設けたい場合はここで検査可能（今回は理論上無限）
    for (std::size_t i = 0; i < count; ++i) {
        page.items.emplace_back(provider_.make(offset + i));
    }
    return page;
}