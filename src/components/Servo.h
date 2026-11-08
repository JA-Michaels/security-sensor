#pragma once

#include <thread>
#include <chrono>
#include <gpiod.hpp>
#include <mutex>
#include <shared_mutex>

#include "Component.h"

using namespace std::chrono_literals;

/**
 * Represents a TowerPro SG90 servo
 */
class Servo : Component {
    public:
        void move(int target);

        bool test() override;

        void calibrate();

        void await_movement();

        Servo(gpiod::line::offset pin) : pin_(pin) {};
    private:
        const double MOVE_SPEED_ = 0.5; // Degrees per millisecond
        const std::chrono::microseconds PULSE_180_ = 2500us; // Pulse width for 180 degrees in microseconds
        const std::chrono::microseconds PULSE_90_ = 1500us; // Pulse width for 90 degrees in microseconds
        const std::chrono::microseconds PULSE_0_ = 500us; // Pulse width for 0

        const gpiod::line::offset pin_;
        std::shared_mutex moving_mutex_;
        int rotation_ = 0;
        
        std::chrono::duration<double> calculateMoveTime(int target);
        void control_servo(std::chrono::duration<double>  pulse_width, std::chrono::duration<double> move_time, int target);
};