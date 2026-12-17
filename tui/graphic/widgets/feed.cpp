#include "tui/graphic/widgets/feed.h"

#include <algorithm>
#include <mutex>
#include <utility>

namespace tui {
Feed::Feed(std::size_t capacity) : capacity_{capacity} {}

void Feed::Append(std::wstring&& line) {
    std::lock_guard lock{mutex_};
    lines_.push_back(drawing::Sanitize(std::move(line)));
    if (lines_.size() > capacity_) {
        lines_.pop_front();
    }
}

void Feed::Draw(Rect area) const {
    if (area.IsEmpty()) {
        return;
    }
    drawing::ClearArea(area);
    std::lock_guard lock{mutex_};
    auto count = std::min(lines_.size(), static_cast<std::size_t>(area.rows));
    int row = area.top;
    for (auto index = lines_.size() - count; index < lines_.size(); ++index) {
        drawing::DrawLine(row++, area.left, area.columns, lines_[index]);
    }
}
}  // namespace tui
