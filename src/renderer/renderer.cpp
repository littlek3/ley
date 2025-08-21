//C++: 実装
#include "Renderer.h"
#include <iostream>

Renderer::Renderer() {
    std::cout << "Renderer initialized" << std::endl;
}

Renderer::~Renderer() {
    std::cout << "Renderer destroyed" << std::endl;
}

void Renderer::draw2D() {
    std::cout << "Drawing in 2D mode..." << std::endl;
    // OpenGL or Metal の2D描画処理
}

void Renderer::draw3D() {
    std::cout << "Drawing in 3D mode..." << std::endl;
    // OpenGL or Metal の3D描画処理
}