#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "InfoSpace.h" // あなたのInfoSpace定義を分離しておく

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

int main() {
    if (!glfwInit()) {
        std::cerr << "GLFW初期化失敗\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "InfoSpace OpenGL View", NULL, NULL);
    if (!window) {
        std::cerr << "ウィンドウ作成失敗\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "GLAD初期化失敗\n";
        return -1;
    }

    // ==== InfoSpaceデータ初期化 ====
    InfoSpace space;
    auto world = space.get_root();
    auto japan = space.add_region("Japan", world, GeoAABB{20.0, 46.0, 122.0, 154.0});
    auto tokyo = space.add_region("Tokyo", japan, GeoAABB{35.5, 35.9, 139.5, 139.9});
    InfoItem item;
    item.id = "item-001";
    item.title = "テストポイント";
    item.location = {35.68, 139.76, 0};
    item.tags = {"観光"};
    space.add_item(item);

    // ==== メインループ ====
    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // TODO: space内の地点を描画
        // 経度・緯度をスクリーン座標に変換して点やテキストを描く

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}