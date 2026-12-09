#pragma once

#include "tui/graphic/layouts/layout.h"
#include "tui/graphic/layouts/panel.h"

namespace tui {
class Centered final : public Layout {
public:
    explicit Centered(Panel panel) : panel_{panel} {}

    using Layout::Draw;
    void Draw(WINDOW& window, Rect area) const override;

private:
    Panel panel_;
};
}  // namespace tui
