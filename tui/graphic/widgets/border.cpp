#include "tui/graphic/widgets/border.h"

#include <algorithm>
#include <string_view>
#include <utility>

#include "tui/graphic/widgets/drawing.h"

namespace tui {
namespace {
/// @returns false if the area is smaller than three rows or three columns.
bool DrawBorder(WINDOW& window, Rect area, std::wstring_view title) {
    auto [top, left, rows, columns] = area;
    if (rows < 3 || columns < 3) {
        return false;
    }
    int bottom = top + rows - 1;
    int right = left + columns - 1;
    mvwhline(&window, top, left + 1, ACS_HLINE, columns - 2);
    mvwhline(&window, bottom, left + 1, ACS_HLINE, columns - 2);
    mvwhline(&window, top, left, ACS_ULCORNER, 1);
    mvwhline(&window, top, right, ACS_URCORNER, 1);
    mvwhline(&window, bottom, left, ACS_LLCORNER, 1);
    mvwhline(&window, bottom, right, ACS_LRCORNER, 1);
    mvwvline(&window, top + 1, left, ACS_VLINE, rows - 2);
    mvwvline(&window, top + 1, right, ACS_VLINE, rows - 2);
    if (!title.empty()) {
        std::wstring heading = L" ";
        heading.append(title);
        heading += L' ';
        detail::DrawLine(window, top, left + 1, columns - 2, heading);
    }
    return true;
}
}  // namespace

Border::Border(Widget& widget, std::wstring title)
    : widget_{widget}, title_{detail::Sanitize(std::move(title))} {}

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

void Border::Draw(WINDOW& window, Rect area) const {
    if (DrawBorder(window, area, title_)) {
        widget_.Draw(window, {area.top + 1, area.left + 1, area.rows - 2, area.columns - 2});
    }
}
}  // namespace tui
