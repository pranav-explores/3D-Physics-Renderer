#include "Arrow.hpp"
#include "Body.hpp"
#include "Buffers.hpp"
#include "Camera.hpp"
#include "Graphing.hpp"
#include "Image.hpp"
#include "Light.hpp"
#include "Mesh.hpp"
#include "Physics.hpp"
#include "Shaders.hpp"
#include "Texture.hpp"
#include "UI.hpp"
#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <cmath>
#include <vector>
#include <iostream>
#include <algorithm>
#include <imgui.h>
#include <imgui-SFML.h>
#include <implot.h>









// Start

int main() {

    // Display Settings

    unsigned int width = 1920;
    unsigned int height = 1080;

    sf::RenderWindow window(sf::VideoMode({width, height}), "3D Renderer");
    
    // Loading OpenGL's functions in an SFML context.

    if (gladLoadGL((GLADloadfunc)sf::Context::getFunction) == false) {
        return 1;
    }

    if (ImGui::SFML::Init(window) == false) {
        return 1;
    }

    ImPlot::CreateContext();

    

    glEnable(GL_DEPTH_TEST); // Tells OpenGL to consider depth of the Bodies too.
    glViewport(0, 0, width, height); // OpenGL's drawing window.
    glClearColor(0.0, 0.0, 0.0, 1.0); // Background color.



    // Program variables

    sf::Clock clock;
    float time_scale = 1.0f; // Variable used to slow or speed time. Note: This affects the bodies only, camera speed remains independent and depends on actual time passed.
    float sim_dt;
    bool time_pause = true;
    int frame_count = 0; // Variable for the CheckTotalEnergy function.
    bool render_arrows = true;
    bool window_focused = true;
    bool left_click = false;
    bool orbital_mode = false;
    Body* selected_body = nullptr;
    float elapsed_sim_time = 0.0f;
    float delta_wheel = 0.0f;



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
        Body(sphere20_20, sphere20_20set, {0.2f, 0.8f, 0.4f, 1.0f}, 10.0f, 1.0f, {-25.0f, 0.0f, -50.0f}, {0.0f, 0.0f, -50.0f}),
        Body(sphere20_20, sphere20_20set, {0.7f, 0.1f, 0.8f, 1.0f}, 10.0f, 1.0f, {25.0f, 0.0f, -50.0f}, {0.0f, 0.0f, 50.0f}),
        Body(sphere20_20, sphere20_20set, &earthTexture, 5.0f, 0.5f, {0.0f, 0.0f, -75.0f}, {0.0f, 50.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f})
    };



    //  Lighting Settings

    float ambient_light_intensity = 0.2f;
    Light light(sphere20_20, sphere20_20set, {1.0f, 1.0f, 1.0f, 1.0f}, 3.0f, {5.0f, 5.0f, -5.0f});



    // World Settings

    // -> Present in "Physics.hpp".



    // Graphing variables

    GraphData kinetic_energy("Kinetic");
    GraphData potential_energy("Potential");
    GraphData total_energy("Total");
    std::vector<GraphData*> energy_graph_data_container = {
        &kinetic_energy,
        &potential_energy,
        &total_energy
    };
    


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
            ImGui::SFML::ProcessEvent(window, *event);

            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (event->is<sf::Event::FocusLost>()) {
                window_focused = false;
            }

            if (event->is<sf::Event::FocusGained>()) {
                window_focused = true;
            }

            if (event->is<sf::Event::MouseButtonPressed>()) {
                auto button = event->getIf<sf::Event::MouseButtonPressed>()->button;

                if (button == sf::Mouse::Button::Left) {
                    left_click = true;
                }
            }

            if (event->is<sf::Event::MouseButtonReleased>()) {
                auto button = event->getIf<sf::Event::MouseButtonReleased>()->button;

                if (button == sf::Mouse::Button::Left) {
                    left_click = false;
                }
            }

            if (event->is<sf::Event::MouseWheelScrolled>()) {
                delta_wheel = event->getIf<sf::Event::MouseWheelScrolled>()->delta;
            }

        // Checking for time-adjustment inputs.

            if (event->is<sf::Event::KeyPressed>()) {
                auto key = event->getIf<sf::Event::KeyPressed>()->code;

                if (key == sf::Keyboard::Key::P) {
                    time_pause = !time_pause;
                    show_settings_panel = false;
                }
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RBracket)) { // Speed up
            time_scale = std::min(time_scale + 0.001f, 2.0f);

            popup_elapsed_time = 0.0f;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LBracket)) { // Slow down
            time_scale = std::max(time_scale - 0.001f, 0.001f);

            popup_elapsed_time = 0.0f;
        }

        float real_time = clock.restart().asSeconds();
        if (real_time > 0.02f) { // Whenever we left/right click the window's edge, the program pauses, due to which the real_time
            real_time = 0.0f;    // variable keeps running and accumulating, causing a huge jump in the bodies' positions. We prevent
        }                        // this by resetting dt back to 0 so it can run properly the next frame. 0.02 is based on 60fps.
        
        if (time_pause == true) {
            sim_dt = 0.0f;
        }
        else {
            sim_dt = real_time * time_scale; // This variable is used for updating the positions of the bodies. We don't use real_time for updating.
        }
        elapsed_sim_time += sim_dt;



        // Updating the Bodies' data.

        UpdatePosVelAcc(Bodies, sim_dt);

        UpdateObjObjGravity(Bodies);

        UpdateObjObjCollisions(Bodies);

        // if (frame_count % 1200 == 0) {
        //   CheckTotalEnergy(Bodies);
        //   frame_count = 0;
        // }
        // frame_count++;

        // Updating the model matrices.

        for (int i = 0; i < Bodies.size(); i++) {
            Body& body1 = Bodies[i];

            body1.UpdateModelMatrix();
        }



        // Checking for keyboard and mouse inputs and updating the camera's position and orientation.

        camera.CheckInput(window, real_time, !orbital_mode and window_focused, !ImGui::GetIO().WantCaptureMouse and window_focused);

        if ((selected_body != nullptr) and (orbital_mode == true)) {
            if (window_focused == true) {
                camera.Orbital(selected_body, delta_wheel, real_time);
            }
            else {
                camera.Orbital(selected_body, 0.0f, real_time);
            }
        }
        delta_wheel = 0.0f;

        // Updating the view and projection matrices.

        camera.UpdateViewMatrix();
        camera.UpdateProjMatrix();

        // Updating the view and projection matrices uniforms in the shader.

        shaderProgram.Activate();

        shaderProgram.UniformMat4("view", camera.view);
        shaderProgram.UniformMat4("proj", camera.proj);
        
        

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

            // Drawing arrows for the attributes of the bodies if render_arrows == true.

            if (render_arrows == true) {
                arrow.target_body = &body1;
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
                std::vector<bool> vectors_to_draw = {
                    body1.show_vel,
                    body1.show_acc,
                    body1.show_ang_vel,
                    body1.show_ang_acc
                };

                for (int i = 0; i < target_vectors.size(); i++) {
                    if (vectors_to_draw[i] == true) {
                        arrow.target_vector = target_vectors[i];
                        arrow.color = colors[i];

                        arrow.UpdateModelMatrix();

                        if (arrow.null_vector == false) {

                            shaderProgram.UniformVec4("ObjectColor", arrow.color);
                            shaderProgram.UniformBool("HasTexture", arrow.has_texture);

                            arrow.head_buffer_container.vao.Bind();

                            shaderProgram.UniformMat4("model", arrow.head_model);
                            shaderProgram.UniformMat3("normalModel", arrow.head_normal_model);

                            glDrawElements(GL_TRIANGLES, arrow.head_mesh.indices.size(), GL_UNSIGNED_INT, 0);

                            arrow.tail_buffer_container.vao.Bind();

                            shaderProgram.UniformMat4("model", arrow.tail_model);
                            shaderProgram.UniformMat3("normalModel", arrow.tail_normal_model);

                            glDrawElements(GL_TRIANGLES, arrow.tail_mesh.indices.size(), GL_UNSIGNED_INT, 0);
                        }
                    }
                }
            }            
        }

        lightShaderProgram.Activate();

        light.buffer_container.vao.Bind();

        lightShaderProgram.UniformMat4("view", camera.view);
        lightShaderProgram.UniformMat4("proj", camera.proj);

        glDrawElements(GL_TRIANGLES, light.mesh.indices.size(), GL_UNSIGNED_INT, 0);

        light.buffer_container.vao.Unbind();



        // UI

        ImGui::SFML::Update(window, sf::seconds(real_time + 0.0001));

        if ((left_click == true) and (ImGui::GetIO().WantCaptureMouse == false) and (show_settings_panel == false)) { // Checking if a body is selected, i.e left click if pressed when a body is at the center of the screen.
            left_click = false;                                                                                       // ImGui::GetIO().WantCaptureMouse is used so that clicking on a panel doesn't deselect the body.

            float x = (2.0f * camera.prev_mouse_pos.x) / width - 1.0f; // Making it range from -1 to 1.
            float y = 1.0f - (2.0f * camera.prev_mouse_pos.y) / height; // Making it range from -1 to 1. OpenGL y increases upward, hence the negative.

            glm::vec4 NDC_ray = {x, y, -1.0f, 1.0f}; // z = -1.0f is the near point. w = 1.0f because during NDC conversion all coordinates are divided by w, which is equal to -z.

            glm::vec4 view_space_ray = glm::inverse(camera.proj) * NDC_ray; // This does not actually give the proper view space ray as we need clip_space ray, not NDC_ray. But for clip space we need w beforehand.
            view_space_ray.w = 0.0f; // We do this so that the inverse view transformation doesn't bring translation into our vector and only undoes the camera's rotation. We only need direction for our ray.
            glm::vec3 ray_direction = glm::normalize(glm::inverse(camera.view) * view_space_ray);

            float smallest_poi_dist = camera.far_plane;
            selected_body = nullptr;

            for (int i = 0; i < Bodies.size(); i++) {
                Body& body1 = Bodies[i];

                float perpendicular_dist = glm::length(glm::cross((body1.pos - camera.pos), ray_direction));

                if (perpendicular_dist < body1.radius) {

                    float along_ray = glm::dot(body1.pos - camera.pos, ray_direction);
                    float inside_dist = glm::sqrt(body1.radius * body1.radius - perpendicular_dist * perpendicular_dist);
                    float poi_dist = along_ray - inside_dist;

                    if (((poi_dist > camera.near_plane)) and (poi_dist < smallest_poi_dist)) {
                        smallest_poi_dist = poi_dist;
                        selected_body = &body1;
                    }
                }
            }

            orbital_mode = false;

            if (selected_body != nullptr) { // Pause if body is selected.
                time_pause = true;

                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift)) { // Turn on orbital mode.
                    orbital_mode = true;
                    camera.elapsed_animation_time = 0.0f;
                    camera.prev_cam_pos = camera.pos;
                }
            }
        }

        if ((time_pause == true) or ((selected_body != nullptr) and (orbital_mode == true))) {
            DrawStatus(time_pause, orbital_mode, width, height);
        }

        if (popup_elapsed_time < popup_duration) {
            popup_elapsed_time += real_time;

            DrawTimeScale(time_scale, width, height);
        }

        if ((selected_body != nullptr) and (show_settings_panel == false)) {
            DrawSelectedBodyUI(selected_body, width, height);
        }

        DrawSettingsButton(width, height);
        if (show_settings_panel == true) {
            time_pause = true; // Pause if settings is opened.
            
            DrawSettingsPanel(&camera, &render_arrows, width, height);
        }

        

        // Graphs

        if (time_pause == false) {
            if (frame_count % 360 == 0) {
                float TotalKE = GetTotalKE(Bodies);
                float TotalPE = GetTotalPE(Bodies);
                float TotalEnergy = GetTotalEnergy(TotalKE, TotalPE);

                energy_graph_data_container[0]->AddData(elapsed_sim_time, TotalKE);
                energy_graph_data_container[1]->AddData(elapsed_sim_time, TotalPE);
                energy_graph_data_container[2]->AddData(elapsed_sim_time, TotalEnergy);

                frame_count = 0;
            }
            frame_count++;
        }

        DrawGraph("Energy vs Time", energy_graph_data_container, "Time", "Energy");

        ImGui::SFML::Render(window);



        // Displaying the frame by switching the front and back frame buffers.

        window.display();
    }

    ImPlot::DestroyContext();
    ImGui::SFML::Shutdown();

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