#include "tui/graphic/widgets/input_box.h"

#include <utility>

#include "tui/graphic/widgets/drawing.h"

namespace tui {
std::optional<std::wstring> InputBox::Handle(Key key) {
    bool enter = key.special ? key.value == KEY_ENTER : key.value == L'\r' || key.value == L'\n';
    bool backspace =
            key.special ? key.value == KEY_BACKSPACE : key.value == L'\b' || key.value == 127;
    if (enter) {
        if (!line_.empty()) {
            return std::exchange(line_, {});
        }
    } else if (backspace) {
        if (!line_.empty()) {
            line_.pop_back();
        }
    } else if (!key.special && wcwidth(static_cast<wchar_t>(key.value)) >= 0 && key.value != 0) {
        line_ += static_cast<wchar_t>(key.value);
    }
    return std::nullopt;
}

void InputBox::Draw(WINDOW& window, Rect area) const {
    if (!detail::ClearArea(window, area)) {
        return;
    }

    int width = 0;
    auto first = line_.size();
    while (first > 0) {
        int next_width = width + wcwidth(line_[first - 1]);
        if (next_width > area.columns - 1) {
            break;
        }
        width = next_width;
        --first;
    }
    while (first < line_.size() && wcwidth(line_[first]) == 0) {
        ++first;
    }
    if (first < line_.size()) {
        mvwaddwstr(&window, area.top, area.left, line_.c_str() + first);
    }
    wmove(&window, area.top, area.left + width);
}
}  // namespace tui
