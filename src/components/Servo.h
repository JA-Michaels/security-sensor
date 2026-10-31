#pragma once

#include "Component.h"

class Servo : Component {
    public:
        void move(unsigned int target);
    private:
        unsigned int rotation_ = 0;
        unsigned int target_ = 0;
        
        float calculateMoveTime();
};