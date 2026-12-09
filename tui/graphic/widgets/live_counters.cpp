#include "tui/graphic/widgets/live_counters.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

#include "tui/graphic/widgets/drawing.h"

namespace tui {
LiveCounters::LiveCounters(std::vector<Counter> counters) : counters_{std::move(counters)} {}

long& LiveCounters::At(std::wstring_view label) & {
    auto counter = std::ranges::find(counters_, label, &Counter::label);
    if (counter == counters_.end()) {
        throw std::out_of_range{"Counter label was not configured"};
    }
    return counter->value;
}

void LiveCounters::Draw(WINDOW& window, Rect area) const {
    if (!detail::ClearArea(window, area)) {
        return;
    }
    auto count = std::min(counters_.size(), static_cast<std::size_t>(area.rows));
    for (std::size_t index = 0; index < count; ++index) {
        auto const& [label, value] = counters_[index];
        detail::DrawLine(window, area.top + static_cast<int>(index), area.left, area.columns,
                         detail::Sanitize(label) + L": " + std::to_wstring(value));
    }
}
}  // namespace tui
