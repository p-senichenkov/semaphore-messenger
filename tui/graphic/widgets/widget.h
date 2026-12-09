#pragma once

#include "tui/graphic/ncurses.h"

namespace tui {
struct Rect {
    int top;
    int left;
    int rows;
    int columns;
};

class Widget {
public:
    virtual ~Widget() = default;
    virtual void Draw(WINDOW& window, Rect area) const = 0;
    virtual int Width(int max_columns) const;
    virtual int Height(int columns, int max_rows) const;
};
}  // namespace tui
