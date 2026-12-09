#include <unistd.h>
#include <termios.h>

#include "UltrasonicSensor.h"
#include "UART.h"

UltrasonicSensor::UltrasonicSensor() {
    port = openUART("/dev/serial0");
}

UltrasonicSensor::~UltrasonicSensor() {
    close(port);
}

std::uint16_t UltrasonicSensor::getDistance() {
    using namespace std::chrono_literals;

    const uint8_t command = 0x55;
    std::array<uint8_t, 2> response = {0, 0};

    // Discard stale input before starting a measurement.
    tcflush(port, TCIFLUSH);

    if (write(port, &command, 1) != 1)
        throw std::system_error(errno, std::generic_category(), "Unable to write to ultrasonic sensor");

    readResult(port, response, 400ms);

    int result = (static_cast<uint16_t>(response[0]) << 8) | response[1];

    // Results outside of the valid sensor range are rounded
    if (result > 4500) result = 4500;
    if (result < 20) result = 20;

    return result;
}

bool UltrasonicSensor::test() {
    return true; // TODO: Implement
}