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
// Send logs *both* to log feed widget and to previous consumer
class LogFeed final : public Widget {
public:
    explicit LogFeed(std::size_t capacity) : feed_(capacity) {
        messenger::log::GlobalLogConfig::WrapConsumer<AndCallbackConsumer>(
                [this](std::string const& msg) { feed_.Append(util::Widen(msg)); });
        LOG(DEBUG) << "Logging to log feed and previous consumer initialized";
    }

    ~LogFeed() {
        messenger::log::GlobalLogConfig::UnwrapConsumer<AndCallbackConsumer>();
        LOG(DEBUG) << "Logging restored to only previous consumer";
    }

    void Draw(Rect area) const override {
        feed_.Draw(std::move(area));
    }

private:
    Feed feed_;
};
}  // namespace tui
