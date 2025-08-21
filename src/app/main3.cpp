// main.cpp
// macOS: OpenGL 3.2 Core + GLSL 150 / GLFW + GLAD + Dear ImGui
// 右クリック → 「新しいフォルダを作成」 → モーダルで名前入力 → 実ディレクトリ作成

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#define IMGUI_IMPL_OPENGL_LOADER_GLAD
#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"

#include <filesystem>
#include <vector>
#include <string>
#include <iostream>

struct FolderEntry {
    std::string name;
};

static std::vector<FolderEntry> g_folders;
static bool g_openCreatePopup = false;
static char g_newFolderName[256] = "New Folder";
static std::string g_statusMsg;
static std::filesystem::path g_basePath = std::filesystem::current_path(); // 作成先（カレント）

static void glfw_error_callback(int error, const char* description) {
    std::cerr << "GLFW Error " << error << ": " << description << std::endl;
}

int main() {
    // --- GLFW init ---
    glfwSetErrorCallback(glfw_error_callback);
    if (!glfwInit()) return -1;

    // macOS: Core Profile + ForwardCompat を必ず指定
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    GLFWwindow* window = glfwCreateWindow(1024, 640, "Finder風フォルダ作成UI (ImGui)", nullptr, nullptr);
    if (!window) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    // --- GLAD ---
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD\n";
        return -1;
    }

    // --- ImGui init ---
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;

    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    // macOSのGL 3.2 Coreでは GLSL 150 を使う
    ImGui_ImplOpenGL3_Init("#version 150");

    // 起動時にベースパス直下のディレクトリを簡易列挙（任意）
    try {
        for (auto& e : std::filesystem::directory_iterator(g_basePath)) {
            if (e.is_directory()) g_folders.push_back({ e.path().filename().string() });
        }
    } catch (...) {
        // 権限などで列挙に失敗しても無視
    }

    // --- Main loop ---
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        // ImGui frame begin
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // ==== メインUI ====
        ImGui::Begin("フォルダ操作");

        ImGui::Text("作成先: %s", g_basePath.string().c_str());
        if (ImGui::Button("作成先をカレントに戻す")) {
            g_basePath = std::filesystem::current_path();
        }
        ImGui::SameLine();
        if (ImGui::Button("再読み込み")) {
            g_folders.clear();
            try {
                for (auto& e : std::filesystem::directory_iterator(g_basePath)) {
                    if (e.is_directory()) g_folders.push_back({ e.path().filename().string() });
                }
                g_statusMsg = "再読み込み完了";
            } catch (const std::exception& ex) {
                g_statusMsg = std::string("再読み込み失敗: ") + ex.what();
            }
        }

        ImGui::Separator();

        // 右クリックでポップアップ（ウィンドウのどこでも）
        if (ImGui::BeginPopupContextWindow("MainContext", ImGuiPopupFlags_MouseButtonRight)) {
            if (ImGui::MenuItem("新しいフォルダを作成")) {
                // 入力初期値を毎回リセット
                std::snprintf(g_newFolderName, sizeof(g_newFolderName), "New Folder");
                g_openCreatePopup = true;
            }
            ImGui::EndPopup();
        }

        // フォルダ一覧
        ImGui::TextUnformatted("フォルダ一覧:");
        if (ImGui::BeginChild("folder_list", ImVec2(0, 0), true)) {
            for (const auto& f : g_folders) {
                ImGui::Image(nullptr, ImVec2(0, 0)); // 本物のアイコンは後で差し替え可
                ImGui::SameLine();
                ImGui::Text("%s", f.name.c_str());
            }
        }
        ImGui::EndChild();

        // ステータスメッセージ
        if (!g_statusMsg.empty()) {
            ImGui::Separator();
            ImGui::TextWrapped("%s", g_statusMsg.c_str());
        }

        ImGui::End();

        // ==== 新規フォルダ作成モーダル ====
        if (g_openCreatePopup) {
            ImGui::OpenPopup("新規フォルダ作成");
            g_openCreatePopup = false;
        }
        if (ImGui::BeginPopupModal("新規フォルダ作成", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::InputText("フォルダ名", g_newFolderName, IM_ARRAYSIZE(g_newFolderName));

            // EnterキーでOK
            bool okPressed = ImGui::IsKeyPressed(ImGuiKey_Enter);
            if (ImGui::Button("作成", ImVec2(120, 0)) || okPressed) {
                try {
                    std::filesystem::path target = g_basePath / g_newFolderName;
                    if (std::filesystem::exists(target)) {
                        g_statusMsg = "すでに存在します: " + target.string();
                    } else {
                        std::filesystem::create_directory(target);
                        g_folders.push_back({ target.filename().string() });
                        g_statusMsg = "作成しました: " + target.string();
                    }
                    ImGui::CloseCurrentPopup();
                } catch (const std::exception& ex) {
                    g_statusMsg = std::string("作成失敗: ") + ex.what();
                    // モーダルは残す（入力修正できるように）
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("キャンセル", ImVec2(120, 0))) {
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }

        // ---- Render ----
        ImGui::Render();
        int fbw, fbh;
        glfwGetFramebufferSize(window, &fbw, &fbh);
        glViewport(0, 0, fbw, fbh);
        glClearColor(0.10f, 0.10f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    // --- Cleanup ---
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}