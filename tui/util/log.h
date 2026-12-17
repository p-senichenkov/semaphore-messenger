#pragma once

#include <functional>
#include <memory>
#include <string>
#include <utility>

#include "lib/util/ensure.h"
#include "lib/util/log.h"

namespace tui {
class AndCallbackConsumer final : public messenger::log::detail::ILogConsumer {
public:
    using Callback = std::function<void(std::string const&)>;

    AndCallbackConsumer(std::unique_ptr<ILogConsumer>&& consumer, Callback&& callback)
        : callback_(std::move(callback)) {
        ENSURE_MSG(callback_, "Callback cannot be nullptr");
        consumer_ = std::move(consumer);
    }

    void Consume(std::string&& msg) override {
        callback_(msg);
        consumer_->Consume(std::move(msg));
    }

    std::unique_ptr<ILogConsumer> ReleaseConsumer() noexcept {
        return std::move(consumer_);
    }

private:
    Callback callback_;
    std::unique_ptr<ILogConsumer> consumer_;
};
}  // namespace tui
