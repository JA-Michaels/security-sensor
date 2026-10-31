#include <iostream>

#include "src/timing/CallbackTimer.h"

int main(int, char**){
    CallbackTimer timer(std::chrono::seconds(1), [](){std::cout << "Timer Expired\n";});
    std::cout << "Hello, from security-sensor!\n";
}
