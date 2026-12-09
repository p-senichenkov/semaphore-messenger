#include "tui/graphic/widgets/text_box.h"

#include <algorithm>
#include <utility>

#include "tui/graphic/widgets/drawing.h"

namespace tui {
TextBox::TextBox(std::vector<std::wstring> lines) : lines_{std::move(lines)} {
    for (auto& line : lines_) {
        line = detail::Sanitize(std::move(line));
    }
}

std::vector<std::wstring_view> TextBox::Wrap(int columns, int max_rows) const {
    if (columns < 4 || max_rows <= 0) {
        return {};
    }

    auto max_lines = static_cast<std::size_t>(max_rows);
    std::vector<std::wstring_view> wrapped;
    for (std::wstring_view text : lines_) {
        if (wrapped.size() == max_lines) {
            break;
        }
        do {
            wrapped.push_back(detail::TakeLine(text, columns - 2));
        } while (!text.empty() && wrapped.size() < max_lines);
    }
    return wrapped;
}

int TextBox::Width(int max_columns) const {
    if (lines_.empty() || max_columns < 4) {
        return 0;
    }

    int width = 4;
    for (auto const& line : lines_) {
        int line_width = wcswidth(line.c_str(), line.size());
        if (line_width >= max_columns - 2) {
            return max_columns;
        }
        width = std::max(width, line_width + 2);
    }
    return width;
}

int TextBox::Height(int columns, int max_rows) const {
    return static_cast<int>(Wrap(columns, max_rows).size());
}

void TextBox::Draw(WINDOW& window, Rect area) const {
    if (!detail::ClearArea(window, area)) {
        return;
    }

    int row = area.top;
    for (auto line : Wrap(area.columns, area.rows)) {
        if (!line.empty()) {
            mvwaddnwstr(&window, row, area.left + 1, line.data(), static_cast<int>(line.size()));
        }
        ++row;
    }
}
}  // namespace tui
