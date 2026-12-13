#include "tui/graphic/widgets/feed.h"

#include <algorithm>
#include <utility>

#include "tui/graphic/widgets/drawing.h"

namespace tui {
Feed::Feed(std::size_t capacity) : capacity_{capacity} {}

void Feed::Append(std::wstring&& line) {
    lines_.push_back(detail::Sanitize(std::move(line)));
    if (lines_.size() > capacity_) {
        lines_.pop_front();
    }
}

void Feed::Draw(WINDOW& window, Rect area) const {
    if (!detail::ClearArea(window, area)) {
        return;
    }
    auto count = std::min(lines_.size(), static_cast<std::size_t>(area.rows));
    int row = area.top;
    for (auto index = lines_.size() - count; index < lines_.size(); ++index) {
        detail::DrawLine(window, row++, area.left, area.columns, lines_[index]);
    }
}
}  // namespace tui
