#include <stdexcept>

#include "mesh.h"

Mesh::Mesh(const std::vector<glm::vec3>& vertices, const std::vector<glm::vec3>& normals)
    : VAO(0), VBO(0), NBO(0), vertexCount(static_cast<unsigned int>(vertices.size())) {

    // Number of vertices and number of normals must match
    if (vertices.size() != normals.size()) {
        throw std::invalid_argument("Vertex and normal counts must match");
    }

    // Generate the vertex array object and buffers for positions and normals
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &NBO);

    glBindVertexArray(VAO);

    // Position buffer
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(glm::vec3),
        vertices.data(),
        GL_STATIC_DRAW
    );

    // Configure the vertex attribute for positions
    glVertexAttribPointer(
        0, 
        3, 
        GL_FLOAT,
        GL_FALSE,
        sizeof(glm::vec3),
        (void*)0
    );

    glEnableVertexAttribArray(0);

    // Normal buffer
    glBindBuffer(GL_ARRAY_BUFFER, NBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        normals.size() * sizeof(glm::vec3),
        normals.data(),
        GL_STATIC_DRAW
    );


    // Configure the vertex attribute for normals
    glVertexAttribPointer(
        1,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(glm::vec3),
        (void*)0
    );

    glEnableVertexAttribArray(1);

    // Unbind the VAO after configuring the vertex attributes
    glBindVertexArray(0);
}

Mesh::~Mesh() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &NBO);
}

void Mesh::draw() const {
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    glBindVertexArray(0);
}
