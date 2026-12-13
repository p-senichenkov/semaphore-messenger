#include "tui/tui.h"

#include <memory>
#include <string>
#include <unistd.h>

#include "lib/messenger/messenger.h"
#include "tui/graphic/layouts/centered.h"
#include "tui/graphic/layouts/panel.h"
#include "tui/graphic/terminal.h"
#include "tui/graphic/widgets/border.h"
#include "tui/graphic/widgets/text_box.h"
#include "tui/util/string.h"

using namespace std::chrono_literals;
using namespace messenger;

namespace {
constexpr static auto kSemopTimeout = 500ms;
}  // namespace

namespace tui {
std::unique_ptr<IMessenger> DoSlaveHandshake(Terminal&, pid_t master_pid) {
    // TODO: Show "connecting" screen?
    return std::make_unique<SlaveMessenger>(master_pid, kSemopTimeout);
}

std::unique_ptr<IMessenger> DoMasterHandshake(Terminal& terminal, pid_t pid,
                                              std::string const& executable_name) {
    TextBox connecting_text{{
            L"Waiting for peer to connect",
            L"",
            L"Open a second terminal window and run:",
            util::Widen(executable_name) + L" --master-pid" + std::to_wstring(pid),
    }};
    Border inner_border{connecting_text};
    Border outer_border{inner_border};
    Centered connecting_window{Span{outer_border}};
}
}  // namespace tui
