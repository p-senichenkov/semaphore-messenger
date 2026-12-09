#pragma once

#include <memory>

#include "tui/graphic/ncurses.h"

namespace tui {
struct Key {
    wint_t value;
    bool special;
};

// Initialize LC_CTYPE before opening a session. Use one session on the UI thread.
class Terminal {
public:
    Terminal();
    Terminal(Terminal const&) = delete;
    Terminal& operator=(Terminal const&) = delete;

    WINDOW& Screen() const;
    Key ReadKey() const;

private:
    struct CloseScreen {
        void operator()(SCREEN* screen) const noexcept;
    };

    std::unique_ptr<SCREEN, CloseScreen> session_;
};
}  // namespace tui
