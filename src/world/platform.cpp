#include <vector>
#include <glm/gtc/matrix_transform.hpp>

#include "platform.h"

Platform::Platform(glm::vec3 position, float width, float depth, float height)
  : position(position), 
    width(width), 
    depth(depth), 
    height(height) {
    
    // Unit cube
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

    mesh = std::make_unique<Mesh>(vertices);
}

void Platform::render(const Shader& shader, const Shader& wireframe, const glm::mat4& view, const glm::mat4& projection) {
    // Position and scale the unit cube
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

    // Draw black wireframe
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

bool Platform::containsHorizontal(float x, float z) const {
    return x >= position.x - width / 2.0f
        && x <= position.x + width / 2.0f
        && z >= position.z - depth / 2.0f
        && z <= position.z + depth / 2.0f;
}
