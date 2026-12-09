#pragma once

#include <chrono>
#include <functional>
#include <memory>
#include <stop_token>
#include <string>
#include <thread>
#include <unistd.h>
#include <utility>
#include <vector>

#include "lib/messenger/messenger.h"
#include "lib/resources/holder.h"
#include "lib/util/log.h"
#include "lib/util/misc.h"
#include "tests/assert.h"

#define RUN_SYNC_WARN "Did you forgot to call RunSynchronously?"

namespace tests {
class MockedMessengerBase {
public:
    explicit MockedMessengerBase(std::unique_ptr<messenger::MessengerBase>&& messenger)
        : messenger_(std::move(messenger)) {
        ASSERT(messenger_);
        messenger_->Handshake();
    }

    [[nodiscard(RUN_SYNC_WARN)]] MockedMessengerBase& Send(std::string&& message) {
        commands_.push_back([message = std::move(message)](messenger::IMessenger& msgr,
                                                           std::stop_token token) mutable {
            LOG(DEBUG) << "Sending " << message << "...";
            msgr.Write(std::move(message), std::move(token));
        });
        return *this;
    }

    [[nodiscard(RUN_SYNC_WARN)]] MockedMessengerBase& Receive(std::string const& message) {
        commands_.push_back([message](messenger::IMessenger& msgr, std::stop_token token) {
            LOG(DEBUG) << "Receiving (expected message: " << message << ")...";
            ASSERT(msgr.WaitRead(token) == message);
        });
        return *this;
    }

    template <typename Rep, typename Period>
    [[nodiscard(RUN_SYNC_WARN)]] MockedMessengerBase& Sleep(
            std::chrono::duration<Rep, Period>&& sleep_time) {
        commands_.push_back([sleep_time = std::move(sleep_time)](messenger::IMessenger&,
                                                                 std::stop_token token) {
            LOG(DEBUG) << "Sleeping for " << sleep_time << "...";
            messenger::util::SleepFor(sleep_time, token);
        });
        return *this;
    }

    [[nodiscard(RUN_SYNC_WARN)]] MockedMessengerBase& Assert(std::function<bool()> pred) {
        commands_.push_back([pred](messenger::IMessenger&, std::stop_token) { ASSERT(pred()); });
        return *this;
    }

    template <typename Rep, typename Period>
    void RunSynchronously(std::chrono::duration<Rep, Period> timeout) {
        std::stop_source stop_source;
        std::jthread timeout_thread{[timeout, &stop_source](std::stop_token token) {
            messenger::util::SleepFor(timeout, token);
            if (!token.stop_requested()) {
                stop_source.request_stop();
            }
        }};

        for (auto& command : commands_) {
            ASSERT(messenger_);
            command(*messenger_, stop_source.get_token());
        }

        timeout_thread.request_stop();
        if (stop_source.stop_requested()) {
            Fail("Timeout exceeded");
        }
    }

    messenger::IpcResourcesPublicIDs IpcResourcesIDs() const noexcept {
        return messenger_->IpcResourcesIDs();
    }

protected:
    // Explicitly Sleep() if increased wait time is expected
    constexpr static auto kDefaultSemopTimeout = std::chrono::milliseconds{100};

private:
    using Command = std::function<void(messenger::IMessenger&, std::stop_token)>;

    constexpr static auto kFutureTimeout = std::chrono::seconds{1};

    // Use messenger base, because it provides IPC resources IDs
    std::unique_ptr<messenger::MessengerBase> messenger_;
    std::vector<Command> commands_;
};

#undef RUN_SYNC_WARN

class MasterMockedMessenger final : public MockedMessengerBase {
public:
    explicit MasterMockedMessenger(std::chrono::milliseconds semop_timeout = kDefaultSemopTimeout)
        : MockedMessengerBase(std::make_unique<messenger::MasterMessenger>(
                  getpid(), std::move(semop_timeout))) {}
};

class SlaveMockedMessenger final : public MockedMessengerBase {
public:
    explicit SlaveMockedMessenger(pid_t master_pid,
                                  std::chrono::milliseconds semop_timeout = kDefaultSemopTimeout)
        : MockedMessengerBase(std::make_unique<messenger::SlaveMessenger>(
                  master_pid, std::move(semop_timeout))) {}
};
}  // namespace tests
