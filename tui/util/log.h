#pragma once

#include <functional>
#include <string>
#include <utility>

#include "lib/util/ensure.h"
#include "lib/util/log.h"

namespace tui {
class CallbackLogConsumer final : public messenger::log::detail::ILogConsumer {
public:
    using Callback = std::function<void(std::string&&)>;

    explicit CallbackLogConsumer(Callback&& callback) : callback_(std::move(callback)) {
        ENSURE_MSG(callback_, "Callback cannot be nullptr");
    }

    void Consume(std::string&& msg) override {
        callback_(std::move(msg));
    }

private:
    Callback callback_;
};
}  // namespace tui
