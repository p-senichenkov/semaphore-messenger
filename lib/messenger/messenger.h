#pragma once

#include <chrono>
#include <memory>
#include <stop_token>
#include <string>
#include <unistd.h>
#include <utility>

#include "lib/handshake/handshake.h"
#include "lib/messages/control_area.h"
#include "lib/messenger/message_io.h"
#include "lib/resources/holder.h"
#include "lib/util/ensure.h"
#include "lib/util/log.h"

namespace messenger {
class IMessenger {
public:
    virtual ~IMessenger() = default;

    virtual void Write(std::string&& msg, std::stop_token) = 0;
    virtual std::string WaitRead(std::stop_token) = 0;

    // I don't want to manage statuses, so just provide a separate function
    virtual void Handshake() = 0;

    virtual void Stop() = 0;

    virtual IpcResourcesPublicIDs IpcResourcesIDs() const noexcept = 0;
};

class MessengerBase : public IMessenger {
public:
    explicit MessengerBase(std::chrono::milliseconds semop_timeout)
        : semop_timeout_(semop_timeout) {}

    ~MessengerBase() override {
        Stop();
    }

    void Write(std::string&& msg, std::stop_token token) final {
        ENSURE(message_io_);
        message_io_->Write(std::move(msg), std::move(token));
    }

    std::string WaitRead(std::stop_token token) final {
        ENSURE(message_io_);
        return message_io_->Read(std::move(token));
    }

    void Handshake() final {
        message_io_ = std::make_unique<MessageIO>(HandshakeImpl(), semop_timeout_);
    }

    IpcResourcesPublicIDs IpcResourcesIDs() const noexcept override {
        return message_io_->IpcResourcesIDs();
    }

    void Stop() final {
        if (message_io_) {
            try {
                message_io_->SendControl(EControlArea::kShutdown);
            } catch (GracefulShutdown const& exc) {
                LOG(INFO) << "Graceful shutdown exception during trying to stop messenger: "
                          << exc.what();
            }
        }
    }

protected:
    virtual std::unique_ptr<IIpcResources> HandshakeImpl() const = 0;

private:
    std::chrono::milliseconds semop_timeout_;

    std::unique_ptr<MessageIO> message_io_;
};

class MasterMessenger final : public MessengerBase {
public:
    MasterMessenger(pid_t pid, std::chrono::milliseconds semop_timeout)
        : MessengerBase(std::move(semop_timeout)), pid_(pid) {}

    std::unique_ptr<IIpcResources> HandshakeImpl() const override {
        return handshake::DoMasterHandshake(pid_);
    }

private:
    pid_t pid_;
};

class SlaveMessenger final : public MessengerBase {
public:
    SlaveMessenger(pid_t master_pid, std::chrono::milliseconds semop_timeout)
        : MessengerBase(std::move(semop_timeout)), master_pid_(master_pid) {}

    std::unique_ptr<IIpcResources> HandshakeImpl() const override {
        return handshake::DoSlaveHandshake(master_pid_);
    }

private:
    pid_t master_pid_;
};
}  // namespace messenger
