#pragma once

#include "Grid.h"
#include "Servo.h"
#include "UltrasonicSensor.h"

class Controller {
    public:
        Grid curr_grid{9, 9};
        bool anomoly = false;

        void Step();
    private:
        static constexpr int MARGIN = 40;
        static constexpr int MISSES = 15;

        int step_ = 0;
        int max_step_ = 81;

        std::optional<Grid> prev_grid_;

        Servo s_pitch_{17};
        Servo s_yaw_{27};

        UltrasonicSensor us;

        bool CompareGrid();
};