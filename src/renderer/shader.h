  // シェーダーの読み込み・コンパイル・リンク管理

  #pragma once
#include <string>
#include <glad/glad.h>

class Shader {
public:
    unsigned int ID;
    Shader(const char* vertexSrc, const char* fragmentSrc);
    void use() const;
    void setMat4(const std::string &name, const float* value) const;
};