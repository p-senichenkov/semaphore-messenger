#pragma once

#include <cerrno>
#include <chrono>
#include <ctime>

#include <sys/sem.h>

#include "lib/system/system_error.h"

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

    bool CanDecImmediately() const {
        return Get() > 0;
    }

private:
    void Operate(short delta) const {
        sembuf op{index_, delta, 0};
        while (semop(set_id_, &op, 1) == -1) {
            if (errno == EINTR) {
                continue;
            }
            throw SystemError{"semtimedop"};
        }
    }

    template <typename Rep, typename Period>
    void Operate(short delta, std::chrono::duration<Rep, Period> timeout) const {
        timespec timespec_timeout;
        auto seconds = std::chrono::floor<std::chrono::seconds>(timeout);
        auto nanoseconds = std::chrono::floor<std::chrono::nanoseconds>(timeout - seconds);
        timespec_timeout = timespec{.tv_sec = seconds.count(), .tv_nsec = nanoseconds.count()};

        sembuf op{index_, delta, 0};
        while (semtimedop(set_id_, &op, 1, &timespec_timeout) == -1) {
            if (errno == EINTR) {
                continue;
            }
            if (errno == EAGAIN) {
                throw SystemTimeoutError{"semtimedop"};
            }
            throw SystemError{"semtimedop"};
        }
    }

    int Get() const {
        int val = semctl(set_id_, index_, GETVAL);
        if (val < 0) {
            throw SystemError{"semctl"};
        }
        return val;
    }

    int set_id_;
    unsigned short index_;
};
}  // namespace messenger::system
