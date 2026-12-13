#pragma once

#include <memory>
#include <stop_token>

#include "lib/messenger/messenger.h"
#include "lib/util/async_threads.h"
#include "tui/graphic/widgets/feed.h"
#include "tui/messenger_widgets/async_input_box.h"

namespace tui {
class MessengerHolder {
public:
    explicit MessengerHolder(std::unique_ptr<messenger::IMessenger>&& messenger);

    Feed& MessageFeed() noexcept {
        return message_feed_;
    }

    AsyncInputBox& InputBox() noexcept {
        return input_;
    }

private:
    void ReceiveMessages(std::stop_token token);
    void SendMessages(std::stop_token token);

    std::unique_ptr<messenger::IMessenger> messenger_;

    Feed message_feed_;
    AsyncInputBox input_;

    messenger::util::AsyncThreads threads_;
};
}  // namespace tui
