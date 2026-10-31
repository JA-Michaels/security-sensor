#pragma once

#include <chrono>

#include "Component.h"

class Servo : Component {
    public:
        void move(int target);

        bool test() override;

        Servo() = default;
    private:
        const double MOVE_SPEED_ = 1.6; // Degrees per millisecond
        int rotation_ = 0;
        
        std::chrono::duration<double> calculateMoveTime(int target);
};