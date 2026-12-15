#pragma once

#include <string>

#include "tui/graphic/ncurses.h"

namespace tui {
struct Rect {
    int top;
    int left;
    int rows;
    int columns;

    bool IsEmpty() const noexcept {
        return rows <= 0 || columns <= 0;
    }
};

namespace drawing {
std::wstring Sanitize(std::wstring text);
void DrawLine(int row, int column, int columns, std::wstring_view text);

void ClearArea(Rect area);
}  // namespace drawing

class Widget {
public:
    virtual ~Widget() = default;
    virtual void Draw(Rect area) const = 0;
    virtual int Width(int max_columns) const;
    virtual int Height(int columns, int max_rows) const;
};
}  // namespace tui
