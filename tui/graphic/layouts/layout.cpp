#include "tui/graphic/layouts/layout.h"

namespace tui {
void Layout::Draw(WINDOW& window) const {
    int rows;
    int columns;
    getmaxyx(&window, rows, columns);
    Draw(window, {0, 0, rows, columns});
}
}  // namespace tui
