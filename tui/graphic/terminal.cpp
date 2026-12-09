#include "tui/graphic/terminal.h"

#include <cerrno>
#include <stdexcept>
#include <unistd.h>

#include "tui/graphic/ncurses_error.h"

namespace tui {
Terminal::Terminal() {
    if (!isatty(STDIN_FILENO) || !isatty(STDOUT_FILENO)) {
        throw std::runtime_error{"The TUI requires a terminal on stdin and stdout"};
    }

    session_.reset(newterm(nullptr, stdout, stdin));
    if (!session_) {
        throw NcursesError{"newterm", "could not open a screen. Check TERM and terminfo"};
    }

    if (raw() == ERR) {
        throw NcursesError{"raw", "could not enable raw keyboard input"};
    }
    if (noecho() == ERR) {
        throw NcursesError{"noecho", "could not turn off keyboard echo"};
    }
    if (keypad(&Screen(), TRUE) == ERR) {
        throw NcursesError{"keypad", "could not enable function-key decoding"};
    }
}

void Terminal::CloseScreen::operator()(SCREEN* screen) const noexcept {
    endwin();
    delscreen(screen);
}

WINDOW& Terminal::Screen() const {
    return *stdscr;
}

Key Terminal::ReadKey() const {
    wint_t value{};
    WINDOW& screen = Screen();
    errno = 0;
    int result = wget_wch(&screen, &value);
    if (result == ERR) {
        throw NcursesError{"wget_wch", "could not read a key"};
    }
    return {value, result == KEY_CODE_YES};
}
}  // namespace tui
