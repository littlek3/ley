#include "GLIconRenderer.h"
#include <cmath>
#include <cstdio>

// ====== シェーダ（macOS Core Profile 3.2: GLSL 150） ======
static const char* VS_SRC = R"(#version 150
in vec2 aPos;       // 単位正方形の頂点 [-0.5,0.5]^2
uniform mat4 uMVP;
uniform vec3 uColor;
out vec3 vColor;
void main() {
    vColor = uColor;
    gl_Position = uMVP * vec4(aPos, 0.0, 1.0);
}
)";

static const char* FS_SRC = R"(#version 150
in vec3 vColor;
out vec4 FragColor;
void main() {
    FragColor = vec4(vColor, 1.0);
}
)";

// ====== 小ユーティリティ ======
static void setUniformMat4(GLint loc, const float m[16]) {
    glUniformMatrix4fv(loc, 1, GL_FALSE, m);
}

GLIconRenderer::GLIconRenderer() {}
GLIconRenderer::~GLIconRenderer() { shutdown(); }

GLuint GLIconRenderer::compileShader(GLenum type, const char* src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);
    GLint ok = GL_FALSE;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[2048];
        glGetShaderInfoLog(s, sizeof(log), nullptr, log);
        std::fprintf(stderr, "Shader compile error: %s\n", log);
        glDeleteShader(s);
        return 0;
    }
    return s;
}

GLuint GLIconRenderer::linkProgram(GLuint vs, GLuint fs) {
    GLuint p = glCreateProgram();
    glAttachShader(p, vs);
    glAttachShader(p, fs);
    glBindAttribLocation(p, 0, "aPos"); // location=0 を aPos に割当
    glLinkProgram(p);
    GLint ok = GL_FALSE;
    glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[2048];
        glGetProgramInfoLog(p, sizeof(log), nullptr, log);
        std::fprintf(stderr, "Program link error: %s\n", log);
        glDeleteProgram(p);
        return 0;
    }
    return p;
}

bool GLIconRenderer::init() {
    GLuint vs = compileShader(GL_VERTEX_SHADER, VS_SRC);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, FS_SRC);
    if (!vs || !fs) return false;

    prog_ = linkProgram(vs, fs);
    glDeleteShader(vs);
    glDeleteShader(fs);
    if (!prog_) return false;

    uMVP_   = glGetUniformLocation(prog_, "uMVP");
    uColor_ = glGetUniformLocation(prog_, "uColor");

    // 単位正方形の頂点（NDC 中心を原点、幅/高さ=1）
    // 実描画時に MVP でスケール・移動
    const float quad[] = {
        -0.5f, -0.5f,
         0.5f, -0.5f,
         0.5f,  0.5f,
        -0.5f,  0.5f
    };
    const GLushort idx[] = { 0,1,2, 2,3,0 };

    glGenVertexArrays(1, &vao_);
    glBindVertexArray(vao_);

    glGenBuffers(1, &vbo_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);

    // index は VAO 外でも可。簡略化のため glDrawArrays に変更
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2*sizeof(float), (void*)0);

    glBindVertexArray(0);

    return true;
}

void GLIconRenderer::shutdown() {
    if (vbo_) { glDeleteBuffers(1, &vbo_); vbo_ = 0; }
    if (vao_) { glDeleteVertexArrays(1, &vao_); vao_ = 0; }
    if (prog_) { glDeleteProgram(prog_); prog_ = 0; }
}

void GLIconRenderer::setViewport(int w, int h) { vpW_ = (w>0? w:1); vpH_ = (h>0? h:1); }
void GLIconRenderer::setPerspective(bool e) { perspective_ = e; }
void GLIconRenderer::setGrid(std::size_t columns, float tilePx) {
    columns_ = (columns ? columns : 1);
    tilePx_  = (tilePx  > 0 ? tilePx  : 64.0f);
}

void GLIconRenderer::rectToNDC(float x, float y, float w, float h, float& x0, float& y0, float& x1, float& y1) const {
    // Cocoa は左上原点（y 下向き）だが、ここではピクセル座標から NDC に線形変換
    float L =  2.0f * (x / vpW_) - 1.0f;
    float R =  2.0f * ((x + w) / vpW_) - 1.0f;
    float T =  1.0f - 2.0f * (y / vpH_);
    float B =  1.0f - 2.0f * ((y + h) / vpH_);
    x0 = L; x1 = R; y0 = B; y1 = T; // （下,上）順に注意
}

void GLIconRenderer::makeMVP_Ortho(float m[16]) const {
    matOrtho(m, -1, 1, -1, 1, -1, 1);
}
void GLIconRenderer::makeMVP_Perspective(float m[16]) const {
    float proj[16], view[16], model[16], pv[16];
    matPerspective(proj, 45.0f * 3.1415926f/180.0f, (float)vpW_/(float)vpH_, 0.1f, 100.0f);
    matIdentity(view);
    matTranslate(view, 0, 0, -5.0f);
    matIdentity(model);
    matMul(pv, proj, view);
    matMul(m, pv, model);
}

