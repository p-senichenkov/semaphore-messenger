#pragma once

#include <memory>
#include <string>
#include <unistd.h>

#include "lib/messenger/messenger.h"
#include "tui/graphic/terminal.h"

namespace tui {
std::unique_ptr<messenger::IMessenger> DoSlaveHandshake(Terminal& terminal, pid_t master_pid);
std::unique_ptr<messenger::IMessenger> DoMasterHandshake(Terminal& terminal, pid_t pid,
                                                         std::string const& executable_name);
}  // namespace tui
