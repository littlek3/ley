#include "UIController.h"
#include <memory>

struct UIState {
    IconProvider provider;
    std::unique_ptr<IconManager> mgr;
    std::unique_ptr<GLIconRenderer> renderer;
    int w = 1, h = 1;

    UIState()
    : provider()
    , mgr(std::make_unique<IconManager>(provider))
    , renderer(std::make_unique<GLIconRenderer>())
    {}
};

extern "C" {

UIHandle UI_Create() {
    auto* s = new UIState();
    if (!s->renderer->init()) {
        delete s;
        return nullptr;
    }
    return reinterpret_cast<UIHandle>(s);
}

void UI_Destroy(UIHandle h) {
    if (!h) return;
    auto* s = reinterpret_cast<UIState*>(h);
    s->renderer->shutdown();
    delete s;
}

void UI_SetViewport(UIHandle h, int width, int height) {
    if (!h) return;
    auto* s = reinterpret_cast<UIState*>(h);
    s->w = width; s->h = height;
    s->renderer->setViewport(width, height);
}

void UI_SetPerspective(UIHandle h, bool enable) {
    if (!h) return;
    auto* s = reinterpret_cast<UIState*>(h);
    s->renderer->setPerspective(enable);
}

void UI_SetGrid(UIHandle h, unsigned columns, float tilePx) {
    if (!h) return;
    auto* s = reinterpret_cast<UIState*>(h);
    s->renderer->setGrid(columns, tilePx);
}

void UI_SetIconProvider(UIHandle h, IconProvider* provider) {
    if (!h || !provider) return;
    auto* s = reinterpret_cast<UIState*>(h);
    s->provider = *provider; // コピー
    s->mgr = std::make_unique<IconManager>(s->provider);
}

void UI_Draw(UIHandle h, std::uint64_t offset, std::size_t count) {
    if (!h) return;
    auto* s = reinterpret_cast<UIState*>(h);
    s->renderer->drawPage(*s->mgr, offset, count);
}

} // extern "C"