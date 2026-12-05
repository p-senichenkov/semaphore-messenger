#pragma once

#include <cerrno>
#include <chrono>
#include <ctime>
#include <format>
#include <functional>
#include <string>
#include <utility>

#include <sys/sem.h>

#include "lib/system/system_error.h"
#include "lib/util/ensure.h"

namespace messenger::system {
/// @brief Non-owning semaphore handle
class Semaphore {
public:
    Semaphore(int set_id, unsigned short index) noexcept : set_id_(set_id), index_(index) {}

    void Dec() const {
        Operate(-1);
    }

    template <typename Rep, typename Period>
    void Dec(std::chrono::duration<Rep, Period> timeout) const {
        Operate(-1, timeout);
    }

    void Inc() const {
        Operate(+1);
    }

private:
    void Operate(short delta) const {
        sembuf op{index_, delta, 0};
        CheckErrCode([id = set_id_, &op]() { return semop(id, &op, 1); }, "semop");
    }

    template <typename Rep, typename Period>
    void Operate(short delta, std::chrono::duration<Rep, Period> timeout) const {
        timespec timespec_timeout;
        auto seconds = std::chrono::floor<std::chrono::seconds>(timeout);
        auto nanoseconds = std::chrono::floor<std::chrono::nanoseconds>(timeout - seconds);
        timespec_timeout = timespec{.tv_sec = seconds.count(), .tv_nsec = nanoseconds.count()};
        // Without this we couldn't say what does EINVAL stand for 😭
        ENSURE_MSG(timespec_timeout.tv_sec >= 0 && timespec_timeout.tv_nsec >= 0 &&
                           timespec_timeout.tv_nsec <= 1'000'000'000,
                   std::format("Invalid timeout: {}", timeout));

        sembuf op{index_, delta, 0};
        CheckErrCode([id = set_id_, &op,
                      &timespec_timeout]() { return semtimedop(id, &op, 1, &timespec_timeout); },
                     "semtimedop");
    }

    void CheckErrCode(std::function<int()> op, std::string&& op_name) const {
        while (op() == -1) {
            int const error = errno;
            if (error == EINTR) {
                continue;
            }
            if (error == EAGAIN) {
                throw SystemTimeoutError{std::move(op_name)};
            }
            if (error == EIDRM || error == EINVAL) {
                throw IpcResourceNotFound{"Semaphore set", set_id_};
            }
            throw SystemError{std::move(op_name)};
        }
    }

    int set_id_;
    unsigned short index_;
};
}  // namespace messenger::system
