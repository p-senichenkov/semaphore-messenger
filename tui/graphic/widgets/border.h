#pragma once

#include <string>

#include "tui/graphic/widgets/widget.h"

namespace tui {
class Border final : public Widget {
public:
    // The wrapped widget must outlive the border.
    explicit Border(Widget& widget, std::wstring title = {});
    void Draw(WINDOW& window, Rect area) const override;
    int Width(int max_columns) const override;
    int Height(int columns, int max_rows) const override;

private:
    Widget const& widget_;
    std::wstring title_;
};
}  // namespace tui
