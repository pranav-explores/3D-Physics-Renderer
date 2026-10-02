#include "Arrow.hpp"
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










// Start

int main() {

    // Display Settings

    unsigned int width = 1920;
    unsigned int height = 1080;

    sf::Window window(sf::VideoMode({width, height}), "3D Renderer");
    
    // Loading OpenGL's functions in an SFML context.

    if (!gladLoadGL((GLADloadfunc)sf::Context::getFunction)) {
        return 1;
    }

    glEnable(GL_DEPTH_TEST); // Tells OpenGL to consider depth of the Bodies too.
    glViewport(0, 0, width, height); // OpenGL's drawing window.
    glClearColor(0.0, 0.0, 0.0, 1.0); // Background color.



    // Program variables

    sf::Clock clock;
    float time_scale = 1.0f; // Variable used to slow or speed time. Note: This affects the bodies only, camera speed remains independent and depends on actual time passed.
    float prev_time_scale = 1.0f; // Variable used for time_scale everytime you pause time.
    bool time_pause = false;
    int frame_count = 0; // Variable for the CheckTotalEnergy function.
    bool render_arrows = true;



    // Creating vertex arrays and buffers.

    Sphere sphere20_20(20u, 20u);
    BufferContainer sphere20_20set;
    sphere20_20set.ConfigPosNormUV(sphere20_20);

    Cylinder cylinder10;
    BufferContainer cylinder10set;
    cylinder10set.ConfigPosNormUV(cylinder10);

    Cone cone10;
    BufferContainer cone10set;
    cone10set.ConfigPosNormUV(cone10);

    Arrow arrow(cone10, cone10set, {1.4f, 3.0f, 1.4f}, cylinder10, cylinder10set, {0.36f, 2.0f, 0.36f});



    // Creating GPU texture holders.

    Texture earthTexture;
    earthTexture.Bind();
    earthTexture.PutData(Image("../demo_textures/earth.jpg"));
    earthTexture.Configure();
    earthTexture.Unbind();



    // Initializing objects.

    Camera camera(width, height);

    std::vector Bodies = {
        // Body(sphere20_20, sphere20_20set, {0.2f, 0.8f, 0.4f, 1.0f}, 10.0f, 1.0f, {-25.0f, 0.0f, -50.0f}, {0.0f, 0.0f, -50.0f}),
        // Body(sphere20_20, sphere20_20set, {0.7f, 0.1f, 0.8f, 1.0f}, 10.0f, 1.0f, {25.0f, 0.0f, -50.0f}, {0.0f, 0.0f, 50.0f}),
        Body(sphere20_20, sphere20_20set, &earthTexture, 5.0f, 0.5f, {0.0f, 0.0f, -75.0f}, {0.0f, 50.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f})
    };



    //  Lighting Settings

    float ambient_light_intensity = 1.0f;
    Light light(sphere20_20, sphere20_20set, {1.0f, 1.0f, 1.0f, 1.0f}, 3.0f, {5.0f, 5.0f, -5.0f});



    // World Settings

    // -> Present in "Physics.hpp".
    


    // Creating the shaders.

    VertexShader vertexShader;
    vertexShader.CreateImmediately(LitVertexShaderSource);

    FragmentShader fragmentShader;
    fragmentShader.CreateImmediately(LitFragmentShaderSource);

    ShaderProgram shaderProgram;
    shaderProgram.CreateImmediately(vertexShader.GetID(), fragmentShader.GetID());

    VertexShader lightVertexShader;
    lightVertexShader.CreateImmediately(UnlitVertexShaderSource);

    FragmentShader lightFragmentShader;
    lightFragmentShader.CreateImmediately(UnlitFragmentShaderSource);

    ShaderProgram lightShaderProgram;
    lightShaderProgram.CreateImmediately(lightVertexShader.GetID(), lightFragmentShader.GetID());



    // Creating uniform variables for sending C++ variables to the shaders.

    shaderProgram.Activate();

    shaderProgram.UniformMat4("proj", camera.proj);
    shaderProgram.UniformFloat("AmbientLightIntensity", ambient_light_intensity);
    shaderProgram.UniformVec3("LightWorldPos", light.pos);
    shaderProgram.UniformVec4("LightColor", light.color);

    shaderProgram.Deactivate();

    lightShaderProgram.Activate();

    lightShaderProgram.UniformMat4("model", light.model);
    lightShaderProgram.UniformMat3("normalModel", light.normal_model);
    lightShaderProgram.UniformVec3("LightPos", light.pos);
    lightShaderProgram.UniformVec4("LightColor", light.color);

    lightShaderProgram.Deactivate();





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
                    else {                    // Resume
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
            real_time = 0.0f;    // variable keeps running and accumulating, causing a huge jump in the bodies' positions. We prevent
        }                        // this by resetting dt back to 0 so it can run properly the next frame. 0.02 is based on 60fps.
        
        float sim_dt = real_time * time_scale; // This variable is used for updating the positions of the bodies. We don't use real_time for updating.



        // Updating the Bodies' data.

        UpdatePosVelAcc(Bodies, sim_dt);

        UpdateObjObjGravity(Bodies);

        UpdateObjObjCollisions(Bodies);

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

        for (int i = 0; i < Bodies.size(); i++) {
            Body& body1 = Bodies[i];

            // Binding the VAO and texture of the object.

            body1.buffer_container.vao.Bind();
            if (body1.has_texture == true) {
                body1.texture->Bind();
            }

            // Updating the uniform model variable.

            shaderProgram.UniformMat4("model", body1.model);
            shaderProgram.UniformMat3("normalModel", body1.normal_model);
            shaderProgram.UniformVec4("ObjectColor", body1.color);
            shaderProgram.UniformBool("HasTexture", body1.has_texture);

            // Drawing obj into the back frame buffer.

            glDrawElements(GL_TRIANGLES, body1.mesh.indices.size(), GL_UNSIGNED_INT, 0);

            // Drawing arrows for the attributes of the bodies if render_arrows = true.

            if (render_arrows == true) {
                std::vector<glm::vec3*> target_vectors = {
                    &body1.vel,
                    &body1.acc,
                    &body1.ang_vel,
                    &body1.ang_acc
                };
                std::vector<glm::vec4> colors = {
                    {0.3f, 0.85f, 1.0f, 1.0f},
                    {0.0f, 0.55f, 0.2f, 1.0f},
                    {0.75f, 0.4f, 1.0f, 1.0f},
                    {1.0f, 0.3f, 0.55f, 1.0f}
                };
                arrow.target_body = &body1;
                
                for (int i = 0; i < target_vectors.size(); i++) {
                    arrow.target_vector = target_vectors[i];
                    arrow.color = colors[i];

                    arrow.UpdateModelMatrix();

                    shaderProgram.UniformVec4("ObjectColor", arrow.color);
                    shaderProgram.UniformBool("HasTexture", arrow.has_texture);

                    arrow.head_buffer_container.vao.Bind();

                    shaderProgram.UniformMat4("model", arrow.head_model);
                    shaderProgram.UniformMat3("normalModel", arrow.head_normal_model);

                    glDrawElements(GL_TRIANGLES, arrow.head_mesh.indices.size(), GL_UNSIGNED_INT, 0);

                    arrow.tail_buffer_container.vao.Bind();

                    shaderProgram.UniformMat4("model", arrow.tail_model);
                    shaderProgram.UniformMat4("normalModel", arrow.tail_normal_model);

                    glDrawElements(GL_TRIANGLES, arrow.tail_mesh.indices.size(), GL_UNSIGNED_INT, 0);
                }
            }            
        }

        lightShaderProgram.Activate();

        light.buffer_container.vao.Bind();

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
    sphere20_20set.Delete();
    cylinder10set.Delete();
    cone10set.Delete();
    earthTexture.Delete();
}