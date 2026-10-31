#include <cmath>
#include <iostream>

#include "Servo.h"
#include "CallbackTimer.h"

/**
 * Calculates the time needed to perform a given rotation
 */
std::chrono::duration<double> Servo::calculateMoveTime(int target) {
    double time = (std::abs(target - rotation_) * MOVE_SPEED_) / 1000;

    return std::chrono::duration<double>(time);
}

/**
 * Moves the servo to the target rotation
 */
void Servo::move(int target) {
    std::chrono::duration<double> move_time = calculateMoveTime(target);

    // Since the stopping is done via a thread, it's necessary to make this section of code atomic
    move_mutex_.lock();

    std::cout << "Servo rotation initial:\t" << rotation_ << "\n"; // TODO: Replace

    // Once the move duration is complete, stop the movement
    CallbackTimer timer(move_time, [this, target](){
        rotation_ = target;
        std::cout << "Servo rotation final:\t" << rotation_ << "\n"; // TODO: Replace
        move_mutex_.unlock();
    });
}

/**
 * Tests the component
 */
bool Servo::test() {
    return true; // TODO: Implement
}