#pragma once

#include <functional>
#include <chrono>
#include <thread>

class CallbackTimer {
    public:
        explicit CallbackTimer(std::chrono::duration<double> duration, std::function<void()> callback);  
    
    private:
        std::function<void()> callback_;
        std::chrono::duration<double> duration_;
        std::jthread thread_;


        void run();
};