#include "Body.hpp"
#include "Buffers.hpp"
#include "Camera.hpp"
#include "Image.hpp"
#include "Light.hpp"
#include "Mesh.hpp"
#include "Physics.hpp"
#include "Shaders.hpp"
#include "Texture.hpp"
#include <SFML/Window.hpp>
#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <cmath>
#include <vector>
#include <iostream>
#include <algorithm>



// Display Settings

unsigned int width = 1920;
unsigned int height = 1080;



// Intializing objects.

Camera camera(width, height);
Sphere sphere;
Image earthImage("../demo_textures/earth.jpg");

std::vector Bodies = {
    Body(sphere, {0.2f, 0.8f, 0.4f, 1.0f}, 10.0f, 1.0f, {-25.0f, 0.0f, -50.0f}, {0.0f, 0.0f, -50.0f}),
    // Body(sphere, {0.7f, 0.1f, 0.8f, 1.0f}, 10.0f, 1.0f, {25.0f, 0.0f, -50.0f}, {0.0f, 0.0f, 50.0f}),
    Body(sphere, &earthImage, 5.0f, 0.5f, {0.0f, 0.0f, -75.0f}, {0.0f, 50.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f})
};



//  Setting up the light source for lighting calculations.

float ambient_light_intensity = 1.0f;
Light light(sphere, {5.0f, 5.0f, -5.0f}, {1.0f, 1.0f, 1.0f, 1.0f}, 3.0f);



// World settings

// -> Present in "Physics.hpp".



// Other variables

float time_scale = 1.0f; // Variable used to slow or speed time. Note: This affects the bodies only, camera speed remains independent and depends on actual time passed.
float prev_time_scale = 1.0f; // Variable used for time_scale everytime you pause time.
bool time_pause = false;
int frame_count = 0; // Variable for the CheckTotalEnergy function.










// Start

