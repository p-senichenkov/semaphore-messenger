#pragma once

#include <cstddef>
#include <memory>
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
    explicit LogFeed(std::size_t capacity)
        : feed_(capacity),
          prev_consumer_(messenger::log::GlobalLogConfig::ExchangeConsumer(
                  std::make_unique<CallbackLogConsumer>([this](std::string&& msg) {
                      feed_.Append(util::Widen(msg));
                      prev_consumer_->Consume(std::move(msg));
                  }))) {
        LOG(DEBUG) << "Logging to log feed and previous consumer initialized";
    }

    ~LogFeed() {
        messenger::log::GlobalLogConfig::SetConsumer(std::move(prev_consumer_));
        LOG(DEBUG) << "Logging restored to only previous consumer";
    }

    void Draw(Rect area) const override {
        feed_.Draw(std::move(area));
    }

private:
    Feed feed_;

    std::unique_ptr<messenger::log::detail::ILogConsumer> prev_consumer_;
};
}  // namespace tui
