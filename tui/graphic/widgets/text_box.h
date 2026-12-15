#pragma once

#include <initializer_list>
#include <string>
#include <vector>

#include "tui/graphic/widgets/widget.h"

namespace tui {
class TextBox : public Widget {
public:
    explicit TextBox(std::initializer_list<std::wstring> lines);

    void Draw(Rect area) const override;
    int Width(int max_columns) const override;
    int Height(int columns, int max_rows) const override;

private:
    std::vector<std::wstring> lines_;
};
}  // namespace tui
