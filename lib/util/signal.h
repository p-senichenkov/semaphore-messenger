#pragma once

#include <atomic>
#include <csignal>
#include <stdexcept>

namespace messenger::util {
template <int SigNum>
class Signal {
public:
    Signal() {
        old_handler_ = std::signal(SigNum, &Handle);
        if (old_handler_ == SIG_ERR) {
            throw std::runtime_error{"Signal handler setting is disabled"};
        }
    }

    ~Signal() {
        if (old_handler_ != SIG_ERR) {
            signal(SigNum, old_handler_);
        }
    }

    std::atomic_flag& Fired() {
        return fired_;
    }

private:
    using SignalHandler = void(int);

    static void Handle(int) noexcept {
        fired_.test_and_set();
    }

    inline static std::atomic_flag fired_ = ATOMIC_FLAG_INIT;
    SignalHandler* old_handler_;
};
}  // namespace messenger::util
