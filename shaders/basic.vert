#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec3 FragPos;
out vec3 Normal;

void main() {
    // Transform vertex position into world space
    vec4 worldPosition = model * vec4(aPos, 1.0);

    // Pass world-space position to the fragment shader
    FragPos = worldPosition.xyz;

    // Transform the normal using the inverse transpose of the model matrix
    mat3 normalMatrix = mat3(transpose(inverse(model)));
    Normal = normalize(normalMatrix * aNormal);

    // Transform vertex position into clip space
    gl_Position = projection * view * worldPosition;
}
