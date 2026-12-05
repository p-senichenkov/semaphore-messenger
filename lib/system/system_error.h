#pragma once

#include <cerrno>
#include <format>
#include <string>
#include <system_error>
#include <unistd.h>
#include <utility>

namespace messenger::system {
class SystemError : public std::system_error {
public:
    explicit SystemError(std::string const& msg)
        : std::system_error(errno, std::generic_category(),
                            std::format("(PID {}) {}", getpid(), msg)) {}
};

class SystemTimeoutError : public std::runtime_error {
public:
    explicit SystemTimeoutError(std::string&& op)
        : std::runtime_error(std::format("Timeout in {}", std::move(op))) {}
};

class IpcResourceNotFound : public std::runtime_error {
public:
    explicit IpcResourceNotFound(std::string res_type, int id)
        : std::runtime_error(std::format("{} {} not found", res_type, id)) {}
};
}  // namespace messenger::system
