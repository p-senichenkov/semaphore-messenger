#include "tui/graphic/widgets/border.h"

#include <algorithm>
#include <string_view>
#include <utility>

namespace tui {
namespace {
void DrawBorder(Rect area, std::wstring_view title) {
    auto [top, left, rows, columns] = area;
    int bottom = top + rows - 1;
    int right = left + columns - 1;
    mvhline(top, left + 1, ACS_HLINE, columns - 2);
    mvhline(bottom, left + 1, ACS_HLINE, columns - 2);
    mvhline(top, left, ACS_ULCORNER, 1);
    mvhline(top, right, ACS_URCORNER, 1);
    mvhline(bottom, left, ACS_LLCORNER, 1);
    mvhline(bottom, right, ACS_LRCORNER, 1);
    mvvline(top + 1, left, ACS_VLINE, rows - 2);
    mvvline(top + 1, right, ACS_VLINE, rows - 2);
    if (!title.empty()) {
        std::wstring heading = L" ";
        heading.append(title);
        heading += L' ';
        drawing::DrawLine(top, left + 1, columns - 2, heading);
    }
}
}  // namespace

Border::Border(Widget& widget, std::wstring title)
    : widget_{widget}, title_{drawing::Sanitize(std::move(title))} {}

int Border::Width(int max_columns) const {
    if (max_columns < 3) {
        return 0;
    }

    int width = widget_.Width(max_columns - 2);
    if (width <= 0) {
        return 0;
    }
    int title_width = title_.empty() ? 0 : wcswidth(title_.c_str(), title_.size()) + 2;
    return std::min(max_columns, std::max(width, title_width) + 2);
}

int Border::Height(int columns, int max_rows) const {
    if (columns < 3 || max_rows < 3) {
        return 0;
    }

    int height = widget_.Height(columns - 2, max_rows - 2);
    return height > 0 ? height + 2 : 0;
}

void Border::Draw(Rect area) const {
    if (area.rows <= 2 || area.columns <= 2) {
        return;
    }
    DrawBorder(area, title_);
    widget_.Draw({area.top + 1, area.left + 1, area.rows - 2, area.columns - 2});
}
}  // namespace tui
