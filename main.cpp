#include <chrono>
#include <thread>
#include <ftxui/ftxui.hpp>
#include "ftxui/component/component.hpp"

#include "Controller.h"
#include "MeasurementGrid.h"
#include "Grid.h"

using namespace std::chrono_literals;


int main() {
    using namespace ftxui;

    int mouse_x = 0;
    int mouse_y = 0;

    int sel_dist = 0;
    
    std::optional<std::chrono::_V2::system_clock::time_point> last_anomaly;

    Controller controller;

    auto grid_widget = MeasurementGrid(controller.curr_grid);

    auto grid_base = Container::Horizontal({
        grid_widget
    });

    // Gets which cell the mouse is on
    auto grid_with_mouse = CatchEvent(grid_base, [&](Event e) {
        if (e.is_mouse()) {
            mouse_x = (e.mouse().x - 1) / 2;
            mouse_y = (e.mouse().y - 1);
        }
        return false;
    });

    // Renders the grid portion
    auto grid_component = Renderer(grid_with_mouse, [&]{
        sel_dist = controller.curr_grid.GetDistance(Point{mouse_x, mouse_y});

        std::string now_time = "No Anomalies";
        if (last_anomaly.has_value()) {
            auto time = std::chrono::system_clock::to_time_t(last_anomaly.value());
            now_time = std::string(std::ctime(&time));
        }

        return ftxui::vbox({
            grid_with_mouse->Render(),
            ftxui::text("Distance: " + (sel_dist >= 0 ? std::to_string(sel_dist) : "")),
            
            ftxui::text("Latest Anomaly: " + now_time)
        }) | ftxui::border;
    });

    auto screen = App::FitComponent();

    ftxui::Loop loop(&screen, grid_component);

    const auto frame_duration = 5ms;

    while (!loop.HasQuitted()) {
        auto start = std::chrono::steady_clock::now();

        // Run the next step from the servo
        controller.Step();

        if (controller.anomoly) {
            last_anomaly = std::chrono::system_clock::now();
        }

        // Force FTXUI to mark the screen dirty for redraw
        screen.RequestAnimationFrame();

        // Process pending events and render one frame
        loop.RunOnce();

        // Sleep for the remainder of the frame budget
        auto elapsed = std::chrono::steady_clock::now() - start;
        if (elapsed < frame_duration) {
            std::this_thread::sleep_for(frame_duration - elapsed);
        }
    }
}
