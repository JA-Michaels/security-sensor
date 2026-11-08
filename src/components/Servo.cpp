#include <cmath>
#include <iostream>

#include "Servo.h"
#include "CallbackTimer.h"

using namespace std::chrono_literals;

/**
 * Calculates the time needed to perform a given rotation
 */
std::chrono::duration<double> Servo::calculateMoveTime(int target) {
    double time = (std::abs(target - rotation_) / MOVE_SPEED_);

    std::chrono::duration<double, std::milli> duration(time);

    return duration;
}

/**
 * Moves the servo to the target rotation
 */
void Servo::move(int target) {
    std::chrono::duration<double> move_time = 1000ms;
    double pulse = -10 * target + 2250;
    std::chrono::duration<double, std::micro> pulse_width(pulse);

    control_servo(pulse_width, move_time, target);

    // Run a thread to move the servo to the target rotation
    // std::thread(
    //     [this, pulse_width, move_time, target]() {
    //         control_servo(pulse_width, 1000ms, target);
    //     }
    // ).detach();
}

void Servo::control_servo(std::chrono::duration<double>  pulse_width, std::chrono::duration<double> move_time, int target) {
    std::unique_lock lock(moving_mutex_);

    // Establish contact with the GPIO chip and request control of the specified pin
    gpiod::chip chip("/dev/gpiochip0");

    gpiod::line_request request = chip.prepare_request()
        .set_consumer("servo_control")
        .add_line_settings(pin_, gpiod::line_settings()
            .set_direction(gpiod::line::direction::OUTPUT)
            .set_output_value(gpiod::line::value::INACTIVE))
        .do_request();

    // Calculate the end time for the movement based on the current time and the specified move duration
    std::chrono::time_point end_time = std::chrono::steady_clock::now() + move_time;

    while (std::chrono::steady_clock::now() < end_time) {
        // Set the pin high
        request.set_value(pin_, gpiod::line::value::ACTIVE);

        std::this_thread::sleep_for(pulse_width);

        // Set the pin low
        request.set_value(pin_, gpiod::line::value::INACTIVE);
        std::this_thread::sleep_for(20ms - pulse_width);
    }

    rotation_ = target;
}

void Servo::await_movement() {
    std::shared_lock lock(moving_mutex_);
}

void Servo::calibrate() {
    control_servo(3000us, 1000ms, 0);
}

/**
 * Tests the component
 */
bool Servo::test() {
    return true; // TODO: Implement
}