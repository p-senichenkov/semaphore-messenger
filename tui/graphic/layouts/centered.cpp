#include "tui/graphic/layouts/centered.h"

#include <algorithm>

namespace tui {
void Centered::Draw(WINDOW& window, Rect area) const {
    if (area.rows <= 0 || area.columns <= 0) {
        return;
    }

    auto const& widget = panel_.Content();
    int columns = std::min(area.columns, widget.Width(area.columns));
    if (columns <= 0) {
        return;
    }
    int rows = std::min(area.rows, widget.Height(columns, area.rows));
    if (rows > 0) {
        widget.Draw(window, {area.top + (area.rows - rows) / 2,
                             area.left + (area.columns - columns) / 2, rows, columns});
    }
}
}  // namespace tui
