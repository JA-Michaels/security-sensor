#pragma once

#include <thread>
#include <chrono>

#include "Component.h"

/**
 * Represents a TowerPro SG90 servo
 */
class Servo : Component {
    public:
        void move(int target);

        bool test() override;

        Servo() = default;
    private:
        const double MOVE_SPEED_ = 1.6; // Degrees per millisecond
        int rotation_ = 0;
        std::mutex move_mutex_;
        
        std::chrono::duration<double> calculateMoveTime(int target);
};