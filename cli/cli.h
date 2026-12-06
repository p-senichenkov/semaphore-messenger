#pragma once

#include <iostream>
#include <memory>
#include <optional>
#include <stdexcept>
#include <stop_token>
#include <string_view>
#include <thread>
#include <unistd.h>
#include <utility>

#include <sys/types.h>

#include "lib/messenger/message_queue.h"
#include "lib/messenger/messenger.h"
#include "lib/system/iostream.h"
#include "lib/util/ensure.h"
#include "lib/util/log.h"

namespace cli {
struct CliParams {
    std::string_view executable_name;
    std::optional<pid_t> peer_pid = std::nullopt;
};

class CliBase {
public:
    explicit CliBase(CliParams&& params) : params_(std::move(params)) {}

    virtual ~CliBase() = default;

    void Work() {
        messenger_ = Init();
        ENSURE(messenger_);
        std::cout << "Performing handshake...\n";
        messenger_->Handshake();
        std::cout << "Handshake successful\n";
        MainLoop();
    }

protected:
    virtual std::unique_ptr<messenger::IMessenger> Init() = 0;

    CliParams const& Params() const noexcept {
        return params_;
    }

private:
    struct EOFError : public std::runtime_error {
        EOFError() : std::runtime_error("EOF") {}
    };

    void MainLoop();

    void Listen(std::stop_token token) {
        while (!token.stop_requested()) {
            auto msg = messenger_->WaitRead(token);
            std::cout << "Got message: " << msg << '\n';
        }
    }

    void SendMessages(std::stop_token token) {
        using namespace std::chrono_literals;

        while (!token.stop_requested()) {
            auto maybe_line = messenger::system::TryReadline(200ms);
            if (!std::cin) {
                throw EOFError();
            }
            if (!maybe_line) {
                continue;
            }
            auto line = std::move(*maybe_line);
            if (line.size() >= messenger::kMaxPayloadSizeBytes) {
                std::cout << "Message is too long. Max size is " << messenger::kMaxPayloadSizeBytes
                          << '\n';
            } else if (line.empty()) {
                LOG(Info) << "Skipping empty message...\n";
            } else {
                messenger_->Write(std::move(line), token);
            }
        }
    }

    CliParams params_;

    std::unique_ptr<messenger::IMessenger> messenger_;

    std::unique_ptr<messenger::util::AsyncThreads> threads_;

    std::jthread listening_thread_;
};

class MasterCli final : public CliBase {
public:
    explicit MasterCli(CliParams&& params) : CliBase(std::move(params)) {}

    std::unique_ptr<messenger::IMessenger> Init() override;
};

class SlaveCli final : public CliBase {
public:
    explicit SlaveCli(CliParams&& params) : CliBase(std::move(params)) {}

    std::unique_ptr<messenger::IMessenger> Init() override;
};

void RunCli(int argc, char const** argv);
}  // namespace cli
