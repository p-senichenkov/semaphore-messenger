#pragma once

#include <chrono>
#include <optional>
#include <string>
#include <utility>

#include "lib/util/async_queue.h"
#include "tui/graphic/ncurses.h"
#include "tui/graphic/widgets/input_box.h"
#include "tui/graphic/widgets/widget.h"

namespace tui {
class AsyncInputBox final : public Widget {
public:
    void Handle(Key key) {
        auto val = input_.Handle(key);
        if (val) {
            queue_.Push(std::move(*val));
        }
    }

    template <typename Rep, typename Period>
    std::optional<std::wstring> GetValue(std::chrono::duration<Rep, Period> timeout) {
        return queue_.WaitPop(timeout);
    }

    void Draw(WINDOW& window, Rect rect) const override {
        input_.Draw(window, std::move(rect));
    }

private:
    InputBox input_;
    messenger::util::AsyncQueue<std::wstring> queue_;
};
}  // namespace tui
