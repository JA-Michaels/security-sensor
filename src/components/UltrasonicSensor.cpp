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

    readResult(port, response, 350ms);

    return (static_cast<uint16_t>(response[0]) << 8) | response[1];
}

bool UltrasonicSensor::test() {
    return true; // TODO: Implement
}