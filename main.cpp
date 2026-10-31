#include <iostream>

#include "Servo.h"
#include "UltrasonicSensor.h"

int main(int, char**) {
    Servo servo;
    UltrasonicSensor us;

    servo.move(60);
    servo.move(30);
    servo.move(120);
    std::cout << us.getDistance() << '\n';

    return 0;
}
