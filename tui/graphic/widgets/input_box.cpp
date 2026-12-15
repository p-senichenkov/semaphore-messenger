#include "tui/graphic/widgets/input_box.h"

#include <utility>

namespace tui {
void InputBox::Handle(Key key) {
    bool enter = key.special ? key.value == KEY_ENTER : key.value == L'\r' || key.value == L'\n';
    bool backspace =
            key.special ? key.value == KEY_BACKSPACE : key.value == L'\b' || key.value == 127;
    if (enter) {
        if (!line_.empty()) {
            queue_.Push(std::exchange(line_, {}));
            return;
        }
    } else if (backspace) {
        if (!line_.empty()) {
            line_.pop_back();
        }
    } else if (!key.special && wcwidth(static_cast<wchar_t>(key.value)) >= 0 && key.value != 0) {
        line_ += static_cast<wchar_t>(key.value);
    }
}

void InputBox::Draw(Rect area) const {
    if (area.IsEmpty()) {
        return;
    }
    drawing::ClearArea(area);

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
        mvaddwstr(area.top, area.left, line_.c_str() + first);
    }
    move(area.top, area.left + width);
}
}  // namespace tui