void GLIconRenderer::drawPage(const IconManager& mgr, std::uint64_t offset, std::size_t count) {
    IconPage page = mgr.fetch(offset, count);
    if (page.items.empty()) return;

    glViewport(0, 0, vpW_, vpH_);
    glEnable(GL_DEPTH_TEST);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(prog_);
    glBindVertexArray(vao_);

    // ベース MVP（2D は単位、3D は透視）
    float baseMVP[16];
    if (perspective_) makeMVP_Perspective(baseMVP);
    else              makeMVP_Ortho(baseMVP);

    // レイアウト
    auto positions = gridLayout(page.items.size(), columns_);

    for (std::size_t i = 0; i < page.items.size(); ++i) {
        const auto& ic = page.items[i];
        std::size_t row = positions[i].first;
        std::size_t col = positions[i].second;

        // ピクセル座標（左上原点）
        float x = col * tilePx_ + 16.0f; // 左余白
        float y = row * tilePx_ + 16.0f; // 上余白
        float w = tilePx_ - 12.0f;
        float h = tilePx_ - 12.0f;

        // 2D: NDC にスケール＆平行移動
        float model[16]; matIdentity(model);
        if (!perspective_) {
            float x0,y0,x1,y1;
            rectToNDC(x, y, w, h, x0,y0,x1,y1);
            // NDC 正方形 [-0.5,0.5] を (x0,x1,y0,y1) に写像
            float sx = (x1 - x0);
            float sy = (y1 - y0);
            float tx = (x0 + x1) * 0.5f;
            float ty = (y0 + y1) * 0.5f;
            matScale(model, sx, sy, 1.0f);
            matTranslate(model, tx, ty, 0.0f);
        } else {
            // 3D: 行/列をワールド座標にマップ（簡易）
            float tx = (float)col * 1.1f - 3.0f;
            float ty = (float)row * -1.1f + 2.5f;
            float tz = 0.0f;
            matScale(model, 0.9f, 0.9f, 0.9f);
            matTranslate(model, tx, ty, tz);
        }

        float mvp[16]; matMul(mvp, baseMVP, model);
        setUniformMat4(uMVP_, mvp);

        // 適当な色（id に基づく擬似乱数）
        float r = ((ic.id * 1103515245u + 12345u) & 0xFF) / 255.0f;
        float g = ((ic.id * 2654435761u) & 0xFF) / 255.0f;
        float b = ((ic.id * 2246822519u) & 0xFF) / 255.0f;
        glUniform3f(uColor_, r, g, b);

        // 2三角形で描画
        glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
    }

    glBindVertexArray(0);
    glUseProgram(0);
}

// ====== 行列ユーティリティ ======
void GLIconRenderer::matIdentity(float m[16]) {
    for(int i=0;i<16;++i) m[i] = 0.0f;
    m[0]=m[5]=m[10]=m[15]=1.0f;
}
void GLIconRenderer::matMul(float out[16], const float a[16], const float b[16]) {
    float r[16];
    for (int i=0;i<4;i++)
        for (int j=0;j<4;j++) {
            r[i*4+j] = 0.0f;
            for (int k=0;k<4;k++) r[i*4+j] += a[i*4+k]*b[k*4+j];
        }
    for (int i=0;i<16;i++) out[i]=r[i];
}
void GLIconRenderer::matTranslate(float m[16], float tx, float ty, float tz) {
    float t[16]; matIdentity(t);
    t[12]=tx; t[13]=ty; t[14]=tz;
    matMul(m, t, m);
}
void GLIconRenderer::matScale(float m[16], float sx, float sy, float sz) {
    float s[16]; matIdentity(s);
    s[0]=sx; s[5]=sy; s[10]=sz;
    matMul(m, s, m);
}
void GLIconRenderer::matPerspective(float m[16], float fovyRad, float aspect, float znear, float zfar) {
    matIdentity(m);
    float f = 1.0f / std::tan(fovyRad * 0.5f);
    m[0] = f / aspect;
    m[5] = f;
    m[10] = (zfar + znear) / (znear - zfar);
    m[11] = -1.0f;
    m[14] = (2.0f * zfar * znear) / (znear - zfar);
    m[15] = 0.0f;
}
void GLIconRenderer::matOrtho(float m[16], float l, float r, float b, float t, float n, float f) {
    matIdentity(m);
    m[0]  = 2.0f/(r-l);
    m[5]  = 2.0f/(t-b);
    m[10] = -2.0f/(f-n);
    m[12] = -(r+l)/(r-l);
    m[13] = -(t+b)/(t-b);
    m[14] = -(f+n)/(f-n);
}