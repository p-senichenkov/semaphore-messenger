#include "tui/graphic/widgets/widget.h"

namespace tui {
int Widget::Width(int max_columns) const {
    return max_columns;
}

int Widget::Height(int, int max_rows) const {
    return max_rows;
}
}  // namespace tui
