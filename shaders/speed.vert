#version 330 core

layout (location = 0) in vec2 aPos;

out vec2 TexCoords;

void main() {
    // Convert vertex positions from [-1, 1] to texture coordinates [0, 1]
    TexCoords = aPos * 0.5 + 0.5;

    // Set the vertex position directly in clip space
    gl_Position = vec4(aPos, 0.0, 1.0);
}
