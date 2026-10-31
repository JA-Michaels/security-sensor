#include "CallbackTimer.h"

/**
 * Constructor, takes in a duration and the callback
 */
CallbackTimer::CallbackTimer(std::chrono::duration<double> duration, std::function<void()> callback)
    : duration_(duration), callback_(std::move(callback)), thread_(std::jthread(&CallbackTimer::run, this)) {}


/**
 * Runs the clock
 */
void CallbackTimer::run() {
    std::this_thread::sleep_for(duration_);
    callback_();
}
