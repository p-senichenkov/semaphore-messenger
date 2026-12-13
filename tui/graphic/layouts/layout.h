#pragma once

#include "tui/graphic/widgets/widget.h"

namespace tui {
class Layout : public Widget {
public:
    using Widget::Draw;
    void Draw() const;
};
}  // namespace tui
