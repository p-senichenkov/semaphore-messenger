#include <exception>
#include <iostream>

#include "lib/messenger/message_io.h"
#include "tui/tui.h"

int main(int argc, char const* const* argv) {
    try {
        tui::RunTui(argc, argv);
        return 0;
    } catch (messenger::GracefulShutdown const& ex) {
        std::cout << "Not-an-error: " << ex.what() << '\n';
        return 1;
    } catch (std::exception const& ex) {
        std::cout << "Error: " << ex.what() << '\n';
        return 1;
    }
}
