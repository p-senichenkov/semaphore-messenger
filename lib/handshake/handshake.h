#pragma once

#include <memory>
#include <stop_token>
#include <unistd.h>

#include "lib/resources/holder.h"

namespace messenger::handshake {
// Use free functions to ensure that socket is always closed as soon as it's not needed anymore
// NOTE: Only accept() can be interrupted
std::unique_ptr<IpcResourcesOwner> DoMasterHandshake(pid_t pid, std::stop_token token = {});
std::unique_ptr<IpcResourcesView> DoSlaveHandshake(pid_t master_pid);
}  // namespace messenger::handshake
