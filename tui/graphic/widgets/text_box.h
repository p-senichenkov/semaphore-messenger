#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "tui/graphic/widgets/widget.h"

namespace tui {
class TextBox : public Widget {
public:
    explicit TextBox(std::vector<std::wstring> lines);
    void Draw(WINDOW& window, Rect area) const override;
    int Width(int max_columns) const override;
    int Height(int columns, int max_rows) const override;

private:
    std::vector<std::wstring_view> Wrap(int columns, int max_rows) const;

    std::vector<std::wstring> lines_;
};
}  // namespace tui
