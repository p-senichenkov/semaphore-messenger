#pragma once

#include <cstddef>
#include <functional>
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

void Refresh(WINDOW& screen);
// Is Ctrl+D or Ctrl+C
bool IsExitKey(tui::Key key);

class Terminal {
public:
    Terminal();
    Terminal(Terminal const&) = delete;
    Terminal& operator=(Terminal const&) = delete;

    WINDOW& Screen() const;
    Key ReadKey() const;
    std::optional<Key> TryReadKey(int timeout_ms = 0) const;

    // on_key should return true to continue, false to abort; on_key may throw Interrupted
    void Show(Layout& window, std::function<bool(Key const&)> on_key);
    // Shows window until stop is requested. Periodically checks exit keys
    void Show(Layout& window, std::stop_token token);

private:
    struct CloseScreen {
        void operator()(SCREEN* screen) const noexcept;
    };

    void Show(Layout& window, int read_key_timeout_ms,
              std::function<bool(Key const&)> on_key = nullptr,
              std::optional<std::stop_token> token = std::nullopt);

    std::unique_ptr<SCREEN, CloseScreen> session_;
};
}  // namespace tui
