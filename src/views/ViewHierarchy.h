#pragma once
#include "View.h"

class ViewHierarchy {
public:
    std::shared_ptr<View> root;

    void RenderAll() {
        if (root) root->Paint();
    }

    void HandleClick(int mx, int my) {
        if (root) root->OnClick(mx, my);
    }
};