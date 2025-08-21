// C++: レンダラーインターフェイス
#pragma once
#include <string>

class Renderer {
public:
    Renderer();
    ~Renderer();

    void draw2D();
    void draw3D();
};