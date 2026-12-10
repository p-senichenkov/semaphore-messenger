#include "lib/messenger/message_io.h"

#include <algorithm>
#include <cstring>
#include <stop_token>
#include <string>
#include <string_view>
#include <utility>

#include "lib/messages/control_area.h"
#include "lib/messages/user_text.h"
#include "lib/system/system_error.h"
#include "lib/util/bit_flags.h"
#include "lib/util/log.h"

using namespace messenger;

namespace {
constexpr static bool kDebugCleanReadMessages = true;
constexpr static std::string_view kCleanMsgText = "MOVED-OUT";
}  // namespace

void MessageIO::Write(std::string&& message, std::stop_token token) {
    while (!token.stop_requested()) {
        try {
            TryWrite(std::move(message));
            return;
        } catch (system::SystemTimeoutError const&) {
        } catch (system::IpcResourceNotFound const& exc) {
            throw IpcResourceDeleted(exc.what());
        }
    }
    LOG(DEBUG) << "Interrupted by stop_token in Write";
}

std::string MessageIO::Read(std::stop_token token) {
    while (!token.stop_requested()) {
        try {
            return TryRead();
        } catch (system::SystemTimeoutError const&) {
        } catch (system::IpcResourceNotFound const& exc) {
            throw IpcResourceDeleted(exc.what());
        }
    }
    LOG(DEBUG) << "Interruped by stop_token in Read";
    return "";
}

std::string MessageIO::TryRead() {
    ipc_resources_->OurReadSemaphore().Dec(semop_timeout_);

    CheckControlArea();

    auto const& payload = ipc_resources_->OurMsgPlace().payload;
    std::string message{payload, std::ranges::find(payload, '\0')};
    if constexpr (kDebugCleanReadMessages) {
        std::memcpy(ipc_resources_->OurMsgPlace().payload, kCleanMsgText.data(),
                    kCleanMsgText.size() + 1);
    }
    ipc_resources_->TheirWriteSemaphore().Inc();

    return message;
}

void MessageIO::TryWrite(std::string&& message) {
    if (message.empty()) {
        throw WriteError{"Empty message"};
    }
    if (message.size() > kMaxPayloadSizeBytes) {
        throw WriteError{"Message is too long"};
    }

    UserTextMsg user_text_msg;
    std::memcpy(user_text_msg.payload, message.c_str(), message.size() + 1);

    ipc_resources_->OurWriteSemaphore().Dec(semop_timeout_);

    auto& their_msg_place = ipc_resources_->TheirMsgPlace();
    their_msg_place = std::move(user_text_msg);

    ipc_resources_->TheirReadSemaphore().Inc();
}

void MessageIO::CheckControlArea() const {
    if (util::IsFlagSet(ipc_resources_->ControlArea(), EControlArea::kShutdown)) {
        throw ControlExit{};
    }
}

void MessageIO::SendControl(EControlArea control) {
    util::SetFlags(ipc_resources_->ControlArea(), control);
    try {
        ipc_resources_->TheirReadSemaphore().Inc();
    } catch (system::IpcResourceNotFound const& exc) {
        throw IpcResourceDeleted{exc.what()};
    }
}
