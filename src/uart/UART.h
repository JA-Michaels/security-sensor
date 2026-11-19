#include <string>
#include <cstdint>
#include <chrono>


int openUART(std::string device);

void readResult(int fd, std::array<uint8_t, 2>& buffer, std::chrono::milliseconds timeout);