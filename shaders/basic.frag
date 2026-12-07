#version 330 core

out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;

out FragColor;

uniform vec3 lightDirection;
uniform vec3 lightColor;
uniform vec3 objectColor;
uniform vec3 viewPos;

uniform float ambientStrength;
uniform float specularStrength;
uniform float shininess;



void main() {
    // Normalize the model
    vec3 norm = normalize(Normal);

    // Direction toward the light source
    vec3 lightDir = normalize(-lightDirection);

    // Ambient lighting
    vec3 ambient = ambientStrength * lightColor;

    // Diffuse lighting
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor;

    // Blinn-Phong specular lighting
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 halfwayDir = normalize(lightDir + viewDir);

    float spec = pow(max(dot(norm, halfwayDir), 0.0), shininess);

    vec3 specular = specularStrength * spec * lightColor;

    // Combine lighting components
    vec3 result = (ambient + diffuse) * objectColor + specular;

    FragColor = vec4(result, 1.0);
}
