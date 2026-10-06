#pragma once

#include "Body.hpp"
#include "Camera.hpp"
#include <string>



extern float popup_elapsed_time;
extern float popup_duration;
extern bool show_settings_panel;




void DrawStatus(
    bool time_pause,
    bool orbital_mode,
    unsigned int width,
    unsigned int height
);

void DrawTimeScale(
    float time_scale,
    unsigned int width,
    unsigned int height
);

void DrawSelectedBodyUI(
    Body* selected_body,
    unsigned int width,
    unsigned int height
);

void DrawSettingsButton(
    unsigned int width,
    unsigned int height
);

void DrawSettingsPanel(
    Camera* camera,
    bool* render_arrows,
    unsigned int width,
    unsigned int height
);