#pragma once

#include <chrono>
#include <condition_variable>
#include <mutex>
#include <stop_token>

namespace messenger::util {
/// @brief Cancellable std::this_thread::sleep_for
template <typename Rep, typename Period>
void SleepFor(std::chrono::duration<Rep, Period> timeout, std::stop_token token) {
    std::mutex mutex;
    std::unique_lock lock{mutex};
    std::condition_variable_any cv;

    cv.wait_for(lock, token, timeout, [] { return false; });
}

template <typename... T>
class Overloaded : public T... {
public:
    using T::operator()...;
};
}  // namespace messenger::util
