#include "tui/messenger_widgets/messenger_holder.h"

#include <cstddef>
#include <memory>
#include <stop_token>
#include <string>
#include <string_view>
#include <utility>

#include "lib/messages/user_text.h"
#include "lib/messenger/messenger.h"
#include "lib/util/log.h"
#include "tui/util/string.h"

using namespace tui;
using namespace std::chrono_literals;

namespace {
constexpr static std::size_t kMessageFeedCapacity = 64;
constexpr static std::wstring_view kOurMessagePrefix = L"You: ";
constexpr static std::wstring_view kTheirMessagePrefix = L"They: ";
constexpr static auto kInputTimeout = 500ms;
}  // namespace

MessengerHolder::MessengerHolder(std::unique_ptr<messenger::IMessenger>&& messenger)
    : messenger_(std::move(messenger)),
      message_feed_(kMessageFeedCapacity),
      threads_({[this](std::stop_token token) { ReceiveMessages(token); },
                [this](std::stop_token token) { SendMessages(token); }}) {}

void MessengerHolder::ReceiveMessages(std::stop_token token) {
    while (!token.stop_requested()) {
        auto msg = messenger_->WaitRead(token);
        LOG(DEBUG) << "Got message: " << msg;
        // We don't need a queue, since Feed doesn't block on Append
        message_feed_.Append(std::wstring{kTheirMessagePrefix} + util::Widen(msg));
    }
}

void MessengerHolder::SendMessages(std::stop_token token) {
    while (!token.stop_requested()) {
        auto msg = input_.GetValue(kInputTimeout);
        if (msg && !msg->empty()) {
            auto narrow_msg = util::Narrow(*msg);
            if (narrow_msg.size() >= messenger::kMaxPayloadSizeBytes) {
                LOG(INFO) << "Message is too long, maximum size is "
                          << messenger::kMaxPayloadSizeBytes - 1 << " bytes\n";
                continue;
            }
            message_feed_.Append(std::wstring{kOurMessagePrefix} + *msg);
            LOG(DEBUG) << "Sending message: " << narrow_msg;
            messenger_->Write(std::move(narrow_msg), token);
        }
    }
}
