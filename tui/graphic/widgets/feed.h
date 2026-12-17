#pragma once

#include <cstddef>
#include <deque>
#include <mutex>
#include <string>

#include "tui/graphic/widgets/widget.h"

namespace tui {
class Feed : public Widget {
public:
    explicit Feed(std::size_t capacity);

    void Append(std::wstring&& line);
    void Draw(Rect area) const override;

private:
    std::size_t capacity_;
    mutable std::mutex mutex_;
    std::deque<std::wstring> lines_;
};
}  // namespace tui
