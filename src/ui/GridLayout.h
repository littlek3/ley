#ifndef GRID_LAYOUT_H
#define GRID_LAYOUT_H

#include <cstddef>
#include <vector>
#include <utility>

/// 2D グリッド上でアイコンを整列させるユーティリティ
/// itemCount 個の要素を columns 列に配置し、(row, col) ペアを返す。
inline std::vector<std::pair<std::size_t, std::size_t>>
gridLayout(std::size_t itemCount, std::size_t columns) {
    if (columns == 0) columns = 1;
    std::vector<std::pair<std::size_t, std::size_t>> out;
    out.reserve(itemCount);
    for (std::size_t i = 0; i < itemCount; ++i) {
        std::size_t row = i / columns;
        std::size_t col = i % columns;
        out.emplace_back(row, col);
    }
    return out;
}

#endif // GRID_LAYOUT_H