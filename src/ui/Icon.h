#ifndef ICON_H
#define ICON_H

#include <string>
#include <cstdint>

/// 仮想アイコンを表す軽量データ構造
struct Icon {
    std::uint64_t id;     // ユニークな仮想ID（0..∞）
    std::string   name;   // 表示名
    std::string   path;   // 仮想パス／補助情報
    std::string   badge;  // 省略的にバッジ情報など（空でも可）

    Icon() : id(0) {}
    Icon(std::uint64_t _id, std::string _name, std::string _path, std::string _badge = {})
        : id(_id), name(std::move(_name)), path(std::move(_path)), badge(std::move(_badge)) {}
};

#endif // ICON_H