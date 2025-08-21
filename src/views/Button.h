#pragma once
#include "View.h"
#include <functional>
#include <string>

class Button : public View {
public:
    Button(const std::string& text, std::function<void()> cb)
        : label(text), callback(cb) {}

    void Paint() override {
        // 仮: コンソール出力 (後で OpenGL / ImGui に差し替え)
        printf("[Button: %s]\n", label.c_str());
    }

    void OnClick(int mx, int my) override {
        if (mx >= x && mx <= x+width &&
            my >= y && my <= y+height) {
            if (callback) callback();
        }
    }

private:
    std::string label;
    std::function<void()> callback;
};