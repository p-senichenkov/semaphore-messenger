#include "tui/tui.h"

#include <exception>
#include <future>
#include <iostream>
#include <memory>
#include <optional>
#include <sstream>
#include <stop_token>
#include <string>
#include <string_view>
#include <unistd.h>
#include <utility>

#include "lib/messenger/messenger.h"
#include "lib/util/ensure.h"
#include "lib/util/log.h"
#include "tui/graphic/layouts/centered.h"
#include "tui/graphic/layouts/panel.h"
#include "tui/graphic/layouts/split.h"
#include "tui/graphic/terminal.h"
#include "tui/graphic/widgets/border.h"
#include "tui/graphic/widgets/text_box.h"
#include "tui/messenger_widgets/log_feed.h"
#include "tui/util/string.h"

using namespace std::chrono_literals;
using namespace std::string_view_literals;
using namespace messenger;
using namespace tui::detail;

namespace {
constexpr static auto kSemopTimeout = 500ms;
}  // namespace

void TuiBase::Run() {
    messenger_holder_ = std::make_unique<MessengerHolder>(Handshake(terminal_));

    Border message_feed{messenger_holder_->MessageFeed(), L"Messages"};
    LogFeed log_feed_internal{64};
    Border log_feed{log_feed_internal, L"Log"};
    Horizontal feeds{Span{message_feed}, Span{log_feed}};
    Border input{messenger_holder_->GetInputBox()};
    Vertical interactive_area{Span{feeds}, Fixed{input, 3}};
    TextBox help{L"Enter to submit | Ctrl+C or Ctrl+D to exit"};
    Vertical main_window{Span{interactive_area}, Fixed{help, 1}};

    auto on_key = [this](Key const& key) { messenger_holder_->GetInputBox().Handle(key); };

    terminal_.Show(main_window, on_key, std::nullopt, messenger_holder_->GetFuture());
}

std::unique_ptr<IMessenger> MasterTui::Handshake(Terminal& terminal) {
    pid_t pid = getpid();

    TextBox connecting_text{{
            L"Waiting for peer to connect",
            L"",
            L"Open a second terminal window and run:",
            util::Widen(std::string{Params().executable_name}) + L' ' + std::to_wstring(pid),
    }};
    Border inner_border{connecting_text};
    Border outer_border{inner_border};
    Centered connecting_banner{outer_border};
    TextBox help{L"Ctrl+C or Ctrl+D to exit"};
    Vertical connecting_window{Span{connecting_banner}, Fixed{help, 1}};

    std::stop_source stop_source;
    auto token = stop_source.get_token();

    std::stop_source handshake_stop_source;

    auto messenger = std::make_unique<MasterMessenger>(pid, kSemopTimeout);

    auto future = std::async(std::launch::async,
                             [&messenger, stop_source = std::move(stop_source),
                              handshake_token = handshake_stop_source.get_token()]() mutable {
                                 messenger->Handshake(handshake_token);
                                 stop_source.request_stop();
                             });
    try {
        terminal.Show(connecting_window, nullptr, token);
    } catch (std::exception const&) {
        handshake_stop_source.request_stop();
        throw;
    }

    future.get();
    return messenger;
}

std::unique_ptr<IMessenger> SlaveTui::Handshake(Terminal&) {
    ENSURE(Params().master_pid);

    auto messenger = std::make_unique<SlaveMessenger>(*Params().master_pid, kSemopTimeout);
    messenger->Handshake();
    return messenger;
}

namespace {
void ShowHelp(std::string_view const& executable_name) {
    std::cout << "Messenger TUI\n";
    std::cout << "Usage:\n";
    std::cout << '\t' << executable_name << '\n';
    std::cout << '\t' << executable_name << " <master PID>\n";
}

std::unique_ptr<TuiBase> MakeTui(int argc, char const* const* argv) {
    std::string_view executable_name{argv[0]};

    if (argc == 1) {
        return std::make_unique<MasterTui>(
                TuiParams{.executable_name = std::move(executable_name)});
    }
    if (argc > 2) {
        std::cerr << "Ignoring extra params";
    }
    if (argv[1] == "--help"sv || argv[1] == "-h"sv) {
        ShowHelp(executable_name);
        return nullptr;
    }
    pid_t master_pid;
    std::istringstream{argv[1]} >> master_pid;
    return std::make_unique<SlaveTui>(
            TuiParams{.executable_name = std::move(executable_name), .master_pid = master_pid});
}
}  // namespace

namespace tui {
void RunTui(int argc, char const* const* argv) {
    log::Log2File("tui.log");

    auto tui = MakeTui(argc, argv);
    if (tui) {
        tui->Run();
    }
}
}  // namespace tui
