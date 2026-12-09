#include <clocale>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <utility>

#include "tui/graphic/layouts/centered.h"
#include "tui/graphic/layouts/split.h"
#include "tui/graphic/ncurses_error.h"
#include "tui/graphic/terminal.h"
#include "tui/graphic/widgets/border.h"
#include "tui/graphic/widgets/feed.h"
#include "tui/graphic/widgets/input_box.h"
#include "tui/graphic/widgets/live_counters.h"
#include "tui/graphic/widgets/text_box.h"

namespace {
void Refresh(WINDOW& screen) {
    if (wrefresh(&screen) == ERR) {
        throw tui::NcursesError{"wrefresh", "could not update the terminal display"};
    }
}

bool IsExitKey(tui::Key key) {
    return !key.special && (key.value == 3 || key.value == 4);
}
}  // namespace

int main() {
    try {
        if (!std::setlocale(LC_CTYPE, "")) {
            throw std::runtime_error{"Could not initialize the terminal locale"};
        }

        tui::Terminal terminal;
        WINDOW& screen = terminal.Screen();
        tui::TextBox prompt{{L"Waiting for peer", L"", L"Now open a second terminal and run:",
                             L"./semaphore-messenger_cli --master-pid <master-pid>", L"",
                             L"F2 to simulate connection | Ctrl+C or Ctrl+D to exit"}};
        tui::Border inner_border{prompt};
        tui::Border outer_border{inner_border, L""};
        tui::Centered waiting_screen{tui::Span{outer_border}};
        int previous_cursor = curs_set(0);
        for (;;) {
            werase(&screen);
            waiting_screen.Draw(screen);
            Refresh(screen);

            auto key = terminal.ReadKey();
            if (IsExitKey(key)) {
                return 0;
            }
            if (key.special && key.value == KEY_F(2)) {
                break;
            }
        }
        if (previous_cursor != ERR) {
            curs_set(previous_cursor);
        }

        tui::InputBox input;
        tui::TextBox instructions{{L"Enter to submit | Ctrl+C or Ctrl+D to exit"}};
        tui::TextBox resize_message{{L"Resize terminal"}};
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
        tui::Centered resize_screen{tui::Span{resize_message}};

        for (;;) {
            int rows;
            int columns;
            getmaxyx(&screen, rows, columns);
            werase(&screen);

            constexpr int minimum_rows = header_rows + footer_rows + 3;
            if (rows >= minimum_rows && columns >= 8) {
                chat_screen.Draw(screen);
            } else {
                resize_screen.Draw(screen);
            }
            Refresh(screen);

            auto key = terminal.ReadKey();
            if (IsExitKey(key)) {
                return 0;
            }
            if (auto line = input.Handle(key)) {
                feed.Append(std::move(*line));
                ++submitted;
            }
        }
    } catch (std::exception const& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
