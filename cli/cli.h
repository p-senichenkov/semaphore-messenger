#pragma once

#include <iostream>
#include <memory>
#include <stop_token>
#include <string>
#include <unistd.h>
#include <utility>

#include <sys/types.h>

#include "cli/options.h"
#include "lib/messenger/message_io.h"
#include "lib/messenger/messenger.h"
#include "lib/util/async_threads.h"
#include "lib/util/ensure.h"

namespace cli {
class CliBase {
public:
    explicit CliBase(Options&& options) : options_(std::move(options)) {}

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

    Options const& GetOptions() const noexcept {
        return options_;
    }

private:
    struct UserInterrupt : public messenger::GracefulShutdown {
        explicit UserInterrupt(std::string&& intr_type)
            : messenger::GracefulShutdown{std::move(intr_type)} {}
    };

    void MainLoop();
    void Listen(std::stop_token token);
    void SendMessages(std::stop_token token);

    Options options_;

    std::unique_ptr<messenger::IMessenger> messenger_;
    std::unique_ptr<messenger::util::AsyncThreads> threads_;
};

class MasterCli final : public CliBase {
public:
    MasterCli(Options&& options, std::string&& executable_name)
        : CliBase(std::move(options)), executable_name_(std::move(executable_name)) {}

    std::unique_ptr<messenger::IMessenger> Init() override;

private:
    std::string executable_name_;
};

class SlaveCli final : public CliBase {
public:
    explicit SlaveCli(Options&& options) : CliBase(std::move(options)) {}

    std::unique_ptr<messenger::IMessenger> Init() override;
};

void RunCli(int argc, char const* const* argv);
}  // namespace cli
