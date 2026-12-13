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

    explicit LiveCounters(std::vector<Counter> counters);

    long& At(std::wstring_view label) &;
    void Draw(WINDOW& window, Rect area) const override;

private:
    std::vector<Counter> counters_;
};
}  // namespace tui
