#include "cli.h"

#include <csignal>
#include <exception>
#include <future>
#include <iostream>
#include <memory>
#include <optional>
#include <stop_token>
#include <string>

#include <sys/types.h>

#include "cli/options.h"
#include "lib/messenger/message_io.h"
#include "lib/system/iostream.h"
#include "lib/util/ensure.h"
#include "lib/util/log.h"
#include "lib/util/signal.h"

using namespace std::chrono_literals;

namespace {
constexpr static auto kSemopTimeout = 1s;
constexpr static auto kReadlineTimeout = 200ms;
constexpr static auto kIntrCheckPeriod = 400ms;
}  // namespace

namespace cli {
void CliBase::MainLoop() {
    LOG(INFO) << "Starting listening and sending threads...\n";
    threads_ = std::make_unique<messenger::util::AsyncThreads>(messenger::util::AsyncThreads::Tasks{
            [this](std::stop_token token) { Listen(token); },
            [this](std::stop_token token) { SendMessages(token); }});
    std::cout << "Ready to send messages. Ctrl+D or Ctrl+C to stop\n";

    messenger::util::Signal<SIGINT> signal;

    try {
        auto future = threads_->GetFuture();
        auto& interrupted = signal.Fired();
        while (true) {
            if (interrupted.test()) {
                throw UserInterrupt{"Interrupt"};
            }
            if (future.wait_for(kIntrCheckPeriod) == std::future_status::ready) {
                future.get();
                break;
            }
        }
    } catch (messenger::GracefulShutdown const& exc) {
        std::cout << "Not-an-error: " << exc.what() << '\n';
    } catch (std::exception const& exc) {
        std::cout << "Error: " << exc.what() << '\n';
    }

    std::cout << "Stopping...\n";
}

void CliBase::Listen(std::stop_token token) {
    while (!token.stop_requested()) {
        auto msg = messenger_->WaitRead(token);
        std::cout << "Got message: " << msg << '\n';
    }
}

void CliBase::SendMessages(std::stop_token token) {
    while (!token.stop_requested()) {
        auto maybe_line = messenger::system::TryReadline(kReadlineTimeout);
        if (!std::cin) {
            throw UserInterrupt{"EOF"};
        }
        if (!maybe_line) {
            continue;
        }
        auto line = std::move(*maybe_line);
        if (line.size() >= messenger::kMaxPayloadSizeBytes) {
            std::cout << "Message is too long. Max size is " << messenger::kMaxPayloadSizeBytes
                      << '\n';
        } else if (line.empty()) {
            LOG(INFO) << "Skipping empty message...\n";
        } else {
            messenger_->Write(std::move(line), token);
        }
    }
}

std::unique_ptr<messenger::IMessenger> MasterCli::Init() {
    pid_t pid = getpid();
    auto messenger = std::make_unique<messenger::MasterMessenger>(pid, kSemopTimeout);
    std::cout << "Ready to accept peer, our PID is " << pid << '\n';
    std::cout << "Start peer with `" << executable_name_ << " --master-pid " << pid << "`\n";
    return messenger;
}

std::unique_ptr<messenger::IMessenger> SlaveCli::Init() {
    ENSURE(GetOptions().GetMasterPid() > 0);
    auto const pid = GetOptions().GetMasterPid();
    std::cout << "Connecting to peer at PID " << pid << '\n';
    return std::make_unique<messenger::SlaveMessenger>(pid, kSemopTimeout);
}

void RunCli(int argc, char const* const* argv) {
    Options options;
    if (!options.Parse(argc, argv)) {
        return;
    }

    if (!options.GetLogFilename().empty()) {
        messenger::log::GlobalLogConfig::Log2File(options.GetLogFilename());
    }

    std::unique_ptr<CliBase> cli;
    if (options.GetMasterPid() > 0) {
        cli = std::make_unique<SlaveCli>(std::move(options));
    } else {
        cli = std::make_unique<MasterCli>(std::move(options), argv[0]);
    }

    cli->Work();
    std::cout << "Bye!\n";
}
}  // namespace cli
