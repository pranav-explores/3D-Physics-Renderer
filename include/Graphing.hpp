#pragma once

#include <implot.h>
#include <vector>



class GraphData {
    public:
        const char* label;
        std::vector<float> x_values;
        std::vector<float> y_values;

        GraphData(const char* label);

        void AddData(
            float x,
            float y,
            int max_no_of_points = 1000
        );

        void ClearData();
};

void DrawGraph(
    const char* title,
    const std::vector<GraphData*>& graphs_data_container,
    const char* x_axis_name = "X-Axis",
    const char* y_axis_name = "Y-Axis"
);