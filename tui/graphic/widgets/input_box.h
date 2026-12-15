#pragma once

#include <optional>
#include <string>

#include "lib/util/async_queue.h"
#include "tui/graphic/terminal.h"
#include "tui/graphic/widgets/widget.h"

namespace tui {
class InputBox : public Widget {
public:
    void Handle(Key key);
    void Draw(Rect area) const override;

    template <typename Rep, typename Period>
    std::optional<std::wstring> GetValue(std::chrono::duration<Rep, Period> timeout) {
        return queue_.WaitPop(timeout);
    }

private:
    std::wstring line_;
    messenger::util::AsyncQueue<std::wstring> queue_;
};
}  // namespace tui
