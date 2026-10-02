#include "Shaders.hpp"
#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>



// Vertex Shader Source

const char* LitVertexShaderSource = R"(
#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec2 texCoord;

uniform mat4 model;
uniform mat3 normalModel;
uniform mat4 view;
uniform mat4 proj;

out vec3 VertexNormal;
out vec3 VertexWorldPos;
out vec2 VertexTexCoord;

void main() {
    vec4 worldPos = model * vec4(position, 1.0);
    gl_Position = proj * view * worldPos;

    VertexNormal = normalModel * normal; // Normals need to transform aswell as the body won't be aligned with its normals after its transformation.
    VertexWorldPos = worldPos.xyz; // Makes it into a 3D vector instead of 4D

    VertexTexCoord = texCoord;
}
)";



// Fragment Shader Source

const char* LitFragmentShaderSource = R"(
#version 330 core

uniform float AmbientLightIntensity;
uniform vec3 LightWorldPos;
uniform vec4 LightColor;
uniform vec4 ObjectColor;
uniform bool HasTexture;
uniform sampler2D Texture;

in vec3 VertexNormal;
in vec3 VertexWorldPos;
in vec2 VertexTexCoord;

out vec4 FragColor;

void main() {
    // Selecting between texture and solid color

    vec4 baseColor;

    if (HasTexture == true) {
        baseColor = texture(Texture, VertexTexCoord);
    }
    else {
        baseColor = ObjectColor;
    }

    // Lighting

    vec3 LightDirection = normalize(LightWorldPos - VertexWorldPos);
    vec3 normal = normalize(VertexNormal); // VertexNormal is interpolated between the 3 vertex normals during the rasterization process when VertexNormal goes from vertex shader to fragment shader. So we need to normalize them again.
    float intensity = AmbientLightIntensity + (1.0f - AmbientLightIntensity) * max(dot(normal, LightDirection), 0.0f); // Ambient lighting of 0.2f.
    vec3 rgbColor = baseColor.rgb * LightColor.rgb * intensity;

    FragColor = vec4(rgbColor, baseColor.a);
}
)";



const char* UnlitVertexShaderSource = R"(
#version 330 core

layout (location = 0) in vec3 LightPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 proj;

void main() {
    gl_Position = proj * view * model * vec4(LightPos, 1.0);
}
)";



const char* UnlitFragmentShaderSource = R"(
#version 330 core

uniform vec4 LightColor;

out vec4 FragColor;

void main() {
    FragColor = LightColor;
}
)";



// Setting up the Vertex Shader.

VertexShader::VertexShader()
    : ID(glCreateShader(GL_VERTEX_SHADER)) {

}

void VertexShader::CreateImmediately(const char* Source) {
    PutSource(Source);
    Compile();
}

GLuint VertexShader::GetID() {
    return ID;
}

void VertexShader::PutSource(const char* Source) {
    glShaderSource(
        ID,                  // Which shader.
        1,                   // No. of source strings (Source is the string written in VertexShaderSource)
        &Source,             // Where the source string is.
        nullptr              // Source, i.e string, length (Let OpenGL figure it out).
    );
}

void VertexShader::Compile() {
    glCompileShader(ID);
}

void VertexShader::Delete() {
    glDeleteShader(ID);
}



// Setting up the Fragment Shader.

FragmentShader::FragmentShader()
    : ID(glCreateShader(GL_FRAGMENT_SHADER)) {

}

void FragmentShader::CreateImmediately(const char* Source) {
    PutSource(Source);
    Compile();
}

GLuint FragmentShader::GetID() {
    return ID;
}

void FragmentShader::PutSource(const char* Source) {
    glShaderSource(
        ID,                  // Which shader.
        1,                   // No. of source strings (Source is the string written in VertexShaderSource)
        &Source,             // Where the source string is.
        nullptr              // Source, i.e string, length (Let OpenGL figure it out).
    );
}

void FragmentShader::Compile() {
    glCompileShader(ID);
}

void FragmentShader::Delete() {
    glDeleteShader(ID);
}



// Now to merge both the shaders

ShaderProgram::ShaderProgram()
    : ID(glCreateProgram()) {

}

void ShaderProgram::CreateImmediately(GLuint VertexShaderID, GLuint FragmentShaderID) {
    AttachAndLink(VertexShaderID, FragmentShaderID);
    Activate();
}

GLuint ShaderProgram::GetID() {
    return ID;
}

void ShaderProgram::AttachAndLink(GLuint VertexShaderID, GLuint FragmentShaderID) {
    glAttachShader(ID, VertexShaderID);
    glAttachShader(ID, FragmentShaderID);
    glLinkProgram(ID);
}

void ShaderProgram::Activate() {
    glUseProgram(ID);
}

void ShaderProgram::Deactivate() {
    glUseProgram(0);
}

void ShaderProgram::UniformMat4(const GLchar* shader_variable_name, const glm::mat4& program_variable) {
    glUniformMatrix4fv(glGetUniformLocation(ID, shader_variable_name), 1, GL_FALSE, glm::value_ptr(program_variable));
}

void ShaderProgram::UniformMat3(const GLchar* shader_variable_name, const glm::mat3& program_variable)  {
    glUniformMatrix3fv(glGetUniformLocation(ID, shader_variable_name), 1, GL_FALSE, glm::value_ptr(program_variable));
}

void ShaderProgram::UniformVec4(const GLchar* shader_variable_name, const glm::vec4& program_variable) {
    glUniform4fv(glGetUniformLocation(ID, shader_variable_name), 1, glm::value_ptr(program_variable));
}

void ShaderProgram::UniformVec3(const GLchar* shader_variable_name, const glm::vec3& program_variable) {
    glUniform3fv(glGetUniformLocation(ID, shader_variable_name), 1, glm::value_ptr(program_variable));
}

void ShaderProgram::UniformFloat(const GLchar* shader_variable_name, const GLfloat& program_variable) {
    glUniform1f(glGetUniformLocation(ID, shader_variable_name), program_variable);
}

void ShaderProgram::UniformInt(const GLchar* shader_variable_name, const GLint& program_variable) {
    glUniform1i(glGetUniformLocation(ID, shader_variable_name), program_variable);
}

void ShaderProgram::UniformBool(const GLchar* shader_variable_name, const GLboolean& program_variable) {
    glUniform1i(glGetUniformLocation(ID, shader_variable_name), GLint(program_variable));
}

void ShaderProgram::Delete() {
    glDeleteProgram(ID);
}