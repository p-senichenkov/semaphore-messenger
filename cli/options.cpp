#include "cli/options.h"

#include <boost/program_options.hpp>
#include <iostream>

#include "lib/util/log.h"

using namespace cli;
namespace po = boost::program_options;

#define HELP_OPT "help"

bool Options::Parse(int argc, char const* const* argv) {
    po::options_description description{"Options"};
    // clang-format off
    description.add_options()
        (HELP_OPT ",h", "Show help")
        ("master-pid,p", po::value(&master_pid_), "Master pid (slave mode)")
        ("log-filename,l", po::value(&log_filename_), "Log filename (if not given, write logs to stderr)");
    // clang-format on

    po::variables_map vm;
    po::store(po::parse_command_line(argc, argv, description), vm);

    if (vm.count("help")) {
        auto const* executable_name = argv[0];
        std::cout << "Messenger CLI\n";
        std::cout << "\tRun master process: " << executable_name << " [options]\n";
        std::cout << "\tRun slave process: " << executable_name
                  << " --master-pid <master-pid> [options]\n\n";
        std::cout << description << '\n';
        return false;
    }

    po::notify(vm);
    LOG(DEBUG) << "Options:\n\tMaster PID: " << master_pid_
               << "\n\tLog filename: " << log_filename_;
    return true;
}
