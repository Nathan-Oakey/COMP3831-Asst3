#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>

class Mesh {
public:
    Mesh(const std::vector<glm::vec3>& vertices, const std::vector<glm::vec3>& normals);
    ~Mesh();

    void draw() const;

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

private:
    unsigned int VAO;
    unsigned int VBO;
    unsigned int NBO;
    unsigned int vertexCount;
};

