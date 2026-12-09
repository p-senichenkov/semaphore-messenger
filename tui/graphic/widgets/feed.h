#pragma once

#include <cstddef>
#include <deque>
#include <string>

#include "tui/graphic/widgets/widget.h"

namespace tui {
class Feed : public Widget {
public:
    explicit Feed(std::size_t capacity);

    void Append(std::wstring line);
    // Draws the newest entries that fit in the given area.
    void Draw(WINDOW& window, Rect area) const override;

private:
    std::size_t capacity_;
    std::deque<std::wstring> lines_;
};
}  // namespace tui
