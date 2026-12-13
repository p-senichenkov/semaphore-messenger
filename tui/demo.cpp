#include <exception>
#include <iostream>
#include <utility>

#include "tui/graphic/layouts/centered.h"
#include "tui/graphic/layouts/split.h"
#include "tui/graphic/terminal.h"
#include "tui/graphic/widgets/border.h"
#include "tui/graphic/widgets/feed.h"
#include "tui/graphic/widgets/input_box.h"
#include "tui/graphic/widgets/live_counters.h"
#include "tui/graphic/widgets/text_box.h"

int main() {
    try {
        tui::Terminal terminal;
        tui::TextBox prompt{{L"Waiting for peer", L"", L"Now open a second terminal and run:",
                             L"./semaphore-messenger_cli --master-pid <master-pid>", L"",
                             L"F2 to simulate connection | Ctrl+C or Ctrl+D to exit"}};
        tui::Border inner_border{prompt};
        tui::Border outer_border{inner_border, L""};
        tui::Centered waiting_screen{tui::Span{outer_border}};
        terminal.Show(waiting_screen,
                      [](tui::Key const& key) { return !(key.special && key.value == KEY_F(2)); });

        tui::InputBox input;
        tui::TextBox instructions{{L"Enter to submit | Ctrl+C or Ctrl+D to exit"}};
        constexpr long feed_capacity = 64;
        constexpr int header_rows = 2;
        constexpr int footer_rows = 7;
        tui::Feed feed{feed_capacity};
        feed.Append(L"[info] ncursesw initialized.");
        feed.Append(L"[info] Demo peer connected.");
        tui::LiveCounters counters{{{L"Messages submitted", 0}, {L"Feed capacity", feed_capacity}}};
        long& submitted = counters.At(L"Messages submitted");
        tui::Border feed_border{feed, L"Feed"};
        tui::Border counters_border{counters, L"Live counters"};
        tui::Border input_border{input};
        tui::Horizontal footer{tui::Span{counters_border}, tui::Span{input_border}};
        tui::Vertical chat_body{tui::Span{feed_border}, tui::Fixed{footer, footer_rows}};
        tui::Vertical chat_screen{tui::Fixed{instructions, header_rows}, tui::Span{chat_body}};

        terminal.Show(chat_screen, [&input, &feed, &submitted](tui::Key const& key) {
            if (auto line = input.Handle(key)) {
                feed.Append(std::move(*line));
                ++submitted;
            }
            return true;
        });
    } catch (std::exception const& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
