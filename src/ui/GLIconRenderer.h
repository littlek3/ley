#ifndef GL_ICON_RENDERER_H
#define GL_ICON_RENDERER_H

#include "IconManager.h"
#include "GridLayout.h"

#include <vector>
#include <cstdint>

// macOS Core Profile 3.2 以上を想定（GLSL 150）
#if defined(__APPLE__)
  #include <OpenGL/gl3.h>
#else
  #include <GL/gl.h>
#endif

// 単純な OpenGL レンダラ：アイコンをカラー矩形として描画。
// 2D/3D（透視/正射）を切り替え可能。
class GLIconRenderer {
public:
    GLIconRenderer();
    ~GLIconRenderer();

    // GL コンテキストを current にした状態で呼んでください
    bool init();
    void shutdown();

    // ビューポート更新
    void setViewport(int width, int height);

    // 2D(false)/3D(true) 切替
    void setPerspective(bool enable);

    // グリッド設定
    void setGrid(std::size_t columns, float tilePx);

    // ページング：offset から count 件のアイコンを取得して描画
    void drawPage(const IconManager& mgr, std::uint64_t offset, std::size_t count);

private:
    GLuint prog_ = 0;
    GLuint vao_  = 0;
    GLuint vbo_  = 0;

    GLint uMVP_      = -1;
    GLint uColor_    = -1;

    int vpW_ = 1, vpH_ = 1;
    bool perspective_ = false;
    std::size_t columns_ = 8;
    float tilePx_ = 96.0f; // 1 アイコンのピクセル幅（正方）

    // ユーティリティ
    GLuint compileShader(GLenum type, const char* src);
    GLuint linkProgram(GLuint vs, GLuint fs);

    // NDC 変換（2D）：左上原点のピクセル座標 -> NDC
    void rectToNDC(float x, float y, float w, float h, float& x0, float& y0, float& x1, float& y1) const;

    // MVP の作成（簡易 2D/3D）
    void makeMVP_Ortho(float m[16]) const;
    void makeMVP_Perspective(float m[16]) const;

    // 4x4 行列ユーティリティ
    static void matIdentity(float m[16]);
    static void matMul(float out[16], const float a[16], const float b[16]);
    static void matTranslate(float m[16], float tx, float ty, float tz);
    static void matScale(float m[16], float sx, float sy, float sz);
    static void matPerspective(float m[16], float fovyRad, float aspect, float znear, float zfar);
    static void matOrtho(float m[16], float l, float r, float b, float t, float n, float f);
};

#endif // GL_ICON_RENDERER_H