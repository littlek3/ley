

// glad は最初にインクルードする
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"
#include "GlfwWindowWithImGui.h"

#include <stdexcept>

GlfwWindowWithImGui::GlfwWindowWithImGui() {
    if (!glfwInit()) {
        throw std::runtime_error("Failed to initialize GLFW");
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    m_window = glfwCreateWindow(800, 600, "ImGui + GLFW Window", nullptr, nullptr);
    if (!m_window) {
        glfwTerminate();
        throw std::runtime_error("Failed to create GLFW window");
    }

    glfwMakeContextCurrent(m_window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        throw std::runtime_error("Failed to initialize GLAD");
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(m_window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
}

GlfwWindowWithImGui::~GlfwWindowWithImGui() {
    shutdown();
}

void GlfwWindowWithImGui::pollEvents() {
    glfwPollEvents();
}

void GlfwWindowWithImGui::beginFrame() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}



void GlfwWindowWithImGui::endFrame() {
    ImGui::Render();
    int display_w, display_h;
    glfwGetFramebufferSize(m_window, &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    glfwSwapBuffers(m_window);
}

void GlfwWindowWithImGui::shutdown() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    if (m_window) {
        glfwDestroyWindow(m_window);
        m_window = nullptr;
    }
    glfwTerminate();
}

void GlfwWindowWithImGui::update() {
    // 必要ならロジック更新
}

void GlfwWindowWithImGui::getSize(int& width, int& height) const {
    glfwGetWindowSize(m_window, &width, &height);
}

void GlfwWindowWithImGui::getFramebufferSize(int& width, int& height) {
    glfwGetFramebufferSize(m_window, &width, &height);
}

bool GlfwWindowWithImGui::create(int width, int height, const char* title) {
    m_window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!m_window) return false;

    glfwMakeContextCurrent(m_window);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

    return true;
}

bool GlfwWindowWithImGui::isMouseRightClicked() const {
    return glfwGetMouseButton(m_window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS;
    
}

bool GlfwWindowWithImGui::shouldClose() const {
    return glfwWindowShouldClose(m_window);
}

bool GlfwWindowWithImGui::isKeyPressed(int key) const {
    return glfwGetKey(m_window, key) == GLFW_PRESS;
}

GLFWwindow* GlfwWindowWithImGui::GetGLFWWindow() const {
    return m_window; // メンバ名に注意
}