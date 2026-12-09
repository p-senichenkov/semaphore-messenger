#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "tui/graphic/widgets/widget.h"

namespace tui {
class LiveCounters : public Widget {
public:
    struct Counter {
        std::wstring label;
        long value;
    };

    // Counters are displayed in the given order.
    explicit LiveCounters(std::vector<Counter> counters);

    /// @throws std::out_of_range if the label was not configured.
    long& At(std::wstring_view label) &;
    void Draw(WINDOW& window, Rect area) const override;

private:
    std::vector<Counter> counters_;
};
}  // namespace tui
