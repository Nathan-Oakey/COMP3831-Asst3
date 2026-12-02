#pragma once

#include <glad/glad.h> 
#include <glm/glm.hpp>
#include <string>

class Shader {
    public: 
        unsigned int ID;

        Shader(const char* vertexPath, const char* fragmentPath);
        void use() const;
        void setMat4(const std::string &name, const glm::mat4 &mat) const;

    private: 
        std::string loadFile(const char* path);
        unsigned int compileShader(const char* source, GLenum type);
};
