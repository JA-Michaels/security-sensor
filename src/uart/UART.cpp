#include <unistd.h>
#include <iostream>
#include <fcntl.h>
#include <termios.h>
#include <poll.h>
#include <array>

#include "UART.h"

int openUART(std::string device) {
    int fd = open(
        device.c_str(),
        O_RDWR | O_NOCTTY | O_NONBLOCK
    );

    if (fd < 0) {
        throw std::system_error(errno, std::generic_category(), "Unable to open UART device");
    }

    termios tty{};

    if (tcgetattr(fd, &tty) != 0) {
        close(fd);
        throw std::system_error(errno, std::generic_category(), "Unable to put file descriptor in termios object");
    }

    cfmakeraw(&tty);

    cfsetispeed(&tty, B9600);
    cfsetospeed(&tty, B9600);

    tty.c_cflag &= ~CSIZE;
    tty.c_cflag |= CS8 | CLOCAL | CREAD;
    tty.c_cflag &= ~(PARENB | CSTOPB | CRTSCTS);

    tty.c_cc[VMIN] = 0;
    tty.c_cc[VTIME] = 0;

    if (tcsetattr(fd, TCSANOW, &tty) != 0) {
        close(fd);
        throw std::system_error(errno, std::generic_category(), "Failed to apply configuration to serial port");
    }

    tcflush(fd, TCIOFLUSH);

    return fd;
}

void readResult(int fd, std::array<uint8_t, 2>& buffer, std::chrono::milliseconds timeout) {
    using Clock = std::chrono::steady_clock;

    size_t received = 0;
    auto start = Clock::now();
    auto deadline = start + timeout;

    std::cerr
        << "Timeout (ms): "
        << std::chrono::duration<double, std::milli>(timeout).count()
        << '\n';

    std::cerr
        << "Remaining (ms): "
        << std::chrono::duration<double, std::milli>(
            deadline - Clock::now()
        ).count()
        << '\n';

    while (received < buffer.size()) {
        auto now = Clock::now();

        if (now >= deadline) {
            throw std::runtime_error(
                "UART read timed out: received " +
                std::to_string(received) +
                " of " +
                std::to_string(buffer.size()) +
                " bytes"
            );
        }

        auto remaining = std::chrono::ceil<std::chrono::milliseconds>(
            deadline - now
        );

        int timeoutMs = static_cast<int>(std::min<int64_t>(
            remaining.count(),
            std::numeric_limits<int>::max()
        ));

        pollfd pfd{fd, POLLIN, 0};

        int result = poll(&pfd, 1, timeoutMs);

        if (result == 0)
            continue;

        if (result < 0) {
            if (errno == EINTR)
                continue;

            throw std::system_error(
                errno,
                std::generic_category(),
                "UART poll failed"
            );
        }

        if (pfd.revents & (POLLERR | POLLHUP | POLLNVAL)) {
            throw std::runtime_error("UART poll error");
        }

        if (!(pfd.revents & POLLIN))
            continue;

        ssize_t count = read(
            fd,
            buffer.data() + received,
            buffer.size() - received
        );

        if (count > 0) {
            received += static_cast<size_t>(count);
        }
        else if (count < 0) {
            if (errno == EINTR ||
                errno == EAGAIN ||
                errno == EWOULDBLOCK) {
                continue;
            }

            throw std::system_error(
                errno,
                std::generic_category(),
                "UART read failed"
            );
        }

        // count == 0: retry until deadline
    }
}