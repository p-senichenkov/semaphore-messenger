#pragma once

#include "tui/graphic/layouts/layout.h"
#include "tui/graphic/layouts/panel.h"
#include "tui/graphic/widgets/widget.h"

namespace tui {
class Centered final : public Layout {
public:
    explicit Centered(Panel panel) : panel_{panel} {}

    explicit Centered(Widget& widget) : Centered(Span{widget}) {}

    using Layout::Draw;
    void Draw(Rect area) const override;

private:
    Panel panel_;
};
}  // namespace tui
