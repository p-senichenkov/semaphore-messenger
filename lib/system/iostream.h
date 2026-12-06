#pragma once

#include <chrono>
#include <iostream>
#include <optional>
#include <poll.h>
#include <string>

#include <sys/poll.h>

namespace messenger::system {
inline bool HasInput(std::chrono::milliseconds timeout, int fd) {
    pollfd pfd{.fd = fd, .events = POLLIN, .revents = 0};
    int result = poll(&pfd, 1, timeout.count());
    return result > 0;
}

inline std::optional<std::string> TryReadline(std::chrono::milliseconds timeout) {
    if (HasInput(std::move(timeout), fileno(stdin))) {
        std::string result;
        std::getline(std::cin, result);
        return result;
    }
    return std::nullopt;
}
}  // namespace messenger::system
