#include "Controller.h"

void Controller::Step() {

    if (step_ == 0) {
        s_pitch_.calibrate();
        s_yaw_.calibrate();
    }

    int pitch_step = step_ / 9;
    int yaw_step = step_ % 9;

    s_pitch_.move(pitch_step * 20);
    s_yaw_.move(yaw_step * 20);
    curr_grid.SetDistance(Point{pitch_step, 8 - yaw_step}, us.getDistance());

    step_++;

    if (step_ == max_step_) {
        step_ = 0;
        
        // Check if there was a previous grid
        if (prev_grid_.has_value()) {
             anomoly = !CompareGrid();
        } else {
            prev_grid_ = std::exchange(curr_grid, Grid(9, 9));
        }
    }
}

bool Controller::CompareGrid() {
    int misses = 0;

    for (int w = 0; w < curr_grid.width; w++) {
        for (int h = 0; h < curr_grid.height; h++) {
            int cur_dist = curr_grid.GetDistance(Point{w, h});
            int prev_dist = prev_grid_.value().GetDistance(Point{w, h});
            if (cur_dist < prev_dist - MARGIN || cur_dist > prev_dist + MARGIN) misses++;
        }
    }

    return misses < MISSES;
}