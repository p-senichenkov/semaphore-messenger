#pragma once

#include <chrono>
#include <cstddef>
#include <format>
#include <memory>
#include <stdexcept>
#include <stop_token>
#include <string>
#include <utility>

#include "lib/messages/control_area.h"
#include "lib/resources/holder.h"

namespace messenger {
struct GracefulShutdown : public std::runtime_error {
    using std::runtime_error::runtime_error;
};

struct ControlExit : public GracefulShutdown {
    ControlExit() : GracefulShutdown("Exit byte is set") {}
};

struct IpcResourceDeleted : public GracefulShutdown {
    explicit IpcResourceDeleted(std::string&& msg)
        : GracefulShutdown(std::format("IPC resource deleted by peer: {}", std::move(msg))) {}
};

// An attempt to write a bad message
struct WriteError : public std::runtime_error {
    explicit WriteError(std::string&& msg) : std::runtime_error(msg) {}
};

// WARN: Calling a single function from multiple threads *is not* safe
// Calling different functions concurrently *is* safe
class MessageIO {
public:
    MessageIO(std::unique_ptr<IIpcResources>&& resources, std::chrono::milliseconds semop_timeout)
        : semop_timeout_(semop_timeout), ipc_resources_(std::move(resources)) {}

    void Write(std::string&& message, std::stop_token token);

    // NOTE: If stopped by stop_token, return value is not specified
    std::string Read(std::stop_token token);

    void SendControl(EControlArea control);

    // For testing purposes only
    // TODO: Something more encapsulated?
    IpcResourcesPublicIDs IpcResourcesIDs() const noexcept {
        return ipc_resources_->IpcResourcesIDs();
    }

private:
    std::string TryRead();
    void TryWrite(std::string&& message);

    // TODO: Should be const, but I'm too lazy to write x2 getters in IPC resources
    void CheckControlArea();

    std::chrono::milliseconds semop_timeout_;

    std::unique_ptr<IIpcResources> ipc_resources_;
};
}  // namespace messenger
