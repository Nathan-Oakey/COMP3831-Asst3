#pragma once

#include <glad/glad.h> 

#include <string>

class Shader {
    public: 
        unsigned int ID;

        Shader(const char* vertexPath, const char* fragmentPath);

        void use() const;

    private: 
        std::string loadFile(const char* path);
        unsigned int compileShader(const char* source, GLenum type);
};
