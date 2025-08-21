#pragma once
#include "IWindow.h"
#include <GLFW/glfw3.h>

class GlfwWindowWithImGui : public IWindow {
public:
    GlfwWindowWithImGui();
    ~GlfwWindowWithImGui();

    void pollEvents() override;
    void beginFrame() override;
    void endFrame() override;
    void shutdown() override;

    void update() override;
    void getSize(int& width, int& height) const override;
    bool isMouseRightClicked() const override;
    bool create(int width, int height, const char* title) override;
    bool shouldClose() const override;
    bool isKeyPressed(int key) const override;

    GLFWwindow* GetGLFWWindow() const override;
    void getFramebufferSize(int& width, int& height) override;


private:
    GLFWwindow* m_window;
};
