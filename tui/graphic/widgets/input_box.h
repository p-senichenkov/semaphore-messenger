#pragma once

#include <optional>
#include <string>

#include "tui/graphic/terminal.h"
#include "tui/graphic/widgets/widget.h"

namespace tui {
class InputBox : public Widget {
public:
    // Returns a nonempty line on Enter and resets the input.
    std::optional<std::wstring> Handle(Key key);
    // Draws the input on the first row and places the cursor after the visible text.
    void Draw(WINDOW& window, Rect area) const override;

private:
    std::wstring line_;
};
}  // namespace tui
