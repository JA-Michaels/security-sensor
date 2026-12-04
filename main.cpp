#include <chrono>
#include <ftxui/ftxui.hpp>
#include "ftxui/component/component.hpp"

#include "Servo.h"
#include "UltrasonicSensor.h"
#include "MeasurementGrid.h"

using namespace std::chrono_literals;

void scan_loop(std::shared_ptr<ColorGridWidget> grid) {
    Servo s_pitch(17);
    Servo s_yaw(27);

    UltrasonicSensor us;

    s_yaw.calibrate();
    s_pitch.calibrate();

    int yaw, pitch;

    for (pitch = 0; pitch < 9; pitch++) {
        for (yaw = 0; yaw < 9; yaw++) {
            s_yaw.move(yaw * 20);
            grid->SetDistance(8 - yaw, pitch, us.getDistance());
        }

        s_pitch.move(pitch * 20);
    }
}


int main() {
    using namespace ftxui;

    int mouse_x = 0;
    int mouse_y = 0;

    int sel_dist = 0;

    auto grid_widget = ColorGrid(9, 9);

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
    auto grid = Renderer(grid_with_mouse, [&]{
        sel_dist = grid_widget->GetDistance(mouse_y, mouse_x);
        return ftxui::vbox({
            grid_with_mouse->Render() | ftxui::border,
            ftxui::text("Distance: " + std::to_string(sel_dist))
        }) | ftxui::flex;
    });

    auto screen = App::FitComponent();

    std::thread s_thread(scan_loop, grid_widget);

    ftxui::Loop loop(&screen, grid);

    const auto frame_duration = 5ms;

    while (!loop.HasQuitted()) {
        auto start = std::chrono::steady_clock::now();

        // 1. Force FTXUI to mark the screen dirty for redraw
        screen.RequestAnimationFrame();

        // 2. Process pending events and render one frame
        loop.RunOnce();

        // 3. Sleep for the remainder of the frame budget
        auto elapsed = std::chrono::steady_clock::now() - start;
        if (elapsed < frame_duration) {
            std::this_thread::sleep_for(frame_duration - elapsed);
        }
    }
}
