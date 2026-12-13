#pragma once

#include <format>
#include <stdexcept>
#include <string_view>

namespace tui {
struct NcursesError : public std::runtime_error {
    explicit NcursesError(std::string_view function)
        : std::runtime_error(std::format("ncurses {}()", function)) {}

    NcursesError(std::string_view function, std::string_view detail)
        : std::runtime_error(std::format("ncurses {}(): {}", function, detail)) {}

    NcursesError(std::string_view function, std::string_view detail, int code)
        : std::runtime_error(std::format("ncurses {}(): {} (code {})", function, detail, code)) {}
};
}  // namespace tui
