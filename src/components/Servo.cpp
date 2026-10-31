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

    std::cout << "Servo moving\n"; // TODO: Replace

    CallbackTimer timer(move_time, [](){std::cout << "Servo stopped\n";}); // TODO: Replace
}

/**
 * Tests the component
 */
bool Servo::test() {
    return true; // TODO: Implement
}