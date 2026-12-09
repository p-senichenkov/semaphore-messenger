#include "tui/graphic/widgets/drawing.h"

namespace tui::detail {
std::wstring Sanitize(std::wstring text) {
    for (wchar_t& character : text) {
        if (character == L'\0' || wcwidth(character) < 0) {
            character = L' ';
        }
    }
    return text;
}

std::wstring_view TakeLine(std::wstring_view& text, int columns) {
    if (columns <= 0) {
        return {};
    }
    while (!text.empty() && wcwidth(text.front()) == 0) {
        text.remove_prefix(1);
    }
    int count = 0;
    int width = 0;
    for (wchar_t character : text) {
        width += wcwidth(character);
        if (width > columns) {
            break;
        }
        ++count;
    }
    auto line = text.substr(0, count);
    text.remove_prefix(count);
    return line;
}

void DrawLine(WINDOW& window, int row, int column, int columns, std::wstring_view text) {
    auto line = TakeLine(text, columns);
    if (!line.empty()) {
        mvwaddnwstr(&window, row, column, line.data(), static_cast<int>(line.size()));
    }
}

bool ClearArea(WINDOW& window, Rect area) {
    if (area.rows <= 0 || area.columns <= 0) {
        return false;
    }
    for (int row = area.top; row < area.top + area.rows; ++row) {
        mvwhline(&window, row, area.left, ' ', area.columns);
    }
    return true;
}
}  // namespace tui::detail
