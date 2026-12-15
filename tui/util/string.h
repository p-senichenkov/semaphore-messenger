#pragma once

#include <clocale>
#include <cstddef>
#include <cstdlib>
#include <stdexcept>
#include <string>

namespace tui::util {
namespace detail {
// NOTE: These functions don't preserve embedded null-characters.
// I hope user doesn't have a null-character key on their keyboard
class StringConverter {
public:
    static StringConverter& Instance() {
        static StringConverter conv;
        return conv;
    }

    std::wstring Widen(std::string const& str) const {
        auto size = std::mbstowcs(nullptr, str.c_str(), 0);
        if (size == static_cast<std::size_t>(-1)) {
            throw std::runtime_error{"Invalid multibyte string"};
        }

        std::wstring result(size, L'\0');
        std::mbstowcs(result.data(), str.c_str(), size);
        return result;
    }

    std::string Narrow(std::wstring const& wstr) const {
        auto size = std::wcstombs(nullptr, wstr.c_str(), 0);
        if (size == static_cast<std::size_t>(-1)) {
            throw std::runtime_error{"Invalid wide string"};
        }

        std::string result(size, '\0');
        std::wcstombs(result.data(), wstr.c_str(), size);
        return result;
    }

private:
    StringConverter() {
        std::setlocale(LC_ALL, "");
    }
};
}  // namespace detail

inline std::wstring Widen(std::string const& str) {
    return detail::StringConverter::Instance().Widen(str);
}

inline std::string Narrow(std::wstring const& wstr) {
    return detail::StringConverter::Instance().Narrow(wstr);
}
}  // namespace tui::util
