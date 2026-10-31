#pragma once

#include "Component.h"

class UltrasonicSensor : Component {
    public:
        UltrasonicSensor() = default;

        unsigned int getDistance();

        bool test() override;
};