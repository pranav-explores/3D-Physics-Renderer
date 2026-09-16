// Vertex Shader Source

const char* VertexShaderSource = R"(
#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;

uniform mat4 model;
uniform mat4 view;
uniform mat4 proj;

out vec3 VertexNormal;
out vec3 VertexWorldPos;

void main() {
    vec4 worldPos = model * vec4(position, 1.0);
    gl_Position = proj * view * worldPos;

    VertexNormal = normal;
    VertexWorldPos = worldPos.xyz; // Makes it into a 3D vector instead of 4D
}
)";