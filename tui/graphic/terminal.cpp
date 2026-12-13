#include "tui/graphic/terminal.h"

#include <cerrno>
#include <clocale>
#include <ncursesw/curses.h>
#include <optional>
#include <stdexcept>

#include "tui/graphic/ncurses_error.h"
#include "tui/graphic/terminal.h"

namespace {
class ReadTimeout {
public:
    explicit ReadTimeout(int timeout_ms) : prev_value_{wgetdelay(stdscr)} {
        timeout(timeout_ms);
    }

    ~ReadTimeout() {
        timeout(prev_value_);
    }

private:
    int prev_value_;
};
}  // namespace

namespace tui {
void Refresh() {
    if (refresh() == ERR) {
        throw tui::NcursesError{"refresh", "could not update the terminal display"};
    }
}

bool IsExitKey(tui::Key key) {
    return !key.special && (key.value == 3 || key.value == 4);
}

Terminal::Terminal() {
    session_.reset(newterm(nullptr, stdout, stdin));
    if (!session_) {
        throw NcursesError{"newterm"};
    }

    if (raw() == ERR) {
        throw NcursesError{"raw"};
    }
    if (noecho() == ERR) {
        throw NcursesError{"noecho"};
    }
    if (keypad(stdscr, TRUE) == ERR) {
        throw NcursesError{"keypad"};
    }
    if (!std::setlocale(LC_CTYPE, "")) {
        throw std::runtime_error{"Could not initialize the terminal locale"};
    }
}

void Terminal::CloseScreen::operator()(SCREEN* screen) const noexcept {
    endwin();
    delscreen(screen);
}

Key Terminal::ReadKey() const {
    auto maybe_key = TryReadKey(-1);
    if (!maybe_key) {
        throw NcursesError{"get_wch"};
    }
    return *maybe_key;
}

std::optional<Key> Terminal::TryReadKey(int timeout_ms) const {
    ReadTimeout read_timeout{timeout_ms};

    wint_t value{};
    errno = 0;
    int result = get_wch(&value);
    if (result == ERR) {
        return std::nullopt;
    }
    return Key{value, result == KEY_CODE_YES};
}

void Terminal::Show(Layout& window, std::function<bool(Key const&)> on_key) {
    Show(window, -1, on_key);
}

void Terminal::Show(Layout& window, std::stop_token token) {
    constexpr static int kRefreshPeriodMs = 100;

    Show(window, kRefreshPeriodMs, nullptr, token);
}

void Terminal::Show(Layout& window, int read_key_timeout_ms, std::function<bool(Key const&)> on_key,
                    std::optional<std::stop_token> token) {
    int previous_cursor = curs_set(0);
    while (!token || !token->stop_requested()) {
        erase();
        window.Draw();
        tui::Refresh();

        if (auto maybe_key = TryReadKey(read_key_timeout_ms)) {
            if (IsExitKey(*maybe_key)) {
                throw Interrupted{};
            }
            if (!on_key(*maybe_key)) {
                break;
            }
        }
    }
    if (previous_cursor != ERR) {
        curs_set(previous_cursor);
    }
}
}  // namespace tui
