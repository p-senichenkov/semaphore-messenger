#pragma once

#include <cstddef>
#include <functional>
#include <future>
#include <memory>
#include <optional>
#include <stop_token>

#include "lib/messenger/message_io.h"
#include "tui/graphic/layouts/layout.h"
#include "tui/graphic/ncurses.h"

namespace tui {
struct Key {
    wint_t value;
    bool special;
};

struct Interrupted : public messenger::GracefulShutdown {
    Interrupted() : messenger::GracefulShutdown("Interrupted") {}
};

struct NcursesError : public std::runtime_error {
    explicit NcursesError(std::string_view function)
        : std::runtime_error(std::format("ncurses {}()", function)) {}
};

class Terminal {
public:
    Terminal();
    Terminal(Terminal const&) = delete;
    Terminal& operator=(Terminal const&) = delete;

    // Shows window, calls on_key on each input key, and checks future for exceptions (calls get())
    // Stops when stop is requested
    // Throws Interrupted() on Ctrl+C and Ctrl+D
    void Show(Layout& window, std::function<void(Key const&)> on_key = nullptr,
              std::optional<std::stop_token> token = std::nullopt,
              std::optional<std::future<void>> future = std::nullopt);

private:
    struct CloseScreen {
        void operator()(SCREEN* screen) const noexcept;
    };

    std::unique_ptr<SCREEN, CloseScreen> session_;
};
}  // namespace tui
