#include <glad/glad.h> // 必ず最初
#include <GLFW/glfw3.h>

// ImGui 本体
#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"

#include "IWindow.h"
#include "GlfwWindowWithImGui.h"
#include "views/View.h"
#include "views/ViewHierarchy.h"
#include "views/Button.h"

#include <iostream>
#include <filesystem>
#include <string>
#include <vector>
#include <stdexcept>

struct FolderEntry { std::string name; };
std::vector<FolderEntry> g_folders;
char g_newFolderName[256] = "New Folder";
bool g_openCreatePopup = false;
std::string g_statusMsg;
std::filesystem::path g_basePath = std::filesystem::current_path();

int main() {
    IWindow* window = new GlfwWindowWithImGui();
    if(!window->create(1024,640,"Aura風抽象化 + ImGui")) return -1;
    
    ViewHierarchy hierarchy;
    auto root = std::make_shared<View>();
    auto btn = std::make_shared<Button>("OK", [](){
    printf("Button clicked!\n");
    });
    btn->x = 50; btn->y = 50;
    root->AddChild(btn);
    hierarchy.root = root;

    try {
        for(auto& e : std::filesystem::directory_iterator(g_basePath)) {
            if(e.is_directory()) g_folders.push_back({ e.path().filename().string() });
        }
    } catch(...) {}

    while(!window->shouldClose()) {
        window->update();
        
        // 1. GLFWイベント処理
        glfwPollEvents();
        
        // 2. ImGuiフレーム開始
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        
        // ==== メインUI ====
        // --- 3. UI記述
        ImGui::Begin("フォルダ操作");
        ImGui::Text("作成先: %s", g_basePath.string().c_str());

        if(ImGui::BeginPopupContextWindow("MainContext", ImGuiPopupFlags_MouseButtonRight)) {
            if(ImGui::MenuItem("新しいフォルダを作成")) {
                std::snprintf(g_newFolderName,sizeof(g_newFolderName),"New Folder");
                g_openCreatePopup = true;
            }
            ImGui::EndPopup();
        }

        ImGui::TextUnformatted("フォルダ一覧:");
        if(ImGui::BeginChild("folder_list", ImVec2(0,0), true)) {
            for(const auto& f: g_folders) {
                ImGui::Text("%s", f.name.c_str());
            }
        }
        ImGui::EndChild();

        if(!g_statusMsg.empty()) {
            ImGui::Separator();
            ImGui::TextWrapped("%s", g_statusMsg.c_str());
        }

        ImGui::End();
        
        // ==== 新規フォルダモーダル ====
        if(g_openCreatePopup) { ImGui::OpenPopup("新規フォルダ作成"); g_openCreatePopup=false; }
        if(ImGui::BeginPopupModal("新規フォルダ作成", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::InputText("フォルダ名", g_newFolderName, IM_ARRAYSIZE(g_newFolderName));
            bool okPressed = window->isKeyPressed(GLFW_KEY_ENTER);
            if(ImGui::Button("作成",ImVec2(120,0)) || okPressed) {
                try {
                    std::filesystem::path target = g_basePath / g_newFolderName;
                    if(std::filesystem::exists(target)) g_statusMsg = "すでに存在します: "+target.string();
                    else {
                        std::filesystem::create_directory(target);
                        g_folders.push_back({ target.filename().string() });
                        g_statusMsg = "作成しました: "+target.string();
                    }
                    ImGui::CloseCurrentPopup();
                } catch(const std::exception& ex) {
                    g_statusMsg = std::string("作成失敗: ")+ex.what();
                }
            }
            ImGui::SameLine();
            if(ImGui::Button("キャンセル",ImVec2(120,0))) ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
        }
         
    

        
        
        // --- 4. フレームを閉じて描画命令を生成
        // ---- Render ----
        ImGui::Render();
        
        int fbw,fbh; window->getSize(fbw,fbh);
        glViewport(0,0,fbw,fbh);
        glClearColor(0.1f,0.1f,0.12f,1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        
       


        // --- 5. OpenGLでクリア
        int display_w, display_h;
        window->getFramebufferSize(display_w, display_h);
        glViewport(0, 0, display_w, display_h);



         // --- 6. ImGuiの描画データをレンダリング
         ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

         // ==== ViewFramework の描画 ====
         hierarchy.RenderAll();

         // マウスクリックを ImGui から View に橋渡しする例
         if (ImGui::IsMouseClicked(0)) {
           ImVec2 mp = ImGui::GetMousePos();
           hierarchy.HandleClick((int)mp.x, (int)mp.y);
}
     
        // GLFWのバッファを入れ替える
        glfwSwapBuffers(static_cast<GlfwWindowWithImGui*>(window)->GetGLFWWindow());// 内部GLFWへのアクセス

    
    
    } // while の終わり
    
    delete window;
    return 0;

    }
    // ← main関数 終了
    

    