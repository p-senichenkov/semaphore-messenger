#include "tui/graphic/terminal.h"

#include <cerrno>
#include <clocale>
#include <future>
#include <ncursesw/curses.h>
#include <optional>
#include <stdexcept>

#include "tui/graphic/terminal.h"

using namespace tui;

namespace {
constexpr static int kRefreshPeriodMs = 100;

bool IsExitKey(Key key) {
    return !key.special && (key.value == 3 || key.value == 4);
}

std::optional<Key> TryReadKey() {
    wint_t value{};
    errno = 0;
    int result = get_wch(&value);
    if (result == ERR) {
        return std::nullopt;
    }
    return Key{value, result == KEY_CODE_YES};
}
}  // namespace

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

    // NOTE: This setting is global. If we ever need blocking ReadKey(), this line should be moved
    timeout(kRefreshPeriodMs);
}

void Terminal::CloseScreen::operator()(SCREEN* screen) const noexcept {
    endwin();
    delscreen(screen);
}

void Terminal::Show(Layout& window, std::function<void(Key const&)> on_key,
                    std::optional<std::stop_token> token, std::optional<std::future<void>> future) {
    using namespace std::chrono_literals;

    int previous_cursor = curs_set(0);
    while (!token || !token->stop_requested()) {
        erase();
        window.Draw();
        if (refresh() == ERR) {
            throw tui::NcursesError{"refresh"};
        }

        if (future && future->wait_for(0ms) == std::future_status::ready) {
            future->get();
            break;
        }

        if (auto maybe_key = TryReadKey()) {
            if (IsExitKey(*maybe_key)) {
                throw Interrupted{};
            }
            if (on_key) {
                on_key(*maybe_key);
            }
        }
    }
    if (previous_cursor != ERR) {
        curs_set(previous_cursor);
    }
}
