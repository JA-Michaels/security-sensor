#include <thread>
#include <chrono>

#include "src/components/Servo.h"

using namespace std::chrono_literals;

int main() {
    Servo s1(17);
    Servo s2(27);

    s1.calibrate();
    s2.calibrate();

    for (int i = 0; i <= 180; i += 20) {
        s1.move(i);
        s2.move(i);
        std::this_thread::sleep_for(1s);
    }

    for (int i = 180; i >= 0; i -= 20) {
        s1.move(i);
        s2.move(i);
        std::this_thread::sleep_for(1s);
    }
}
