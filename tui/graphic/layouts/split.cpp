#include "tui/graphic/layouts/split.h"

#include <optional>
#include <stdexcept>

namespace tui {
namespace {
void CheckPanels(Panel const& first, Panel const& second) {
    if (first.Extent() && second.Extent()) {
        throw std::invalid_argument{"A layout cannot split space between two fixed panels"};
    }
}

std::optional<int> FirstExtent(Panel const& first, Panel const& second, int available) {
    if (available <= 0) {
        return std::nullopt;
    }
    if (auto extent = first.Extent()) {
        return *extent <= available ? extent : std::nullopt;
    }
    if (auto extent = second.Extent()) {
        if (*extent > available) {
            return std::nullopt;
        }
        return available - *extent;
    }
    return available / 2;
}

void DrawPanel(WINDOW& window, Panel const& panel, Rect area) {
    if (area.rows > 0 && area.columns > 0) {
        panel.Content().Draw(window, area);
    }
}
}  // namespace

Vertical::Vertical(Panel top, Panel bottom) : top_{top}, bottom_{bottom} {
    CheckPanels(top_, bottom_);
}

void Vertical::Draw(WINDOW& window, Rect area) const {
    if (auto rows = FirstExtent(top_, bottom_, area.rows)) {
        DrawPanel(window, top_, {area.top, area.left, *rows, area.columns});
        DrawPanel(window, bottom_, {area.top + *rows, area.left, area.rows - *rows, area.columns});
    }
}

Horizontal::Horizontal(Panel left, Panel right) : left_{left}, right_{right} {
    CheckPanels(left_, right_);
}

void Horizontal::Draw(WINDOW& window, Rect area) const {
    if (auto columns = FirstExtent(left_, right_, area.columns)) {
        DrawPanel(window, left_, {area.top, area.left, area.rows, *columns});
        DrawPanel(window, right_,
                  {area.top, area.left + *columns, area.rows, area.columns - *columns});
    }
}
}  // namespace tui