int main() {
    sf::Window window(sf::VideoMode({width, height}), "3D Renderer");

    sf::Clock clock;

    

    // To check if the program successfully OpenGL's functions.

    if (!gladLoadGL((GLADloadfunc)sf::Context::getFunction)) {
        return 1;
    }



    // Creating the shaders.

    VertexShader vertexShader;
    vertexShader.CreateImmediately(VertexShaderSource);

    FragmentShader fragmentShader;
    fragmentShader.CreateImmediately(FragmentShaderSource);

    ShaderProgram shaderProgram;
    shaderProgram.CreateImmediately(vertexShader.GetID(), fragmentShader.GetID());

    VertexShader lightVertexShader;
    lightVertexShader.CreateImmediately(LightVertexSource);

    FragmentShader lightFragmentShader;
    lightFragmentShader.CreateImmediately(LightFragmentSource);

    ShaderProgram lightShaderProgram;
    lightShaderProgram.CreateImmediately(lightVertexShader.GetID(), lightFragmentShader.GetID());



    // Creating vertex arrays and buffers.

    VAO vao;
    vao.Bind();

    VBO vbo;
    vbo.Bind();
    vbo.PutData(sphere);

    vao.ConfigureAttribute(
        0,
        3,
        8 * sizeof(float),
        0
    );
    vao.ConfigureAttribute(
        1,
        3,
        8 * sizeof(float),
        3 * sizeof(float)
    );
    vao.ConfigureAttribute(
        2,
        2,
        8 * sizeof(float),
        6 * sizeof(float)
    );
    vao.EnableAttributes({0, 1, 2});

    EBO ebo;
    ebo.Bind();
    ebo.PutData(sphere);

    vao.Unbind();
    vbo.Unbind();
    ebo.Unbind();



    // Creating GPU texture holders.

    Texture earthTexture;
    earthTexture.Bind();
    earthTexture.PutData(earthImage);
    earthTexture.Configure();
    earthTexture.Unbind();
    earthImage.Delete(); // To free up CPU space.



    // Creating uniform variables for sending C++ variables to the shaders.

    shaderProgram.Activate();

    shaderProgram.UniformMat4("proj", camera.proj);
    shaderProgram.UniformFloat("AmbientLightIntensity", ambient_light_intensity);
    shaderProgram.UniformVec3("LightWorldPos", light.pos);
    shaderProgram.UniformVec4("LightColor", light.color);

    shaderProgram.Deactivate();

    lightShaderProgram.Activate();

    lightShaderProgram.UniformMat4("model", light.model);
    lightShaderProgram.UniformVec3("LightPos", light.pos);
    lightShaderProgram.UniformVec4("LightColor", light.color);

    lightShaderProgram.Deactivate();



    // Visuals

    glEnable(GL_DEPTH_TEST); // Tells OpenGL to consider depth of the Bodies too.
    glViewport(0, 0, width, height); // OpenGL's drawing window.
    glClearColor(0.0, 0.0, 0.0, 1.0); // Background color.





    // Begin

    while (window.isOpen()) {
        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

        // Checking for time-adjustment inputs.

            if (event->is<sf::Event::KeyPressed>()) {
                auto key = event->getIf<sf::Event::KeyPressed>()->code;

                if (key == sf::Keyboard::Key::P) {
                    time_pause = !time_pause;

                    if (time_pause == true) { // Pause
                        prev_time_scale = time_scale;
                        time_scale = 0.0f;
                    }
                    else {                   // Resume
                        time_scale = prev_time_scale;
                    }
                }
            }
        }

        if (time_pause == false) { // Speed up or slow down only if not paused.
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RBracket)) { // Speed up
                time_scale = std::min(time_scale + 0.001f, 2.0f);
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LBracket)) { // Slow down
                time_scale = std::max(time_scale - 0.001f, 0.0f);
            }
        }

        float real_time = clock.restart().asSeconds();
        if (real_time > 0.02f) { // Whenever we left/right click the window's edge, the program pauses, due to which the real_time
            real_time = 0.0f;    // variable keeps running and accumulating, causing a huge jump in the bodies'positions we prevent
        }                        // this by resetting dt back to 0 so it can run properly the next frame. 0.02 is based on 60fps.
        
        float sim_dt = real_time * time_scale; // This variable is used for updating the positions of the bodies. We don't use real_time for updating.



        // Updating the Bodies' data.

        UpdateObjObjGravity(Bodies);

        UpdateObjObjCollisions(Bodies);

        UpdatePosVelAcc(Bodies, sim_dt);

        if (frame_count % 1200 == 0) {
          CheckTotalEnergy(Bodies);
          frame_count = 0;
        }
        frame_count++;

        // Updating the model matrices.

        for (int i = 0; i < Bodies.size(); i++) {
            Body& body1 = Bodies[i];

            body1.UpdateModelMatrix();
        }



        // Checking for keyboard and mouse inputs and updating the camera's position and orientation.

        camera.CheckInput(real_time);

        // Updating the view matrix.

        camera.UpdateViewMatrix();

        // Updating the view matrix uniform in the shader.

        shaderProgram.Activate();

        shaderProgram.UniformMat4("view", camera.view);
        
        

        // Clear color and depth data.

        glClear(GL_COLOR_BUFFER_BIT);
        glClear(GL_DEPTH_BUFFER_BIT);

        // Drawing and displaying.

        vao.Bind();
        earthTexture.Bind();

        for (int i = 0; i < Bodies.size(); i++) {
            Body& body1 = Bodies[i];

            // Updating the uniform model variable.

            shaderProgram.UniformMat4("model", body1.model);
            shaderProgram.UniformVec4("ObjectColor", body1.color);
            shaderProgram.UniformBool("HasTexture", body1.hasTexture);

            // Drawing obj into the back frame buffer.

            glDrawElements(GL_TRIANGLES, body1.mesh.indices.size(), GL_UNSIGNED_INT, 0);
        }

        lightShaderProgram.Activate();

        lightShaderProgram.UniformMat4("view", camera.view);
        lightShaderProgram.UniformMat4("proj", camera.proj);

        glDrawElements(GL_TRIANGLES, light.mesh.indices.size(), GL_UNSIGNED_INT, 0);



        // Displaying the frame by switching the front and back frame buffers.

        window.display();
    }

    // Deleting to keep it clean.

    vertexShader.Delete();
    fragmentShader.Delete();
    shaderProgram.Delete();
    lightShaderProgram.Delete();
    vao.Delete();
    vbo.Delete();
    ebo.Delete();
    earthTexture.Delete();
}