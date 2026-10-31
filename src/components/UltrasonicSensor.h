#pragma once

#include "Component.h"

class UltrasonicSensor : Component {
    public:
        unsigned int getDistance();
};