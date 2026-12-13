#pragma once

#include <cstddef>
#include <string>
#include <utility>

#include "lib/util/log.h"
#include "tui/graphic/ncurses.h"
#include "tui/graphic/widgets/feed.h"
#include "tui/graphic/widgets/widget.h"
#include "tui/util/log.h"
#include "tui/util/string.h"

namespace tui {
class LogFeed final : public Widget {
public:
    explicit LogFeed(std::size_t capacity) : feed_(capacity) {
        Log2Callback([this](std::string&& msg) { feed_.Append(util::Widen(msg)); });
    }

    ~LogFeed() {
        messenger::log::Log2Stderr();
    }

    void Draw(WINDOW& window, Rect area) const override {
        feed_.Draw(window, std::move(area));
    }

private:
    Feed feed_;
};
}  // namespace tui
