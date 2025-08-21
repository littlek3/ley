#include "../ui/IWindow.h"
#include "CocoaWindow.h"
#include <memory>

int main(int argc, char* argv[]) {
    std::unique_ptr<IWindow> window = std::make_unique<CocoaWindow>();

    if (!window->create(800, 600, "Cocoa + OpenGL")) {
        return -1;
    }

    while (!window->shouldClose()) {
        window->update();

        // OpenGL の描画
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glBegin(GL_TRIANGLES);
            glColor3f(1,0,0); glVertex2f(-0.5f,-0.5f);
            glColor3f(0,1,0); glVertex2f(0.5f,-0.5f);
            glColor3f(0,0,1); glVertex2f(0.0f,0.5f);
        glEnd();

        // バッファ入れ替え (Cocoa 側で flushBuffer する)
        window->swapBuffers();
    }

    return 0;
}