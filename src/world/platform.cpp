#include <vector>
#include <glm/gtc/matrix_transform.hpp>

#include "platform.h"

Platform::Platform(glm::vec3 position, float width, float depth, float height)
  : position(position), 
    width(width), 
    depth(depth), 
    height(height) {
    
    // Define a unit cube centred at the origin, with two triangles per face
    std::vector<glm::vec3> vertices = {
        // Front face
        {-0.5f, -0.5f,  0.5f},
        { 0.5f, -0.5f,  0.5f},
        { 0.5f,  0.5f,  0.5f},

        {-0.5f, -0.5f,  0.5f},
        { 0.5f,  0.5f,  0.5f},
        {-0.5f,  0.5f,  0.5f},

        // Back face
        { 0.5f, -0.5f, -0.5f},
        {-0.5f, -0.5f, -0.5f},
        {-0.5f,  0.5f, -0.5f},

        { 0.5f, -0.5f, -0.5f},
        {-0.5f,  0.5f, -0.5f},
        { 0.5f,  0.5f, -0.5f},

        // Left face
        {-0.5f, -0.5f, -0.5f},
        {-0.5f, -0.5f,  0.5f},
        {-0.5f,  0.5f,  0.5f},

        {-0.5f, -0.5f, -0.5f},
        {-0.5f,  0.5f,  0.5f},
        {-0.5f,  0.5f, -0.5f},

        // Right face
        { 0.5f, -0.5f,  0.5f},
        { 0.5f, -0.5f, -0.5f},
        { 0.5f,  0.5f, -0.5f},

        { 0.5f, -0.5f,  0.5f},
        { 0.5f,  0.5f, -0.5f},
        { 0.5f,  0.5f,  0.5f},

        // Top face
        {-0.5f,  0.5f,  0.5f},
        { 0.5f,  0.5f,  0.5f},
        { 0.5f,  0.5f, -0.5f},

        {-0.5f,  0.5f,  0.5f},
        { 0.5f,  0.5f, -0.5f},
        {-0.5f,  0.5f, -0.5f},

        // Bottom face
        {-0.5f, -0.5f, -0.5f},
        { 0.5f, -0.5f, -0.5f},
        { 0.5f, -0.5f,  0.5f},

        {-0.5f, -0.5f, -0.5f},
        { 0.5f, -0.5f,  0.5f},
        {-0.5f, -0.5f,  0.5f}
    };

    // Assign a constant outward-facing normal to each vertex of each face
    std::vector<glm::vec3> normals;

    // Front face
    for (int i = 0; i < 6; i++) normals.emplace_back(0.0f, 0.0f, 1.0f);

    // Back face
    for (int i = 0; i < 6; i++) normals.emplace_back(0.0f, 0.0f, -1.0f);

    // Left face
    for (int i = 0; i < 6; i++) normals.emplace_back(-1.0f, 0.0f, 0.0f);

    // Right face
    for (int i = 0; i < 6; i++) normals.emplace_back(1.0f, 0.0f, 0.0f);

    // Top face
    for (int i = 0; i < 6; i++) normals.emplace_back(0.0f, 1.0f, 0.0f);

    // Bottom face
    for (int i = 0; i < 6; i++) normals.emplace_back(0.0f, -1.0f, 0.0f);

    mesh = std::make_unique<Mesh>(vertices, normals);
}

void Platform::render(const Shader& shader, const Shader& wireframe, const glm::mat4& view, const glm::mat4& projection) const {
    // Construct the model matrix to position and scale the unit cube
    glm::mat4 model(1.0f);

    model = glm::translate(model, position);
    model = glm::scale(model, glm::vec3(width, height, depth));
    
    // Draw filled platform
    shader.use();

    shader.setMat4("model", model);
    shader.setMat4("view", view);
    shader.setMat4("projection", projection);

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    mesh->draw();

    // Overlay the platform with a wireframe outline
    wireframe.use();

    wireframe.setMat4("model", model);
    wireframe.setMat4("view", view);
    wireframe.setMat4("projection", projection);

    glEnable(GL_POLYGON_OFFSET_LINE);
    glPolygonOffset(-1.0f, -1.0f);

    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    mesh->draw();

    // Restore state
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDisable(GL_POLYGON_OFFSET_LINE);

}

// Getters
glm::vec3 Platform::getPosition() const {
    return position;
}

float Platform::getWidth() const {
    return width;
}

float Platform::getHeight() const {
    return height;
}

float Platform::getDepth() const {
    return depth;
}

// Check whether a point lies within the platform's horizontal bounds
bool Platform::containsHorizontal(float x, float z) const {
    return x >= position.x - width / 2.0f
        && x <= position.x + width / 2.0f
        && z >= position.z - depth / 2.0f
        && z <= position.z + depth / 2.0f;
}
