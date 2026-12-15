#include "tui/graphic/widgets/text_box.h"

#include <algorithm>
#include <initializer_list>
#include <utility>

namespace tui {
TextBox::TextBox(std::initializer_list<std::wstring> lines) : lines_{std::move(lines)} {
    for (auto& line : lines_) {
        line = drawing::Sanitize(std::move(line));
    }
}

int TextBox::Width(int max_columns) const {
    if (lines_.empty() || max_columns < 4) {
        return 0;
    }

    int width = 0;
    for (auto const& line : lines_) {
        int line_width = wcswidth(line.c_str(), line.size());
        if (line_width >= max_columns) {
            return max_columns;
        }
        width = std::max(width, line_width);
    }
    return width;
}

int TextBox::Height(int columns, int max_rows) const {
    return static_cast<int>(lines_.size());
}

void TextBox::Draw(Rect area) const {
    if (area.IsEmpty()) {
        return;
    }
    drawing::ClearArea(area);

    int row = area.top;
    for (auto line : lines_) {
        drawing::DrawLine(row, area.left, area.columns, line);
        ++row;
    }
}
}  // namespace tui
