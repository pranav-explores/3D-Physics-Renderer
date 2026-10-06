#include "UI.hpp"
#include "Camera.hpp"
#include <imgui.h>



float popup_elapsed_time = 1.5f;
float popup_duration = 1.5f;
bool show_settings_panel = false;



void DrawStatus(
    bool time_pause,
    bool orbital_mode,
    unsigned int width,
    unsigned int height
) {
    ImGui::SetNextWindowPos(
        ImVec2(width * 0.5f, height * 0.02f),
        ImGuiCond_Always,
        ImVec2(0.5f, 0.0f)
    );

    ImGui::Begin(
        "Simulation Time",
        nullptr,
        ImGuiWindowFlags_AlwaysAutoResize |
        ImGuiWindowFlags_NoDecoration |
        ImGuiWindowFlags_NoSavedSettings |
        ImGuiWindowFlags_NoInputs
    );

    if (time_pause == true) {
        ImGui::Text("PAUSED");
    }

    if ((time_pause == true) and (orbital_mode == true)) {
        ImGui::SameLine();
        ImGui::Text("|");
        ImGui::SameLine();
    }

    if (orbital_mode == true) {
        ImGui::Text("ORBITAL MODE");
    }

    ImGui::End();
}

void DrawTimeScale(
    float time_scale,
    unsigned int width,
    unsigned int height
) {
    ImGui::SetNextWindowPos(
        ImVec2(width * 0.02f, height * 0.02f),
        ImGuiCond_Always,
        ImVec2(0.0f, 0.0f)
    );

    ImGui::Begin(
        "Time Scale",
        nullptr,
        ImGuiWindowFlags_AlwaysAutoResize |
        ImGuiWindowFlags_NoDecoration |
        ImGuiWindowFlags_NoSavedSettings |
        ImGuiWindowFlags_NoInputs
    );

    ImGui::Text("Time Scale: %.3fx", time_scale);

    ImGui::End();
}

void DrawSelectedBodyUI(
    Body* selected_body,
    unsigned int width,
    unsigned int height
) {
    ImGui::SetNextWindowPos(
        ImVec2(width * 0.02f, height * 0.5f),
        ImGuiCond_Always,
        ImVec2(0.0f, 0.5f)
    );

    ImGui::Begin(
        "Body Properties",
        nullptr,
        ImGuiWindowFlags_AlwaysAutoResize |
        ImGuiWindowFlags_NoSavedSettings
    );

    ImGui::Text("Radius = %.2f", selected_body->radius);

    ImGui::Text("Mass = %.2f", selected_body->mass);

    ImGui::Text("Position = {%.2f, %.2f, %.2f}", selected_body->pos.x, selected_body->pos.y, selected_body->pos.z);

    ImGui::Text("Velocity = {%.2f, %.2f, %.2f}", selected_body->vel.x, selected_body->vel.y, selected_body->vel.z);
    ImGui::SameLine();
    ImGui::Checkbox("##velocity", &selected_body->show_vel);

    ImGui::Text("Acceleration = {%.2f, %.2f, %.2f}", selected_body->acc.x, selected_body->acc.y, selected_body->acc.z);
    ImGui::SameLine();
    ImGui::Checkbox("##acceleration", &selected_body->show_acc);

    ImGui::Text("Angular Velocity = {%.2f, %.2f, %.2f}", selected_body->ang_vel.x, selected_body->ang_vel.y, selected_body->ang_vel.z);
    ImGui::SameLine();
    ImGui::Checkbox("##angular_velocity", &selected_body->show_ang_vel);

    ImGui::Text("Angular Acceleration = {%.2f, %.2f, %.2f}", selected_body->ang_acc.x, selected_body->ang_acc.y, selected_body->ang_acc.z);
    ImGui::SameLine();
    ImGui::Checkbox("##angular_acceleration", &selected_body->show_ang_acc);

    ImGui::End();
}

void DrawSettingsButton(
    unsigned int width,
    unsigned int height
) {
    ImGui::SetNextWindowPos(
        ImVec2(width * 0.98f, height * 0.02f),
        ImGuiCond_Always,
        ImVec2(1.0f, 0.0f)
    );

    ImGui::Begin(
        "Settings Button",
        nullptr,
        ImGuiWindowFlags_AlwaysAutoResize |
        ImGuiWindowFlags_NoDecoration |
        ImGuiWindowFlags_NoSavedSettings
    );

    if (ImGui::Button("Settings") == true) {
        show_settings_panel = !show_settings_panel;
    }

    ImGui::End();
}


void DrawSettingsPanel(
    Camera* camera,
    bool* render_arrows,
    unsigned int width,
    unsigned int height
) {
    if (show_settings_panel == true) {
        ImGui::SetNextWindowPos(
            ImVec2(width * 0.5, height * 0.5f),
            ImGuiCond_Always,
            ImVec2(0.5f, 0.5f)
        );

        ImGui::Begin(
            "Settings",
            nullptr,
            ImGuiWindowFlags_AlwaysAutoResize |
            ImGuiWindowFlags_NoDecoration |
            ImGuiWindowFlags_NoSavedSettings
        );

        ImGui::Text("Camera");

        ImGui::SliderFloat(
            "Camera Speed",
            &camera->cam_speed,
            1.0f,
            500.0f
        );

        ImGui::SliderFloat(
            "FOV",
            &camera->fov,
            30.0f,
            60.0f
        );

        ImGui::SliderFloat(
            "Near Plane",
            &camera->near_plane,
            0.01,
            5.0f
        );

        ImGui::SliderFloat(
            "Far Plane",
            &camera->far_plane,
            50.0f,
            5000.0f
        );

        ImGui::Text("Mouse");

        ImGui::SliderFloat(
            "Mouse Sensitivity",
            &camera->mouse_sensitivity,
            0.01f,
            1.0f
        );

        ImGui::SliderFloat(
            "Mouse Zoom Speed",
            &camera->mouse_zoom_speed,
            0.5f,
            50.0f
        );

        ImGui::Text("Visualization");

        ImGui::Checkbox("Render Arrows", render_arrows);

        ImGui::End();
    }
}