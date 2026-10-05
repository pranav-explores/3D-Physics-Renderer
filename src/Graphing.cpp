#include "Graphing.hpp"
#include <implot.h>




GraphData::GraphData(const char* label):
    label(label) {
}

void GraphData::AddData(
    float x,
    float y,
    int max_no_of_points
) {
    x_values.push_back(x);
    y_values.push_back(y);

    if (x_values.size() > max_no_of_points) {
        x_values.erase(x_values.begin());
        y_values.erase(y_values.begin());
    }
}

void GraphData::ClearData() {
    x_values.clear();
    y_values.clear();
}

void DrawGraph(
    const char* title,
    const std::vector<GraphData*>& graphs_data_container,
    const char* x_axis_name,
    const char* y_axis_name
) {
    ImGui::Begin("Graph");

    if (ImPlot::BeginPlot(title)) {

        ImPlot::SetupAxes(
            x_axis_name,
            y_axis_name,
            ImPlotAxisFlags_AutoFit,
            ImPlotAxisFlags_AutoFit
        );

        for (int i = 0; i < graphs_data_container.size(); i++) {
            GraphData* graph_data = graphs_data_container[i];
            ImPlot::PlotLine(
                graph_data->label,
                graph_data->x_values.data(),
                graph_data->y_values.data(),
                int(graph_data->x_values.size())
            );
        }

        ImPlot::EndPlot();
    } 
    
    ImGui::End();
}