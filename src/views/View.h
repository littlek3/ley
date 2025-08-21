#pragma once
#include <vector>
#include <memory>

class View {
public:
    View() = default;
    virtual ~View() = default;

    // 座標とサイズ
    int x = 0, y = 0, width = 100, height = 30;

    // 子ビュー管理
    void AddChild(std::shared_ptr<View> child) {
        children.push_back(child);
    }

    // 描画（レンダラーに依存しない抽象メソッド）
    virtual void Paint() {}

    // イベント処理
    virtual void OnClick(int mx, int my) {}

protected:
    std::vector<std::shared_ptr<View>> children;
};