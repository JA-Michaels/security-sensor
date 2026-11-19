#include <thread>
#include <chrono>
#include <iostream>

// #include "src/components/Servo.h"
#include "UltrasonicSensor.h"

using namespace std::chrono_literals;

int main() {
    // Servo s1(17);
    // Servo s2(27);

    // s1.calibrate();
    // s2.calibrate();

    // for (int i = 0; i <= 180; i += 20) {
    //     s1.move(i);
    //     s2.move(i);
    //     std::this_thread::sleep_for(1s);
    // }

    // for (int i = 180; i >= 0; i -= 20) {
    //     s1.move(i);
    //     s2.move(i);
    //     std::this_thread::sleep_for(1s);
    // }
    UltrasonicSensor us;

    uint16_t distance = 0;

    for (int i = 0; i < 10; i++) {
        distance = us.getDistance();
        std::cout << distance << std::endl;
        std::this_thread::sleep_for(1s);
    }
}
