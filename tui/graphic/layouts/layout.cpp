#include "tui/graphic/layouts/layout.h"

namespace tui {
void Layout::Draw() const {
    Draw({0, 0, LINES, COLS});
}
}  // namespace tui
