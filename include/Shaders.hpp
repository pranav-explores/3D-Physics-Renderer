#pragma once

// #include "../shaders/vertex.glsl"
// #include "../shaders/fragment.glsl"
#include <glad/gl.h>
#include <glm/glm.hpp>



// Labelling the source code.

extern const char* LitVertexShaderSource;
extern const char* LitFragmentShaderSource;
extern const char* UnlitVertexShaderSource;
extern const char* UnlitFragmentShaderSource;



// Setting up the Vertex Shader.

class VertexShader {
    private:
        GLuint ID;

    public:
        VertexShader();

        void CreateImmediately(const char* Source);

        GLuint GetID() ;

        void PutSource(const char* Source);

        void Compile();

        void Delete();
};



// Setting up the Fragment Shader.

class FragmentShader {
    private:
        GLuint ID;

    public:
        FragmentShader();

        void CreateImmediately(const char* Source);

        GLuint GetID();

        void PutSource(const char* Source);

        void Compile();

        void Delete();
};



// Now to merge both the shaders

class ShaderProgram {
    private:
        GLuint ID;

    public:
        ShaderProgram();

        void CreateImmediately(GLuint VertexShaderID, GLuint FragmentShaderID);

        GLuint GetID();

        void AttachAndLink(GLuint VertexShaderID, GLuint FragmentShaderID);

        void Activate();

        void Deactivate();

        void UniformMat4(const GLchar* shader_variable_name, const glm::mat4& program_variable);

        void UniformMat3(const GLchar* shader_variable_name, const glm::mat3& program_variable);

        void UniformVec4(const GLchar* shader_variable_name, const glm::vec4& program_variable);

        void UniformVec3(const GLchar* shader_variable_name, const glm::vec3& program_variable);

        void UniformFloat(const GLchar* shader_variable_name, const GLfloat& program_variable);

        void UniformInt(const GLchar* shader_variable_name, const GLint& program_variable);

        void UniformBool(const GLchar* shader_variable_name, const GLboolean& program_variable);

        void Delete();
};