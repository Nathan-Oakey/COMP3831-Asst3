#include "shader.h"

#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

Shader::Shader(const char* vertexPath, const char* fragmentPath) {
    // Load shader source files 
    string vertexCode = loadFile(vertexPath);
    string fragmentCode = loadFile(fragmentPath);

    // Compile the vertex and fragment shaders
    unsigned int vertex = compileShader(vertexCode.c_str(), GL_VERTEX_SHADER);
    unsigned int fragment = compileShader(fragmentCode.c_str(), GL_FRAGMENT_SHADER);

    // Create and link the shader program
    ID = glCreateProgram();

    glAttachShader(ID, vertex);
    glAttachShader(ID, fragment);

    glLinkProgram(ID);

    // Check for linking error
    int success;
    char infolog[512];

    glGetProgramiv(ID, GL_LINK_STATUS, &success);

    if (!success) {
        glGetProgramInfoLog(ID, 512, nullptr, infolog);
        cerr << "Shader linking failed:\n" << infolog << "\n";
    }

    // Individual shaders are no longer needed
    glDeleteShader(vertex);
    glDeleteShader(fragment);
}

string Shader::loadFile(const char* path) {
    ifstream file(path);
    
    if (!file.is_open()) {
        cerr << "Failed to open shader: " << path << "\n";
        return "";
    }

    // Read the entire file into a string
    stringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
}

unsigned int Shader::compileShader(const char* source, GLenum type) {
    unsigned int shader = glCreateShader(type);

    // Compile the shader source
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    int success;
    char infolog[512];

    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        glGetShaderInfoLog(shader, 512, nullptr, infolog);
        cerr << "Shader compilation failed:\n" << infolog << "\n";
    }

    return shader;
}

void Shader::use() const {
    glUseProgram(ID);
}

// Set shader uniforms
void Shader::setMat4(const string& name, const glm::mat4& mat) const {
    glUniformMatrix4fv(
        glGetUniformLocation(ID, name.c_str()),
        1,
        GL_FALSE,
        glm::value_ptr(mat)
    );
}

void Shader::setVec3(const string& name, const glm::vec3& vec) const {
    glUniform3fv(
        glGetUniformLocation(ID, name.c_str()),
        1,
        glm::value_ptr(vec)
    );
}

void Shader::setFloat(const string& name, float value) const {
    glUniform1f(
        glGetUniformLocation(ID, name.c_str()),
        value
    );
}
