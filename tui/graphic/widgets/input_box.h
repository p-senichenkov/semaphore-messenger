#pragma once

#include <optional>
#include <string>

#include "tui/graphic/terminal.h"
#include "tui/graphic/widgets/widget.h"

namespace tui {
class InputBox : public Widget {
public:
    std::optional<std::wstring> Handle(Key key);
    void Draw(WINDOW& window, Rect area) const override;

private:
    std::wstring line_;
};
}  // namespace tui
