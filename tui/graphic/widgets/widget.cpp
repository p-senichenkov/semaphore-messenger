#include "tui/graphic/widgets/widget.h"

#include <string>
#include <string_view>

namespace {
std::wstring_view TakeLine(std::wstring_view text, int columns) {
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
    return text.substr(0, count);
}
}  // namespace

namespace tui {
namespace drawing {
std::wstring Sanitize(std::wstring text) {
    for (wchar_t& character : text) {
        if (character == L'\0' || wcwidth(character) < 0) {
            character = L' ';
        }
    }
    return text;
}

void DrawLine(int row, int column, int columns, std::wstring_view text) {
    auto line = TakeLine(text, columns);
    if (!line.empty()) {
        mvaddnwstr(row, column, line.data(), static_cast<int>(line.size()));
    }
}

void ClearArea(Rect area) {
    for (int row = area.top; row < area.top + area.rows; ++row) {
        mvhline(row, area.left, ' ', area.columns);
    }
}
}  // namespace drawing

int Widget::Width(int max_columns) const {
    return max_columns;
}

int Widget::Height(int, int max_rows) const {
    return max_rows;
}
}  // namespace tui
