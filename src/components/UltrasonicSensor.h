#pragma once

#include <cstdint>
#include "Component.h"

/**
 * Represents an HC-SR04 ultrasonic sensor
 */
class UltrasonicSensor : Component {
    public:
        UltrasonicSensor();
        ~UltrasonicSensor();

        std::uint16_t getDistance();

        bool test() override;
    
    private:
        int port;
};