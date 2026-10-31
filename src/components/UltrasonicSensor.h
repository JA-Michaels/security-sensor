#pragma once

#include "Component.h"

/**
 * Represents an HC-SR04 ultrasonic sensor
 */
class UltrasonicSensor : Component {
    public:
        UltrasonicSensor() = default;

        unsigned int getDistance();

        bool test() override;
};