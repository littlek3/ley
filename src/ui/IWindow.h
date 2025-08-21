#pragma once
// IWindow.h
class IWindow {
public:
    virtual ~IWindow() = default;

    virtual void pollEvents() = 0;
    virtual void beginFrame() = 0;
    virtual void endFrame() = 0;
    virtual void shutdown() = 0;

    virtual void update() = 0;
    virtual void getSize(int& width, int& height) const = 0;
    virtual bool isMouseRightClicked() const = 0;
    virtual bool create(int width, int height, const char* title) = 0;
    virtual bool shouldClose() const = 0;
    virtual bool isKeyPressed(int key) const = 0;
    // ← これを追加
    virtual void getFramebufferSize(int& width, int& height) = 0;


    // フレームバッファサイズ取得
    virtual GLFWwindow* GetGLFWWindow() const = 0;
};
