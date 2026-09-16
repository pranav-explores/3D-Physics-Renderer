// Fragment Shader Source

const char* FragmentShaderSource = R"(
#version 330 core

uniform vec3 LightWorldPos;
uniform vec4 LightColor;
uniform vec4 ObjectColor;

in vec3 VertexNormal;
in vec3 VertexWorldPos;

out vec4 FragColor;

void main() {
    vec3 LightDirection = normalize(LightWorldPos - VertexWorldPos);

    // VertexNormal is interpolated between the 3 vertex normals during the rasterization process when VertexNormal goes from vertex shader to fragment shader. So we need to normalize them again.

    vec3 Normal = normalize(VertexNormal);
    
    float intensity = 0.2f + 0.8f * max(dot(Normal, LightDirection), 0.0f); // Ambient lighting of 0.2f.

    // FragColor = vec4(0.1, 0.7, 0.9, 1.0);
    vec3 rgbColor = ObjectColor.rgb * LightColor.rgb * intensity;
    FragColor = vec4(rgbColor, ObjectColor.a);
}
)";