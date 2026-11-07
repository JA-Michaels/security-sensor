#include <gpiod.hpp>

#include <chrono>
#include <filesystem>
#include <iostream>
#include <thread>

int main() {
    const std::filesystem::path chip_path("/dev/gpiochip0");
    const gpiod::line::offset line_offset = 17;   // BCM GPIO 17

    auto request = gpiod::chip(chip_path)
        .prepare_request()
        .set_consumer("gpio_demo")
        .add_line_settings(
            line_offset,
            gpiod::line_settings()
                .set_direction(gpiod::line::direction::OUTPUT)
                .set_output_value(gpiod::line::value::INACTIVE))
        .do_request();

    for (int i = 0; i < 10; ++i) {
        request.set_value(line_offset,
            (i % 2) ? gpiod::line::value::ACTIVE
                    : gpiod::line::value::INACTIVE);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
    std::cout << "done\n";
}
