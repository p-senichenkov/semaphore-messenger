#pragma once

#include "tui/graphic/layouts/layout.h"
#include "tui/graphic/layouts/panel.h"

namespace tui {
class Vertical final : public Layout {
public:
    Vertical(Panel top, Panel bottom);

    using Layout::Draw;
    void Draw(WINDOW& window, Rect area) const override;

private:
    Panel top_;
    Panel bottom_;
};

class Horizontal final : public Layout {
public:
    Horizontal(Panel left, Panel right);

    using Layout::Draw;
    void Draw(WINDOW& window, Rect area) const override;

private:
    Panel left_;
    Panel right_;
};
}  // namespace tui
